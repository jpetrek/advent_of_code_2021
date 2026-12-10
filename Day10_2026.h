#pragma once
#include "helper.h"
#include <stdexcept>

typedef utility::geometry::point_2d_generic<size_t> position_2d;
typedef std::vector < std::vector<char>> space_2d;
typedef std::map<position_2d, size_t > buffer;
typedef std::vector<position_2d> robots_positions;
typedef difference_2d_generic<long> difference;

const char robot_id = '@';
const char shelter_id = 'S';
const char path_id = '.';
const char crystal_id = '#';

template<>
class day<10, 2026> : public day_base<10,2026>
{
    inline bool is_test() const override { return false; }

    struct search_item
    {
        robots_positions robots;
        size_t steps;
        size_t estimate;
    };

    struct search_order
    {
        bool operator()(const search_item& a, const search_item& b) const
        {
            if (a.estimate != b.estimate) return a.estimate > b.estimate;
            return a.steps < b.steps;
        }
    };

    buffer distances_from(const space_2d& space, position_2d start) const
    {
        buffer distances;
        std::queue<position_2d> q;
        distances[start] = 0;
        q.push(start);

        while (!q.empty())
        {
            auto current = q.front();
            q.pop();

            direction_2d::do_for_directions<long>(direction_2d::four_directions, [&](auto diff)
                {
                    if (is_inside_2d_array_after_move(space, current, diff))
                    {
                        auto next = current + diff;
                        if (space[next.y][next.x] != crystal_id && !distances.contains(next))
                        {
                            distances[next] = distances.at(current) + 1;
                            q.push(next);
                        }
                    }
                });
        }

        return distances;
    }

    size_t solve(const space_2d& space)
    {
        std::vector<position_2d> robots;
        std::vector<position_2d> shelters;

        utility::arrays::foreach_in_2d_array<size_t>(space, [&](const auto& p, auto v)
            {
                if (v == robot_id) robots.push_back(p);
                if (v == shelter_id) shelters.push_back(p);
            });

        size_t all = 0;
        for (const auto& r : robots)
        {
            auto shortest_paths = distances_from(space, r);

            for (const auto& s : shelters)
            {
                if (shortest_paths.contains(s))
                {
                    all += shortest_paths.at(s);
                    break;
                }
            }
        }
        return all;
    }

    size_t minimum_remaining(const robots_positions& robots, const std::vector<buffer>& distances) const
    {
        size_t result = 0;
        for (size_t i = 0; i < robots.size(); i++)
            result = std::max(result, distances[i].at(robots[i]));
        return result;
    }

    robots_positions do_broadcast(const space_2d& space, const robots_positions& robots, difference d) const
    {
        robots_positions result = robots;
        for (auto& robot : result)
        {
            if (is_inside_2d_array_after_move(space, robot, d) && space[robot.y + d.dy][robot.x + d.dx] != crystal_id)
            {
                robot = { robot.x + d. dx, robot.y + d.dy };
            }
        }
        return result;
    }

    size_t solve_broadcast(const space_2d& space) const
    {
        robots_positions robots;
        std::vector<position_2d> shelters;

        utility::arrays::foreach_in_2d_array<size_t>(space, [&](const auto& p, auto v)
        {
            if (v == robot_id) robots.push_back(p);
            if (v == shelter_id) shelters.push_back(p);
        });

        std::vector<buffer> shelter_distances;
        for (const auto& robot_position : robots)
        {
            auto reachable = distances_from(space, robot_position);
            for (const auto& candidate : shelters)
            {
                if (reachable.contains(candidate))
                {
                    shelter_distances.push_back(distances_from(space, candidate));
                    break;
                }
            }
        }

        std::priority_queue<search_item, std::vector<search_item>, search_order> q;
        std::map<robots_positions, size_t> best;
        best[robots] = 0;
        q.push({robots, 0, minimum_remaining(robots, shelter_distances)});

        while (!q.empty())
        {
            auto current = q.top();
            q.pop();

            if (current.steps == best.at(current.robots))
            {
                bool all_safe = true;
                for (const auto& robot : current.robots)
                    if (space[robot.y][robot.x] != shelter_id) all_safe = false;

                if (all_safe) return current.steps;
                direction_2d::do_for_directions<long>(direction_2d::four_directions, [&](auto d)
                {
                    auto next = do_broadcast(space, current.robots, d);
                    size_t steps = current.steps + 1;
                    auto it = best.find(next);

                    if (it == best.end() || steps < it->second)
                    {
                        best[next] = steps;
                        size_t estimate = steps + minimum_remaining(next, shelter_distances);
                        q.push({ next, steps, estimate });
                    }
                    
                });
            }
        }
        return 0;
    }

    void run_internal() override
    {
        size_t star1 = 1;
        size_t star2 = 1;

        while (!input_reader().is_end_of_file())
        {
            space_2d space;
            input_reader().read_by_line_until_condition_met_or_eof<size_t>(utility::io::file_reader::empty_line_condition(), [&](const auto& line, const auto)
            {
                space.push_back(std::vector<char>(line.begin(), line.end()));
            });

            if (!space.empty())
            {
                star1 *= solve(space);
                star2 *= solve_broadcast(space);
            }
        }

        set_star1_result(star1);
        set_star2_result(star2);
    }
};
