
#pragma once

#include "challenges/Challenge.hpp"

#include <optional>
#include <unordered_set>

#include "core/manip/StringSplitter.hpp"

namespace aoc::challenges
{
    class Challenge_2026_11 final : public Challenge<2026, 11>
    {
        using Super = Challenge<2026, 11>;
        using IntegerType = long long;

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

            std::unordered_set<IntegerType> inputs;
            ReverseEvaluate(operations, 2026, inputs);

            outAnswer << inputs.size();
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

        static void ReverseEvaluate(const std::vector<Operation>& operations, const IntegerType result, std::unordered_set<IntegerType>& outInputs)
        {
            const size_t capacity = operations.size() * operations.size() * operations.size();
            outInputs.reserve(capacity);
            outInputs.emplace(result);

            std::unordered_set<IntegerType> newInputs;
            newInputs.reserve(capacity);

            for (size_t i = operations.size(); i > 0; --i)
            {
                newInputs.reserve(outInputs.size());

                const Operation& operation = operations[i - 1];
                for (const IntegerType& result : outInputs)
                {
                    const IntegerType input = operation._isAdd ? result - operation._value : operation._value - result;

                    if (!operation._condition.has_value())
                    {
                        newInputs.emplace(input);
                        continue;
                    }

                    const Condition& condition = operation._condition.value();
                    if (condition._isGreater ? input > condition._value : input < condition._value)
                    {
                        newInputs.emplace(input);
                    }

                    if (condition._isGreater ? result <= condition._value : result >= condition._value)
                    {
                        newInputs.emplace(result);
                    }
                }

                std::swap(newInputs, outInputs);
                newInputs.clear();

                //std::cout << i << " : " << outInputs.size() << std::endl;
            }
        }
    };
}
