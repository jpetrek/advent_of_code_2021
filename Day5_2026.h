#pragma once
#include "helper.h"

using namespace utility::io;

template<>
class day<5, 2026> : public day_base<5,2026>
{
    inline bool is_test() const override { return false; }

    size_t press_button(const size_t x, const std::string& b) const
    {
        if (b == "bksp") return x / 10;

        if (b[0] == '*') return x * stoull(b.substr(1));

        if (b[0] == '/') return x / stoull(b.substr(1));

        if (b == "oct") 
        {
            std::stringstream s;
            s << std::oct << x;
            return stoull(s.str());
        }

        auto arrow = b.find("->");
        if (arrow != std::string::npos) 
        {
            std::string s = std::to_string(x);
            std::replace(s.begin(), s.end(), b.substr(0, arrow)[0], b.substr(arrow + 2)[0]);
            return stoull(s);
        }

        return stoull(std::to_string(x) + b);
    }

    size_t solve(const std::vector<std::string>& buttons, const bool part2) const
    {
        std::set<size_t> visited = { 0 };
        std::vector<size_t> current = { 0 };

        for (size_t step = 0; !current.empty() && (part2 || step < 3); step++) 
        {
            std::vector<size_t> next;

            for (size_t x : current) 
            {
                for (const std::string& button : buttons) 
                {
                    size_t result = press_button(x, button);
                    if (!(part2 && result > 9999))
                    {
                        if (!visited.contains(result))
                        {
                            visited.insert(result);
                            next.push_back(result);
                        }
                    }
                }
            }

            current = next;
        }

        return accumulate<size_t>(visited, 0);
    }

    void run_internal() override
    {
        auto buttons = split_and_convert<std::string>(input_reader().get_line(), ' ', [](const auto& s) 
        {
            return s.substr(1, s.size() - 2);
        });

        set_star1_result(solve(buttons, false));
        set_star2_result(solve(buttons, true));
    }
};