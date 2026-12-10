#pragma once
#include "helper.h"
using namespace utility::io;

typedef point_2d_generic<int64_t> position;

template<>
class day<7, 2026> : public day_base<7,2026>
{
    inline bool is_test() const override { return false; }

    std::string solve(const std::map<std::string, int>& variables, const std::vector<std::vector<std::string>>& rules, const std::string target_variable) const 
    {
        auto id = variables;

        int number_of_variables = 0;
        for (auto& [name, index] : id)
        {
            if (name != target_variable) index = number_of_variables++;
        }
        id[target_variable] = number_of_variables++;

        std::vector<std::vector<double>> m(rules.size(), std::vector<double>(number_of_variables + 2, 0));
        for (int i = 0; i < (int)rules.size(); i++)
        {
            auto& r = rules[i];
            m[i][id[r[0]]] += 1;

            if (r[2] == "at") {
                m[i][number_of_variables] = stod(r[3]);
                m[i][number_of_variables + 1] = stod(r[4]);
            }
            else if (r[2] == "between") {
                m[i][id[r[0]]] += 1;
                m[i][id[r[3]]] -= 1;
                m[i][id[r[5]]] -= 1;
            }
            else {
                m[i][id[r[5]]] -= 1;
                m[i][number_of_variables] = stod(r[2]);
                m[i][number_of_variables + 1] = stod(r[3]);
            }
        }

        m = gaussian_elimination(m, number_of_variables);

        const double eps = 1e-9;
        size_t targetColumn = number_of_variables - 1;
        for (const auto& r : m) {
            bool isolated = abs(r[targetColumn]) >= eps;
            for (size_t col = 0; col < targetColumn; col++)
            {
                if (abs(r[col]) >= eps)
                    isolated = false;
            }

            if (isolated)
            {
                double coefficient = r[targetColumn];
                return std::to_string(llround(r[number_of_variables] / coefficient)) + "," + std::to_string(llround(r[number_of_variables + 1] / coefficient));
            }
        }
        return "No unique solution for target variable '" +target_variable+"'";
    }

    void run_internal() override
    {
        std::vector<std::vector<std::string>> rules;
        std::map<std::string, int> variables;

        input_reader().read_by_line_until_condition_met_or_eof<size_t>(file_reader::no_condition(), [&](const auto& l, const auto line_number)
            {
                auto line = l;

                replace(line.begin(), line.end(), ',', ' ');
                std::stringstream in(line);
                std::vector<std::string> r;
                std::string word;
                while (in >> word) r.push_back(word);

                if (!r.empty())
                {
                    variables[r[0]] = 0;

                    if (r[2] == "between") 
                    {
                        variables[r[3]] = 0;
                        variables[r[5]] = 0;
                    }
                    else if (r[2] != "at") 
                    {
                        variables[r[5]] = 0;
                    }
                    rules.push_back(r);
                }
            });

        set_star1_result(solve(variables, rules, "SHOVEL"));
        set_star2_result(solve(variables, rules, "X"));
    }
};
