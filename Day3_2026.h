#pragma once
#include "helper.h"
template<>
class day<3, 2026> : public day_base<3,2026>
{
    inline bool is_test() const override { return false; }
    
    bool is_bool_safe(const std::vector<std::vector<bool>> m, size_t x, size_t y)
    {
        if ((x >= m[0].size()) || (y >= m.size())) return false;
        return m[y][x];
    }
    
    void run_internal() override
    {
        std::vector<std::vector<bool>> map;
        size_t count_1 = 0;
        size_t count_2 = 0;
        while (!input_reader().is_end_of_file())
        {
            auto line = input_reader().get_line();
            std::vector<bool> bl;
            for (auto c : line)
            {
                bl.push_back(c == '#');
            }
            map.push_back(bl);
        }

        for (size_t y = 0; y < map.size(); y++)
        {
            for (size_t x = 0; x < map[0].size(); x++)
            {
                if (is_bool_safe(map, x, y))
                {
                    for (size_t x2 = x + 1; x2 < map[0].size(); x2++)
                    {
                        if (is_bool_safe(map, x2, y))
                        {
                            size_t d = x2 - x;
                            if (is_bool_safe(map, x, y + d) && is_bool_safe(map, x2, y + d)) count_1++;
                        }
                    }
                }
            }
        }

        for (size_t y = 0; y < map.size(); y++)
        {
            for (size_t x = 0; x < map[0].size(); x++)
            {
                if (is_bool_safe(map, x, y))
                {
                    for (size_t y2 = y; y2 < map.size(); y2++)
                    {
                        for (size_t x2 = x + 1; x2 < map[0].size(); x2++)
                        {
                            if (is_bool_safe(map, x2, y2))
                            {
                                size_t dx = x2 - x;
                                size_t dy = y2 - y;
                                if (is_bool_safe(map, x - dy, y + dx) && is_bool_safe(map, x2 - dy, y2 + dx)) count_2++;
                            }
                        }
                    }
                }
            }
        }

        set_star1_result(count_1);
        set_star2_result(count_2);
    }
};