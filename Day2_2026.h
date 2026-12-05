#pragma once
#include "helper.h"




template<>
class day<2, 2026> : public day_base<2,2026>
{
    const std::string order = "roygbvroygbv";
    size_t distance(const char pos, const char target) const
    {
        auto p1 = order.find(pos);
        return order.find(target, p1 + 1 ) - p1 ;
    }

    inline bool is_test() const override { return false; }
    void run_internal() override
    {
        std::map<char, size_t> instructions;
        
        size_t dist_1 = 0;
        size_t dist_2 = 0;
        while (!input_reader().is_end_of_file())
        {
            auto l = input_reader().get_line();
            char current = 'r';
            for (size_t i = 0; i < l.size(); i++)
            {
                modify_value_in_map_safe<char, size_t>(instructions, l[i], 0, [](const auto& val) { return val + 1; });
                dist_1 += distance(current, l[i]);
                current = l[i];
            }

            current = 'r';
            for (size_t i = 0; i < l.size(); i++)
            {
                size_t p = order.find(current, order.find(current) + 1) - order.find(current);
                bool used = false;
                while (!used)
                {
                    if (instructions[order[p]] > 0)
                    {
                        instructions[order[p]]--;
                        dist_2 += distance(current, order[p]);
                        used = true;
                        current = order[p];
                    }
                    else
                    {
                        p--;
                    }
                }
            }
        }
        set_star1_result(dist_1);
        set_star2_result(dist_2);
    }
};