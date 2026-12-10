#pragma once
#include "helper.h"
using namespace utility::io;

template<>
class day<25, 2026> : public day_base<25,2026>
{
    inline bool is_test() const override { return false; }

    std::map<size_t, std::set<size_t>> graph;
    std::map<size_t, bool> on_off;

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

    void print_screen(const std::vector<std::vector<char>>& s) const
    {
        for (size_t y = 0; y < s.size(); y++)
        {
            for (size_t x = 0; x < s[0].size(); x++)
            {
                std::cout << s[y][x];
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }

    void run_internal() override
    {
        size_t sum_1 = 0;
        size_t sum_2 = 0;

        input_reader().read_by_line_until_condition_met_or_eof<size_t>(file_reader::empty_line_condition(), [&](const auto& line, const auto)
        {
            auto pos = line.find("->");
            auto [o_f, from] = vector_to_pair<std::string>(split(line.substr(0, pos - 1),' '));
            auto cons = split(line.substr(pos + 3), ',');
            on_off[stoull(from)] = o_f == "ON";
            for (const auto to_str : cons)
            {
                graph[stoull(from)].insert(stoull(to_str));
                if (!on_off.contains(stoull(to_str)))
                {
                    on_off[stoull(to_str)] = false;
                }
                graph[stoull(to_str)].insert(stoull(from));
            }
        });

        std::vector<size_t> corners;
        for (auto& [id, neighbors] : graph)
        {
            if (neighbors.size() == 2) corners.push_back(id);
        }

        for (auto c : corners)
        {
            auto cornerA = c;
            auto dA = distances(cornerA);
            std::vector<std::pair<size_t, size_t>> cornersB;

            for (auto cB : corners)
            {
                if (cB != cornerA)
                {
                    const auto distance = dA.at(cB);
                    if ((cornersB.size() == 1) && (cornersB[0].second > distance)) cornersB.clear();
                    if ((cornersB.empty()) || cornersB[0].second == distance) cornersB.push_back({ cB, distance });
                }
            }

            for (auto cornerB : cornersB)
            {
                auto dB = distances(cornerB.first);
                size_t side = dA[cornerB.first];
                
                auto position = [&](size_t id)
                {
                    size_t x = (dA[id] - dB[id] + side) / 2;
                    size_t y = dA[id] - x;
                    return std::pair<size_t, size_t>{x, y};
                };

                std::vector<std::vector<char>> screen(side + 1, std::vector<char>(side + 1, '.'));
                for (const auto& [id, neighbors] : graph)
                {
                    if (on_off.at(id))
                    {
                        auto p = position(id);
                        screen[p.second][p.first] = '#';
                    }
                }
                print_screen(screen);
            }
        }
    }
};