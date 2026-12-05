#pragma once
#include "helper.h"

template<>
class day<4, 2026> : public day_base<4,2026>
{
    inline bool is_test() const override { return false; }
  
    int shortestPeriod(const std::string& barcode) 
    {
        int n = static_cast<int>(barcode.size());

        for (int period = 1; period <= n; ++period) 
        {
            std::vector<char> color(period, '?');
            bool valid = true;

            for (int i = 0; i < n; ++i) 
            {
                if (barcode[i] == '?') 
                {
                    continue;
                }

                int position = i % period;

                if (color[position] != '?' &&
                    color[position] != barcode[i]) {
                    valid = false;
                    break;
                }

                color[position] = barcode[i];
            }

            if (valid) {
                return period;
            }
        }

        return n;
    }
    
    void run_internal() override
    {
        size_t sum_1 = 0;

        std::string  all;
        while (!input_reader().is_end_of_file())
        {
            auto l = input_reader().get_line();
            all += l;
            sum_1+= shortestPeriod(l);
        }

        set_star1_result(sum_1);
        set_star2_result(shortestPeriod(all));
    }
};