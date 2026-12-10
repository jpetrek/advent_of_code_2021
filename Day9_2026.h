#pragma once
#include "helper.h"
#include <cstdint>
#include <stdexcept>

using namespace utility::io;

template<>
class day<9, 2026> : public day_base<9, 2026>
{
    using point = std::pair<long, long>;
    using board_type = std::vector<std::vector<std::set<char>>>;
    using queue_type = std::queue<point>;

    struct direction
    {
        long dx, dy;
        char side, opposite;
    };

    inline static const std::map<char, std::string> shapes = {
        {'|', "ud"}, {'-', "lr"}, {'F', "dr"},
        {'7', "dl"}, {'L', "ur"}, {'J', "ul"}
    };

    inline static const std::map<char, uint64_t> print_times = {
        {'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}
    };

    inline static const std::vector<direction> directions = {
        {0, -1, 'u', 'd'}, {1, 0, 'r', 'l'},
        {0, 1, 'd', 'u'}, {-1, 0, 'l', 'r'}
    };

    inline static const std::vector<std::pair<int, int>> adjacent = {
        {0, -1}, {1, 0}, {0, 1}, {-1, 0}
    };

    inline static const std::vector<direction> forward = {
        {1, 0, 'r', 'l'}, {0, 1, 'd', 'u'}
    };

    long width = 0;
    long height = 0;
    size_t trace_count = 0;

    inline bool is_test() const override { return false; }

    bool connects(char shape, char side) const
    {
        return shapes.at(shape).find(side) != std::string::npos;
    }

    bool inside(long x, long y) const
    {
        return x >= 0 && x < width && y >= 0 && y < height;
    }

    board_type read_board()
    {
        auto input = transform_input_into_char_array(input_reader());
        height = static_cast<long>(input.size());
        width = input.empty() ? 0 : static_cast<long>(input[0].size());
        board_type board(height, std::vector<std::set<char>>(width));
        trace_count = 0;

        utility::arrays::foreach_in_2d_array<long>(input, [&](const auto& pos, char tile)
            {
                if (tile != '#')
                {
                    trace_count++;
                    if (tile == '.')
                    {
                        for (const auto& [shape, connections] : shapes)
                            board[pos.y][pos.x].insert(shape);
                    }
                    else
                    {
                        board[pos.y][pos.x].insert(tile);
                    }
                }
            });

        return board;
    }

    void queue_neighbors(const board_type& board, long x, long y, queue_type& q) const
    {
        utility::geometry::do_for_adjacent<long>(width, height, x, y, adjacent,
            [&](long nx, long ny)
            {
                if (!board[ny][nx].empty()) q.push({ nx, ny });
            });
    }

    bool fits(const board_type& board, long x, long y, char shape) const
    {
        bool valid = true;

        for (const auto& d : directions)
        {
            long nx = x + d.dx;
            long ny = y + d.dy;
            bool connection = connects(shape, d.side);
            bool supported = false;

            if (!inside(nx, ny) || board[ny][nx].empty())
            {
                supported = !connection;
            }
            else
            {
                for (char neighbor : board[ny][nx])
                    if (connection == connects(neighbor, d.opposite)) supported = true;
            }

            if (!supported) valid = false;
        }

        return valid;
    }

    // Reduce options using the four neighboring tiles.
    bool propagate(board_type& board, queue_type& q) const
    {
        bool valid = true;

        while (!q.empty() && valid)
        {
            auto [x, y] = q.front();
            q.pop();
            std::set<char> remaining;

            for (char shape : board[y][x])
                if (fits(board, x, y, shape)) remaining.insert(shape);

            if (remaining.empty())
            {
                valid = false;
            }
            else if (remaining != board[y][x])
            {
                board[y][x] = std::move(remaining);
                queue_neighbors(board, x, y, q);
            }
        }

        return valid;
    }

    queue_type all_traces(const board_type& board) const
    {
        queue_type q;
        utility::arrays::for_2d_rectangle_space<long>(0, width, 0, height, [&](long x, long y)
            {
                if (!board[y][x].empty()) q.push({ x, y });
            });
        return q;
    }

    bool certain_connection(const std::set<char>& options, char side) const
    {
        return !options.empty() && std::all_of(options.begin(), options.end(), [&](char shape) { return connects(shape, side); });
    }

    struct component_info
    {
        std::vector<std::vector<int>> id;
        std::vector<size_t> sizes;
        bool valid = true;
    };

    // Group tiles already connected by certain connections.
    component_info find_components(const board_type& board) const
    {
        component_info result;
        result.id = std::vector<std::vector<int>>(height, std::vector<int>(width, -1));

        utility::arrays::for_2d_rectangle_space<long>(0, width, 0, height, [&](long x, long y)
            {
                if (!board[y][x].empty() && result.id[y][x] == -1)
                {
                    int id = static_cast<int>(result.sizes.size());
                    size_t count = 0;
                    size_t connection_count = 0;
                    queue_type q;
                    q.push({ x, y });
                    result.id[y][x] = id;

                    while (!q.empty())
                    {
                        auto [cx, cy] = q.front();
                        q.pop();
                        count++;

                        for (const auto& d : directions)
                        {
                            long nx = cx + d.dx;
                            long ny = cy + d.dy;
                            if (inside(nx, ny) && !board[ny][nx].empty() &&
                                certain_connection(board[cy][cx], d.side))
                            {
                                connection_count++;
                                if (result.id[ny][nx] == -1)
                                {
                                    result.id[ny][nx] = id;
                                    q.push({ nx, ny });
                                }
                            }
                        }
                    }

                    result.sizes.push_back(count);

                    // A closed component cannot later join the other traces.
                    if (connection_count == 2 * count && count < trace_count)
                        result.valid = false;
                }
            });

        return result;
    }

    // Remove choices that would close a loop before it covers the board.
    bool prevent_small_loops(board_type& board, queue_type& q, bool& changed) const
    {
        auto components = find_components(board);
        bool valid = components.valid;
        changed = false;

        if (valid)
        {
            utility::arrays::for_2d_rectangle_space<long>(0, width, 0, height, [&](long x, long y)
                {
                    if (!board[y][x].empty())
                    {
                        // Only right and down: every connection is checked once.
                        for (const auto& d : forward)
                        {
                            long nx = x + d.dx;
                            long ny = y + d.dy;
                            int id = components.id[y][x];

                            if (inside(nx, ny) && components.id[ny][nx] == id &&
                                components.sizes[id] < trace_count &&
                                !certain_connection(board[y][x], d.side))
                            {
                                std::set<char> remaining;
                                for (char shape : board[y][x])
                                    if (!connects(shape, d.side)) remaining.insert(shape);

                                if (remaining.empty())
                                {
                                    valid = false;
                                }
                                else if (remaining != board[y][x])
                                {
                                    board[y][x] = std::move(remaining);
                                    q.push({ x, y });
                                    queue_neighbors(board, x, y, q);
                                    changed = true;
                                }
                            }
                        }
                    }
                });
        }

        return valid;
    }

    uint64_t print_time(const board_type& board) const
    {
        uint64_t result = 0;

        utility::arrays::for_2d_rectangle_space<long>(0, width, 0, height, [&](long x, long y)
            {
                if (board[y][x].size() == 1)
                {
                    uint64_t factor = 1 + static_cast<uint64_t>(y) +
                        1000 * static_cast<uint64_t>(x);
                    result += print_times.at(*board[y][x].begin()) * factor;
                }
            });

        return result;
    }

    // Use deductions only; do not guess an unresolved shape.
    bool solve_circuit(board_type& board) const
    {
        queue_type q = all_traces(board);
        bool changed = true;
        bool valid = true;

        while (valid && changed)
        {
            valid = propagate(board, q);
            if (valid) valid = prevent_small_loops(board, q, changed);
        }

        bool complete = true;
        if (valid)
        {
            utility::arrays::for_2d_rectangle_space<long>(0, width, 0, height, [&](long x, long y)
                {
                    if (board[y][x].size() > 1)
                        complete = false;
                });
        }

        if (valid && complete)
        {
            auto components = find_components(board);
            return components.valid && components.sizes.size() == 1;
        }

        return false;
    }

    void run_internal() override
    {
        board_type board = read_board();
        queue_type q = all_traces(board);
        propagate(board, q);
        set_star1_result(print_time(board));
        solve_circuit(board);
        set_star2_result(print_time(board));
    }
};
