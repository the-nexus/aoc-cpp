
#pragma once

#include "challenges/Challenge.hpp"

#include <optional>
#include <vector>

namespace aoc::challenges
{
    class Challenge_2026_4 final : public Challenge<2026, 4>
    {
        using Super = Challenge<2026, 4>;

    public:
        Challenge_2026_4(std::vector<std::string>&& inputLines)
            : Super(std::move(inputLines))
        {}

        void RunPartOne(std::ostream& outAnswer) override
        {
            std::vector<char> instructions;
            size_t totalInstructions = 0;

            for (const std::string& barcode : GetInputLines())
            {
                if (FindInstructions(barcode, instructions))
                {
                    totalInstructions += instructions.size();
                }
            }

            outAnswer << totalInstructions;
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            size_t totalSize = 0;
            for (const std::string& barcode : GetInputLines())
            {
                totalSize += barcode.size();
            }

            std::string largeBarcode(totalSize, '#');
            size_t tokenIndex = 0;
            for (const std::string& barcode : GetInputLines())
            {
                for (const char token : barcode)
                {
                    largeBarcode[tokenIndex++] = token;
                }
            }

            std::vector<char> instructions;
            FindInstructions(largeBarcode, instructions);

            outAnswer << instructions.size();
        }

    private:
        static bool FindInstructions(const std::string& barcode, std::vector<char>& outInstructions)
        {
            outInstructions.clear();
            outInstructions.reserve(barcode.size());

            while (outInstructions.size() < barcode.size())
            {
                outInstructions.push_back('?');
                if (BuildInstructions(barcode, outInstructions))
                {
                    return true;
                }
            }

            outInstructions.clear();
            return false;
        }

        static bool BuildInstructions(const std::string& barcode, std::vector<char>& outInstructions)
        {
            const size_t instructionCount = outInstructions.size();
            for (size_t instructionIndex = 0; instructionIndex < instructionCount; ++instructionIndex)
            {
                char& instruction = outInstructions[instructionIndex];
                instruction = '?';

                for (size_t tokenIndex = instructionIndex; tokenIndex < barcode.size(); tokenIndex += instructionCount)
                {
                    const char token = barcode[tokenIndex];
                    if (token != '?')
                    {
                        if (instruction == '?')
                        {
                            instruction = token;
                        }
                        else if (instruction != token)
                        {
                            return false;
                        }
                    }
                }
            }

            return true;
        }
    };
}
