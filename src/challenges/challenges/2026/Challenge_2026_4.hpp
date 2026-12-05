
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
                FindShortestInstructions(barcode, instructions);
                totalInstructions += instructions.size();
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
            FindShortestInstructions(largeBarcode, instructions);

            outAnswer << instructions.size();
        }

    private:
        static void FindShortestInstructions(const std::string& barcode, std::vector<char>& outInstructions)
        {
            outInstructions.clear();

            std::vector<char> requiredTokens;
            requiredTokens.reserve(6);
            for (const char token : barcode)
            {
                if (token == '?')
                {
                    // This wildcard token could be mean anything
                    continue;
                }

                const auto it = std::find(std::cbegin(requiredTokens), std::cend(requiredTokens), token);
                if (it != std::cend(requiredTokens))
                {
                    // Token already in the list
                    continue;
                }

                requiredTokens.push_back(token);
            }

            if (requiredTokens.empty())
            {
                // Litterally any token instruction will work as the entire pattern is made of wildcards
                // Returning a wildcard token just to account for the single instruction
                outInstructions.push_back('?');
                return;
            }

            std::vector<char> currentInstructions;
            currentInstructions.reserve(barcode.size());

            FindShortestInstructionsRecursive(barcode, requiredTokens, currentInstructions, outInstructions);
        }

        static void FindShortestInstructionsRecursive(const std::string& barcode, const std::vector<char>& requiredTokens, std::vector<char>& currentInstructions, std::vector<char>& bestInstructions)
        {
            if (!bestInstructions.empty() && currentInstructions.size() + 1 >= bestInstructions.size())
            {
                // No need to process if the next step can't make the instruction list shorter
                return;
            }

            if (currentInstructions.size() + 1 > barcode.size())
            {
                // No need to process if the next step is going to make the instructions longer than the barcode
                return;
            }

            currentInstructions.push_back('?');

            for (const char token : requiredTokens)
            {
                currentInstructions.back() = token;

                if (Matches(barcode, currentInstructions))
                {
                    bestInstructions = currentInstructions;
                    break;
                }

                FindShortestInstructionsRecursive(barcode, requiredTokens, currentInstructions, bestInstructions);
            }

            currentInstructions.pop_back();
        }

        static bool Matches(const std::string& barcode, const std::vector<char>& instructions)
        {
            if (instructions.empty())
            {
                return true;
            }

            for (size_t i = 0; i < barcode.size(); ++i)
            {
                const char token = barcode[i];
                if (token == '?')
                {
                    // Wildcard tokens are always valid as they could mean anything
                    continue;
                }

                if (token == instructions[i % instructions.size()])
                {
                    // This token matches the instruction pattern
                    continue;
                }

                return false;
            }

            return true;
        }
    };
}



// #pragma once

// #include "challenges/Challenge.hpp"

// #include <optional>
// #include <vector>

// namespace aoc::challenges
// {
//     class Challenge_2026_4 final : public Challenge<2026, 4>
//     {
//         using Super = Challenge<2026, 4>;

//     public:
//         Challenge_2026_4(std::vector<std::string>&& inputLines)
//             : Super(std::move(inputLines))
//         {}

//         void RunPartOne(std::ostream& outAnswer) override
//         {
//             std::vector<char> instructions;
//             size_t totalInstructions = 0;

//             for (const std::string& barcode : GetInputLines())
//             {
//                 FindInstructions(barcode, instructions);
//                 totalInstructions += instructions.size();
//             }

//             outAnswer << totalInstructions;
//         }

//         void RunPartTwo(std::ostream& outAnswer) override
//         {
//             outAnswer << 0;
//         }

//     private:
//         static void FindInstructions(const std::string& barcode, std::vector<char>& instructions)
//         {
//             static constexpr std::array<char, 7> tokens = { '?', 'r', 'o', 'y', 'g', 'b', 'v' };

//             instructions.clear();
//             instructions.reserve(barcode.size());
//             instructions.push_back('?');

//             size_t startIndex = 0;
//             for (; startIndex < barcode.size(); ++startIndex)
//             {
//                 if (barcode[startIndex] != '?')
//                 {
//                     break;
//                 }
//             }

//             if (startIndex >= barcode.size())
//             {
//                 // Barcode is only composed of wildcards
//                 return;
//             }

//             instructions[0] = barcode[startIndex];

//             for (size_t currentIndex = startIndex + 1; currentIndex < barcode.size(); ++currentIndex)
//             {
//                 if (barcode[currentIndex] == '?')
//                 {
//                     continue;
//                 }

//                 while (!TryFill(barcode, instructions, startIndex, currentIndex))
//                 {
//                     instructions.push_back('?');
//                 }
//             }
//         }

//         static bool Matches(const std::string& barcode, const std::vector<char>& instructions, const size_t startIndex, const size_t endIndex)
//         {
//             size_t instructionIndex = 0;
//             for (size_t currentIndex = startIndex; currentIndex <= endIndex; ++currentIndex, ++instructionIndex)
//             {
//                 const char token = barcode[currentIndex];
//                 const char instruction = instructions[instructionIndex % instructions.size()];

//                 if (token == '?' || instruction == '?' || token == instruction)
//                 {
//                     continue;
//                 }

//                 return false;
//             }

//             return true;
//         }

//         static bool TryFill(const std::string& barcode, std::vector<char>& instructions, const size_t startIndex, const size_t endIndex)
//         {
//             if (!Matches(barcode, instructions, startIndex, endIndex))
//             {
//                 return false;
//             }

//             std::vector<char> newInstructions = instructions;
//             size_t instructionIndex = 0;
//             for (size_t currentIndex = startIndex; currentIndex <= endIndex; ++currentIndex, ++instructionIndex)
//             {
//                 const char token = barcode[currentIndex];
//                 char& instruction = instructions[instructionIndex % instructions.size()];

//                 if (instruction == token)
//                 {
//                     continue;
//                 }

//                 if (instruction == '?')
//                 {
//                     instruction = token;
//                 }
//                 else if (token != '?')
//                 {
//                     return false;
//                 }
//             }

//             return true;
//         }
//     };
// }
