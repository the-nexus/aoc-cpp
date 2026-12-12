
#pragma once

#include "challenges/Challenge.hpp"

#include <optional>

#include "core/manip/StringSplitter.hpp"

namespace aoc::challenges
{
    class Challenge_2026_11 final : public Challenge<2026, 11>
    {
        using Super = Challenge<2026, 11>;
        using IntegerType = long long;
        using IntegerRange = std::pair<IntegerType, IntegerType>;

        struct Condition
        {
            IntegerType _value = 0;
            bool _isGreater = true;
        };

        struct Operation
        {
            std::optional<Condition> _condition;
            IntegerType _value = 0;
            bool _isAdd = true;
        };

    public:
        Challenge_2026_11(std::vector<std::string>&& inputLines)
            : Super(std::move(inputLines))
        {}

        void RunPartOne(std::ostream& outAnswer) override
        {
            std::vector<Operation> operations;
            ReadInput(operations);

            outAnswer << Evaluate(operations, 2026);
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            std::vector<Operation> operations;
            ReadInput(operations);

            std::vector<IntegerRange> ranges;
            ReverseEvaluate(operations, 2026, ranges);

            size_t inputCount = 0;
            for (const IntegerRange& range : ranges)
            {
                inputCount += (range.second - range.first) + 1;
            }

            outAnswer << inputCount;
        }

    private:
        void ReadInput(std::vector<Operation>& outOperations) const
        {
            const std::vector<std::string>& inputLines = GetInputLines();
            outOperations.reserve(inputLines.size());

            std::vector<std::string> inputArgs;
            inputArgs.reserve(9);

            for (const std::string& inputLine : inputLines)
            {
                Operation& op = outOperations.emplace_back();

                inputArgs.clear();
                core::StringSplitter::SplitString(inputLine, ' ', inputArgs);

                if (inputArgs[3][0] == '+')
                {
                    op._value = std::stoll(inputArgs[4]);
                    op._isAdd = true;
                }
                else
                {
                    op._value = std::stoll(inputArgs[2]);
                    op._isAdd = false;
                }

                if (inputArgs.size() > 5)
                {
                    op._condition = std::make_optional<Condition>();
                    op._condition->_value = std::stoll(inputArgs[8]);
                    op._condition->_isGreater = inputArgs[7][0] == '>';
                }
            }
        }

        static IntegerType Evaluate(const std::vector<Operation>& operations, const IntegerType input)
        {
            IntegerType acc = input;

            for (const Operation& operation : operations)
            {
                if (operation._condition.has_value())
                {
                    const Condition& condition = operation._condition.value();
                    const bool conditionResult = condition._isGreater ? acc > condition._value : acc < condition._value;
                    if (!conditionResult)
                    {
                        continue;
                    }
                }

                acc = operation._isAdd ? acc + operation._value : operation._value - acc;
            }

            return acc;
        }

        static void ReverseEvaluate(const std::vector<Operation>& operations, const IntegerType result, std::vector<IntegerRange>& outRanges)
        {
            std::vector<IntegerRange> newRanges;
            std::vector<IntegerRange> ranges;
            ranges.reserve(operations.size() * operations.size());
            ranges.emplace_back(result, result);

            for (auto it = std::crbegin(operations); it != std::crend(operations); ++it)
            {
                const Operation& operation = *it;
                newRanges.reserve(ranges.size() * 2);

                for (IntegerRange& range : ranges)
                {
                    const std::optional<IntegerRange> newRange = ReverseEvaluate(operation, range);
                    if (newRange.has_value())
                    {
                        ranges.push_back(newRange.value());
                    }
                }

                for (const IntegerRange& newRange : newRanges)
                {
                    ranges.push_back(newRange);
                }

                newRanges.clear();
            }

            MergeRanges(outRanges);
        }

        static std::optional<IntegerRange> ReverseEvaluate(const Operation& operation, IntegerRange& range)
        {
            IntegerRange newRange = range;
            if (operation._isAdd)
            {
                newRange.first = newRange.first - operation._value;
                newRange.second = newRange.second - operation._value;
            }
            else
            {
                newRange.first = operation._value - newRange.first;
                newRange.second = operation._value - newRange.second;
            }

            if (!operation._condition.has_value())
            {
                range = newRange;
                return std::nullopt;
            }

            const Condition& condition = operation._condition.value();
            if (condition._isGreater)
            {
                if (newRange.first > condition._value && newRange.second > condition._value)
                {
                    range = newRange;
                    return std::nullopt;
                }

                if (newRange.first <= condition._value && newRange.second <= condition._value)
                {
                    return std::nullopt;
                }

                const IntegerType delta = newRange.second - condition._value;
                newRange.first = condition._value + 1;
                range.second -= delta;
            }
            else
            {
                if (newRange.first < condition._value && newRange.second < condition._value)
                {
                    range = newRange;
                    return std::nullopt;
                }

                if (newRange.first >= condition._value && newRange.second >= condition._value)
                {
                    return std::nullopt;
                }

                const IntegerType delta = condition._value - newRange.first;
                newRange.second = condition._value - 1;
                range.first += delta;
            }

            return std::make_optional<IntegerRange>(newRange);
        }

        static void MergeRanges(std::vector<IntegerRange>& ranges)
        {
            size_t previousRangeCount = 0;
            do
            {
                previousRangeCount = ranges.size();

                for (size_t i = 1; i < ranges.size(); ++i)
                {
                    for (size_t j = i; j < ranges.size(); ++j)
                    {
                        IntegerRange& lhs = ranges[i - 1];
                        const IntegerRange& rhs = ranges[j];

                        if ((lhs.first <= lhs.first && lhs.second >= lhs.first) ||
                            (lhs.first <= rhs.second && lhs.second >= rhs.second))
                        {
                            lhs.first = lhs.first < rhs.first ? lhs.first : rhs.first;
                            lhs.second = lhs.second > rhs.second ? lhs.second : rhs.second;

                            std::swap(ranges[j], ranges.back());
                            ranges.pop_back();
                            --j; // Rewind to redo this index
                        }
                    }
                }
            }
            while (ranges.size() < previousRangeCount);
        }
    };
}
