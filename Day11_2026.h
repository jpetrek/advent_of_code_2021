#pragma once
#include "helper.h"
using namespace utility::arrays;
using namespace utility::string;
using namespace utility::math;

struct instruction
{
    bool is_adding;                // true: acc + value; false: value - acc
    std::int64_t value;
    char comparison = 0;     // '<', '>', or 0 for no condition
    std::int64_t threshold = 0;
};

typedef utility::geometry::interval_generic<std::int64_t> interval;

template<>
class day<11, 2026> : public day_base<11,2026>
{
    std::uint64_t solve_star1(const std::vector<instruction>& instructions) const
    {
        std::int64_t acc = 2026;
        for (const auto& item : instructions)
        {
            if (item.comparison == 0 || (item.comparison == '<' && acc < item.threshold) || (item.comparison == '>' && acc > item.threshold))
            {
                acc = item.is_adding ? acc + item.value : item.value - acc;
            }
        }
        return acc;
    }
    
    std::uint64_t solve_star2(const std::vector<instruction>& instructions) const
    {
        std::vector<interval> values = { {2026, 2026} };

        for_each_backwards(instructions, [&](const auto& item)
            {
                std::vector<interval> previous;

                for (const auto& range : values)
                {
                    if (item.comparison == '<')
                    {
                        interval skipped = { std::max(range.min, item.threshold), range.max };
                        if (skipped.min <= skipped.max) previous.push_back(skipped);
                    }
                    else if (item.comparison == '>')
                    {
                        interval skipped = { range.min, std::min(range.max, item.threshold) };
                        if (skipped.min <= skipped.max) previous.push_back(skipped);
                    }

                    interval executed = item.is_adding ? interval(range.min - item.value, range.max - item.value) : interval(item.value - range.max, item.value - range.min);

                    if (item.comparison == '<')
                        executed.max = std::min(executed.max, item.threshold - 1);
                    else if (item.comparison == '>')
                        executed.min = std::max(executed.min, item.threshold + 1);

                    if (executed.min <= executed.max) previous.push_back(executed);
                }

                values = utility::geometry::merge_intervals(std::move(previous));
            });

        return accumulate_generic<uint64_t>(values, 0, [](const auto r, const auto v)
            {
                return r + static_cast<std::uint64_t>(v.max - v.min + 1);
            });
    }
    
    
    inline bool is_test() const override { return false; }
    void run_internal() override
    {
        std::vector<instruction> instructions;
        input_reader().read_by_line_until_condition_met_or_eof<size_t>( utility::io::file_reader::no_condition(), [&](const auto& line, const auto)
            {
                auto parts = utility::string::split(line, ' ');
                instruction item;
                item.is_adding = parts[2] == "acc";
                item.value = std::stoll(item.is_adding ? parts[4] : parts[2]);
                if (parts.size() > 5)
                {
                    item.comparison = parts[7][0];
                    item.threshold = std::stoll(parts[8]);
                }

                instructions.push_back(item);
            });
        set_star1_result(solve_star1(instructions));
        set_star2_result(solve_star2(instructions));
    }
};