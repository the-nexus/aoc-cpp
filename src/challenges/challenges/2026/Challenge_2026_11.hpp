
#pragma once

#include "challenges/Challenge.hpp"

#include <deque>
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
            ReadOperations(operations);

            outAnswer << Evaluate(operations, 2026);
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            std::vector<Operation> operations;
            ReadOperations(operations);

            std::unordered_set<IntegerType> inputs;
            ReverseEvaluate(operations, 2026, inputs);
            outAnswer << inputs.size();

            //outAnswer << ReverseEvaluateRecursive(operations, 2026, operations.size());
        }

    private:
        void ReadOperations(std::vector<Operation>& outOperations) const
        {
            const std::vector<std::string>& inputLines = GetInputLines();
            std::deque<Operation> operations;
            std::vector<std::string> inputArgs;
            inputArgs.reserve(9);

            for (const std::string& inputLine : inputLines)
            {
                Operation& op = operations.emplace_back();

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

            // Compact operations
            outOperations.reserve(operations.size());
            outOperations.push_back(operations.front());
            operations.pop_front();

            while (!operations.empty())
            {
                Operation& backOperation = outOperations.back();
                Operation& nextOperation = operations.front();
                if (backOperation._condition.has_value() || nextOperation._condition.has_value())
                {
                    outOperations.push_back(nextOperation);
                    operations.pop_front();
                    continue;
                }

                if (nextOperation._isAdd)
                {
                    if (backOperation._isAdd)
                    {
                        backOperation._isAdd = true;
                        backOperation._value = nextOperation._value + backOperation._value;
                    }
                    else
                    {
                        backOperation._isAdd = false;
                        backOperation._value = nextOperation._value + backOperation._value;
                    }
                }
                else
                {
                    if (backOperation._isAdd)
                    {
                        backOperation._isAdd = false;
                        backOperation._value = nextOperation._value - backOperation._value;
                    }
                    else
                    {
                        backOperation._isAdd = true;
                        backOperation._value = nextOperation._value - backOperation._value;
                    }
                }

                operations.pop_front();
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
            std::deque<IntegerType> outputs;
            std::deque<IntegerType> inputs;
            inputs.push_back(result);

            for (size_t i = operations.size(); i > 0; --i)
            {
                std::swap(inputs, outputs);
                inputs.clear();
                
                std::cout << i << " : " << outputs.size() << std::endl;

                const Operation& operation = operations[i - 1];
                while (!outputs.empty())
                {
                    const IntegerType output = outputs.front();
                    outputs.pop_front();

                    const IntegerType input = operation._isAdd ? output - operation._value : operation._value - output;

                    if (!operation._condition.has_value())
                    {
                        inputs.push_back(input);
                        continue;
                    }

                    const Condition& condition = operation._condition.value();
                    if (condition._isGreater ? input > condition._value : input < condition._value)
                    {
                        inputs.push_back(input);
                    }

                    if (condition._isGreater ? output <= condition._value : output >= condition._value)
                    {
                        inputs.push_back(output);
                    }
                }
            }

            outInputs.reserve(inputs.size());
            while (!inputs.empty())
            {
                outInputs.emplace(inputs.front());
                inputs.pop_front();
            }
        }

        static size_t ReverseEvaluateRecursive(const std::vector<Operation>& operations, const IntegerType result, const size_t operationIndex)
        {
            if (operationIndex == 0)
            {
                return 1;
            }

            const Operation& operation = operations[operationIndex - 1];
            const IntegerType input = operation._isAdd ? result - operation._value : operation._value - result;

            if (!operation._condition.has_value())
            {
                return ReverseEvaluateRecursive(operations, input, operationIndex - 1);
            }

            size_t inputCount = 0;
            const Condition& condition = operation._condition.value();

            if (condition._isGreater ? input > condition._value : input < condition._value)
            {
                inputCount += ReverseEvaluateRecursive(operations, input, operationIndex - 1);
            }

            if (condition._isGreater ? result <= condition._value : result >= condition._value)
            {
                inputCount += ReverseEvaluateRecursive(operations, result, operationIndex - 1);
            }

            return inputCount;
        }
    };
}
