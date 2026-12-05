
#pragma once

#include "challenges/Challenge.hpp"

#include <unordered_set>

#include <core/manip/StringSplitter.hpp>

namespace aoc::challenges
{
    class Challenge_2026_5 final : public Challenge<2026, 5>
    {
        using Super = Challenge<2026, 5>;

        enum class InstructionType
        {
            Append,
            Multiply,
            Divide,
            Replace,
            ToOctal,
            Backspace
        };

        struct Instruction
        {
            unsigned int _valueA = 0;
            unsigned int _valueB = 0;
            InstructionType _type = InstructionType::Append;
        };

    public:
        Challenge_2026_5(std::vector<std::string>&& inputLines)
            : Super(std::move(inputLines))
        {}

        void RunPartOne(std::ostream& outAnswer) override
        {
            std::vector<Instruction> instructions;
            ReadInstructions(instructions);

            std::unordered_set<unsigned int> uniqueDisplays;
            uniqueDisplays.reserve(instructions.size() * instructions.size() * instructions.size());
            FindRecursiveUniqueDisplays(uniqueDisplays, instructions, 0, 3);

            unsigned int sum = 0;
            for (const unsigned int display : uniqueDisplays)
            {
                sum += display;
            }

            outAnswer << sum;
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            std::vector<Instruction> instructions;
            ReadInstructions(instructions);

            std::unordered_set<unsigned int> uniqueDisplays;
            FindAllUniqueDisplays(uniqueDisplays, instructions);

            unsigned int sum = 0;
            for (const unsigned int display : uniqueDisplays)
            {
                sum += display;
            }

            outAnswer << sum;
        }

    private:
        void ReadInstructions(std::vector<Instruction>& outInstructions) const
        {
            const std::string& inputLine = GetInputLine(0);
            outInstructions.reserve(inputLine.size() / 3);

            const auto toDigit = [](const char token) { return static_cast<unsigned int>(token - '0'); };

            for (size_t i = 1; i < inputLine.size(); i += 3) // "[] "
            {
                Instruction& instruction = outInstructions.emplace_back();

                const char firstToken = inputLine[i];
                const char secondToken = inputLine[i + 1];
                if (firstToken >= 'a' && firstToken <= 'z')
                {
                    if (firstToken == 'b')
                    {
                        instruction._type = InstructionType::Backspace;
                        i += 4; // "bksp"
                    }
                    else // firstToken == 'o'
                    {
                        instruction._type = InstructionType::ToOctal;
                        i += 3; // "oct"
                    }
                }
                else if (firstToken >= '0' && firstToken <= '9')
                {
                    if (secondToken == ']')
                    {
                        instruction._type = InstructionType::Append;
                        instruction._valueA = toDigit(firstToken);
                        i += 1; // "A"
                    }
                    else // secondToken == '-'
                    {
                        instruction._type = InstructionType::Replace;
                        instruction._valueA = toDigit(firstToken);
                        instruction._valueB = toDigit(inputLine[i + 3]);
                        i += 4; // "A->B"
                    }
                }
                else // symbols
                {
                    if (firstToken == '*')
                    {
                        instruction._type = InstructionType::Multiply;
                        instruction._valueA = toDigit(secondToken);
                        i += 2; // "*A"
                    }
                    else // firstToken == '/'
                    {
                        instruction._type = InstructionType::Divide;
                        instruction._valueA = toDigit(secondToken);
                        i += 2; // "/A"
                    }
                }
            }
        }

        static unsigned int Perform(const Instruction& instruction, const unsigned int display)
        {
            unsigned int nextDisplay = display;
            switch (instruction._type)
            {
            case InstructionType::Append:
                nextDisplay = display * 10 + instruction._valueA;
                break;

            case InstructionType::Multiply:
                nextDisplay = display * instruction._valueA;
                break;

            case InstructionType::Divide:
                nextDisplay = display / instruction._valueA;
                break;

            case InstructionType::Replace:
                nextDisplay = Replace(display, instruction._valueA, instruction._valueB);
                break;

            case InstructionType::ToOctal:
                nextDisplay = ToOctal(display);
                break;

            case InstructionType::Backspace:
                nextDisplay = display / 10;
                break;
            }

            return nextDisplay <= 9999 ? nextDisplay : display;
        }

        static unsigned int Replace(unsigned int display, const unsigned int sourceValue, const unsigned int targetValue)
        {
            unsigned int result = 0;
            unsigned int offset = 1;

            do
            {
                unsigned int digit = display % 10;
                if (digit == sourceValue)
                {
                    digit = targetValue;
                }

                result += digit * offset;
                offset *= 10;
                display /= 10;
            }
            while (display != 0);

            return result;
        }

        static unsigned int ToOctal(unsigned int display)
        {
            unsigned int result = 0;
            unsigned int offset = 1;

            while (display != 0)
            {
                result += (display % 8) * offset;
                offset *= 10;
                display /= 8;
            }

            return result;
        }

        static void FindRecursiveUniqueDisplays(std::unordered_set<unsigned int>& outUniqueDisplays, const std::vector<Instruction>& instructions, unsigned int const display, const unsigned int maxDepth, const unsigned int depth = 0)
        {
            if (outUniqueDisplays.find(display) == std::end(outUniqueDisplays))
            {
                outUniqueDisplays.emplace(display);
            }

            if (depth == maxDepth)
            {
                return;
            }

            unsigned int sum = display;
            const unsigned int nextDepth = depth + 1;

            for (const Instruction& instruction : instructions)
            {
                const unsigned int nextDisplay = Perform(instruction, display);
                if (nextDisplay != display)
                {
                    FindRecursiveUniqueDisplays(outUniqueDisplays, instructions, nextDisplay, maxDepth, nextDepth);
                }
            }
        }

        static void FindAllUniqueDisplays(std::unordered_set<unsigned int>& outUniqueDisplays, const std::vector<Instruction>& instructions)
        {
            outUniqueDisplays.reserve(instructions.size() * instructions.size() * instructions.size());
            outUniqueDisplays.emplace(0);

            std::vector<unsigned int> displayQueue;
            displayQueue.reserve(instructions.size() * instructions.size() * instructions.size());
            displayQueue.push_back(0);

            for (size_t displayIndex = 0; displayIndex < displayQueue.size(); ++displayIndex)
            {
                const unsigned int display = displayQueue[displayIndex];
                for (const Instruction& instruction : instructions)
                {
                    const unsigned int nextDisplay = Perform(instruction, display);
                    if (nextDisplay == display)
                    {
                        // Has not changed, no need to explore again since we're already exploring it
                        continue;
                    }

                    if (outUniqueDisplays.find(nextDisplay) != std::end(outUniqueDisplays))
                    {
                        // Already in the set, which means its already explored or is already queued to be explored
                        continue;
                    }

                    outUniqueDisplays.emplace(nextDisplay);
                    displayQueue.push_back(nextDisplay);
                }
            }
        }
    };
}
