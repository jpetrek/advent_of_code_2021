#pragma once
#include "helper.h"

template<>
class day<1, 2026> : public day_base<1,2026>
{
    inline bool is_test() const override { return false; }
    void run_internal() override
    {
        std::map<unsigned long, size_t> number_map;
        
        input_reader().read_by_line_until_condition_met_or_eof<size_t>(file_reader::no_condition(), [&](const auto& line, const auto)
            {
                modify_value_in_map_safe<unsigned long, size_t>(number_map, std::stoul(line), 0, [](const auto& val) { return val + 1; });
            });
        std::vector<std::pair<unsigned long, size_t>> v;
        
        for (const auto& mi : number_map)
        {
            v.push_back(mi);
        }

        std::sort(std::begin(v), std::end(v), [](const auto& v1, const auto& v2) {return v1.second > v2.second; });
        set_star1_result(v[0].first*v[1].first *v[2].first);
        set_star2_result(v[v.size() -1].first * v[v.size() - 2].first * v[v.size() - 3].first);
    }
};