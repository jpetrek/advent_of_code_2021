#pragma once
#include "helper.h"
using namespace utility::io;

template<>
class day<8, 2026> : public day_base<8,2026>
{       
    auto get_source_char_based_on_index_in_expaned_seed(const size_t password_index, const std::string seed, const size_t steps) const
    {
        auto index = password_index;
        auto k = steps;
        while (k > 0)
        {
            auto previousLength = (seed.size()) + (k - 1) * k / 2;
            if (index >= previousLength) index = 2 * k - 2 - (index - previousLength);
            k--;
        }
        return seed[index];
    };
    
    auto get_password(const std::string& seed, size_t start, size_t length) const
    {
        const size_t end = start - 1 + length;
        size_t steps = 0;
        while ((seed.size()) + steps * (steps + 1) / 2 < end) ++steps;

        std::string result;
        for (size_t i = start - 1; i < end; ++i) 
        {
            result.push_back(get_source_char_based_on_index_in_expaned_seed(i, seed, steps));
        }
        return result;
    }

    inline bool is_test() const override { return false; }
    void run_internal() override
    {
        auto seed = split(input_reader().get_line(),' ')[1];
        auto start = stoull(split(input_reader().get_line(), ' ')[2]);
        auto length = stoull(split(input_reader().get_line(), ' ')[2]);
        set_star1_result(get_password(seed, start, length));
        set_star2_result(get_password(seed, start + 100000000000000, length));
    }
};