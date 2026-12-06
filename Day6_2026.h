#pragma once
#include "helper.h"
using namespace utility::io;

template<>
class day<6, 2026> : public day_base<6,2026>
{
    inline bool is_test() const override { return false; }

    std::map<size_t, std::set<size_t>> graph;

    std::map<size_t, size_t> distances(size_t start) 
    {
        std::map<size_t, size_t> d;
        std::queue<size_t> q;

        d[start] = 0;
        q.push(start);

        while (!q.empty()) 
        {
            auto current = q.front();
            q.pop();
            for (auto next : graph[current]) 
            {
                if (!d.count(next)) 
                {
                    d[next] = d[current] + 1;
                    q.push(next);
                }
            }
        }
        return d;
    }

    void run_internal() override
    {
        input_reader().read_by_line_until_condition_met_or_eof<size_t>(file_reader::empty_line_condition(), [&](const auto& line, const auto)
        {
            auto all = split(line, '-');
            for (const auto to_str : split(all[1], ','))
            {
                graph[stoull(all[0])].insert(stoull(to_str));
                graph[stoull(to_str)].insert(stoull(all[0]));
            }
        });

        std::vector<size_t> corners;
        for (auto& [id, neighbors] : graph)
        {
            if (neighbors.size() == 2) corners.push_back(id);
        }

        auto cornerA = corners.at(0);
        auto dA = distances(cornerA);
        auto cornerB = dA.at(corners[1]) < dA.at(corners[2]) ? corners[1] : corners[2];
        auto dB = distances(cornerB);
        size_t side = dA[cornerB];

        auto position = [&](size_t id) 
            {
                size_t x = (dA[id] - dB[id] + side) / 2;
                size_t y = dA[id] - x;
                return std::pair<size_t, size_t>{x, y};
            };

        for (const auto& [id, neighbors] : graph) 
        {
            if (position(id) == std::pair<size_t, size_t>{side / 2, side / 2}) 
            {
                set_star1_result(id);
                break;
            }
        }

        auto transform = [&](const size_t id, const bool swap_axes, const long sx, const long sy) 
        {
            auto [x, y] = position(id);
            if (swap_axes) std::swap(x, y);
            return std::pair<size_t, size_t>{sx* x, sy* y};
        };

        for (long swapAxes = 0; swapAxes < 2; swapAxes++) 
        {
            for (long sx : {-1, 1}) 
            {
                for (long sy : {-1, 1}) 
                {
                    auto [x1, y1] = transform(1, swapAxes, sx, sy);
                    long dx = static_cast<long>(47 - x1);
                    long dy = static_cast<long>(30 - y1);

                    auto placed = [&](size_t id, long dx, long dy) 
                    {
                        auto [x, y] = transform(id, swapAxes, sx, sy);
                        return std::pair<size_t, size_t>{x + dx, y + dy};
                    };

                    if (placed(2, dx, dy) == std::pair<size_t, size_t>{29, 59} && placed(3, dx, dy) == std::pair<size_t, size_t>{56, 35})
                    {
                        auto [x, y] = placed(2026, dx, dy);
                        set_star2_result(std::to_string(x) + "," + std::to_string(y));
                    }
                }
            }
        }
    }
};