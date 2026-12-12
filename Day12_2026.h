#pragma once
#include "helper.h"
#include <array>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <tuple>

using namespace utility::arrays;
using namespace utility::string;
using namespace utility::math;
using namespace utility::io;

template<>
class day<12, 2026> : public day_base<12, 2026>
{
    using direction_2d = utility::geometry::direction_2d;
    using side = direction_2d::name;

    using distance_type = std::uint64_t;
    using distances = std::map<std::pair<side, side>, distance_type>;
    using distance_map = std::map<char, distances>;
    using graph_type = utility::math::graph_weighted<distance_type>;

    using node_key = std::tuple<size_t, size_t, side>;
    using node_mapping = utility::math::id_data_mapping<node_key>;

    struct room
    {
        std::vector<std::vector<char>> recursive;
        std::vector<std::vector<char>> mundane;
    };

    inline static const distance_type infinity = std::numeric_limits<distance_type>::max();

    inline bool is_test() const override { return false; }

    std::map<char, room> read_rooms()
    {
        std::map<char, room> rooms;
        char name = 0;

        input_reader().read_by_line_until_condition_met_or_eof<size_t>(
            file_reader::no_condition(),
            [&](const auto& line, const auto)
            {
                if (line.rfind("Room \"", 0) == 0)
                {
                    name = line.at(6);
                    rooms[name] = {};
                }
                else if (!line.empty())
                {
                    auto& r = rooms.at(name);

                    size_t size = r.recursive.empty()
                        ? line.size()
                        : r.recursive[0].size();

                    std::vector<char> row(line.begin(), line.end());

                    if (r.recursive.size() < size)
                        r.recursive.push_back(row);
                    else
                        r.mundane.push_back(row);
                }
            });

        return rooms;
    }

    std::map<side, std::pair<size_t, size_t>> door_positions(size_t n) const
    {
        size_t mid = n / 2;
        return 
        {
            {direction_2d::up,    {mid, 0}},
            {direction_2d::right, {n - 1, mid}},
            {direction_2d::down,  {mid, n - 1}},
            {direction_2d::left,  {0, mid}}
        };
    }

    // Shortest paths between the four doors of a mundane room.
    distances mundane_distances(const room& r) const
    {
        size_t n = r.mundane.size();
        auto doors = door_positions(n);
        distances result;

        for (auto from : direction_2d::four_directions)
        {
            std::vector<std::vector<distance_type>> dist(n, std::vector<distance_type>(n, infinity));
            std::queue<std::pair<size_t, size_t>> q;

            auto [x, y] = doors.at(from);
            dist[y][x] = 0;
            q.push({ x, y });

            while (!q.empty())
            {
                auto [cx, cy] = q.front();
                q.pop();

                direction_2d::do_for_directions<int>(direction_2d::four_directions, [&](const auto diff)
                    {
                        if (is_within_borders(size_t(0), size_t(0), n, n, cx, cy, diff.dx, diff.dy))
                        {
                            auto nx = cx + diff.dx;
                            auto ny = cy + diff.dy;
                            if (r.mundane[ny][nx] == '.' && dist[ny][nx] == infinity)
                            {
                                dist[ny][nx] = dist[cy][cx] + 1;
                                q.push({ nx, ny });
                            }
                        }
                    });
            }

            for (auto to : direction_2d::four_directions)
            {
                auto [x, y] = doors.at(to);
                result[{from, to}] = dist[y][x];
            }
        }

        return result;
    }

    size_t node(const node_mapping& ids, size_t x, size_t y, side d) const
    {
        return ids.get_id({ x, y, d });
    }

    graph_type make_graph( const room& r, const distance_map& children, node_mapping& ids) const
    {
        size_t n = r.recursive.size();

        // Assign graph IDs to all child-room doors.
        utility::arrays::for_2d_rectangle_space<size_t>(0, n, 0, n, [&](size_t x, size_t y)
            {
                for (auto d : direction_2d::four_directions) ids.add_data({ x, y, d });
            });

        graph_type graph(ids.get_id_count());

        utility::arrays::for_2d_rectangle_space<size_t>(0, n, 0, n,[&](size_t x, size_t y)
            {
                const auto& d = children.at(r.recursive[y][x]);

                // Travel between doors inside this child room.
                for (auto from : direction_2d::four_directions)
                {
                    for (auto to : direction_2d::four_directions)
                    {
                        auto length = d.at({ from, to });

                        if (from != to && length != infinity)
                        {
                            graph.add_onedirectional_edge(
                                node(ids, x, y, from),
                                node(ids, x, y, to),
                                length);
                        }
                    }
                }

                // Cross between adjacent child rooms: one step.
                if (x + 1 < n)
                {
                    graph.add_twodirectional_edge(
                        node(ids, x, y, direction_2d::right),
                        node(ids, x + 1, y, direction_2d::left),
                        1, 1);
                }

                if (y + 1 < n)
                {
                    graph.add_twodirectional_edge(
                        node(ids, x, y, direction_2d::down),
                        node(ids, x, y + 1, direction_2d::up),
                        1, 1);
                }
            });

        return graph;
    }

    // Check that non-central boundary doors cannot lead
    // to another boundary door.
    void check_boundaries( const graph_type& graph, const node_mapping& ids, size_t n) const
    {
        std::vector<int> component(graph.count(), -1);
        int count = 0;

        for (size_t start = 0; start < graph.count(); start++)
        {
            if (component[start] == -1)
            {
                std::queue<size_t> q;
                q.push(start);
                component[start] = count;

                while (!q.empty())
                {
                    auto current = q.front();
                    q.pop();

                    for (const auto& [neighbor, weight] : graph.get_adjacend(current))
                    {
                        if (component[neighbor] == -1)
                        {
                            component[neighbor] = count;
                            q.push(neighbor);
                        }
                    }
                }

                count++;
            }
        }

        auto boundary_node = [&](size_t i, side d)
            {
                if (d == direction_2d::up) return node(ids, i, 0, d);
                if (d == direction_2d::right) return node(ids, n - 1, i, d);
                if (d == direction_2d::down) return node(ids, i, n - 1, d);
                return node(ids, 0, i, d);
            };

        std::vector<size_t> boundary_count(count, 0);

        for (size_t i = 0; i < n; i++)
        {
            for (auto d : direction_2d::four_directions) boundary_count[component[boundary_node(i, d)]]++;
        }
    }

    distances recursive_distances( const room& r, const distance_map& children) const
    {
        size_t n = r.recursive.size();

        node_mapping ids;
        auto graph = make_graph(r, children, ids);

        check_boundaries(graph, ids, n);

        auto positions = door_positions(n);
        distances result;

        for (auto from : direction_2d::four_directions)
        {
            for (auto to : direction_2d::four_directions)
            {
                auto [x1, y1] = positions.at(from);
                auto [x2, y2] = positions.at(to);
                auto [value, reachable] = utility::algorithm::dijkstra_shortest_path<distance_type>( graph, node(ids, x1, y1, from), node(ids, x2, y2, to));
                result[{from, to}] = reachable ? value : infinity;
            }
        }
        return result;
    }

    void run_internal() override
    {
        auto rooms = read_rooms();
        distance_map current;

        for (const auto& [name, r] : rooms)
        {
            current[name] = mundane_distances(r);
        }

        for (size_t level = 0; level < 9; level++)
        {
            distance_map next;
            for (const auto& [name, r] : rooms) next[name] = recursive_distances(r, current);
            current = std::move(next);
        }

        auto answer = current.at('T').at({ direction_2d::left, direction_2d::right });

        set_star1_result(answer);
    }
};
