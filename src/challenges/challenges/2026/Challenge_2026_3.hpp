
#pragma once

#include "challenges/Challenge.hpp"

#include <algorithm>

namespace aoc::challenges
{
    class Challenge_2026_3 final : public Challenge<2026, 3>
    {
        using Super = Challenge<2026, 3>;

    public:
        Challenge_2026_3(std::vector<std::string>&& inputLines)
            : Super(std::move(inputLines))
        {}

        void RunPartOne(std::ostream& outAnswer) override
        {
            const std::vector<std::string>& grid = GetInputLines();
            const int lineCount = static_cast<int>(grid.size());
            const int columnCount = static_cast<int>(grid[0].size());

            int squareCount = 0;
            for (int lineIndex = 0; lineIndex < lineCount - 1; ++lineIndex)
            {
                for (int columnIndex = 0; columnIndex < columnCount - 1; ++columnIndex)
                {
                    if (grid[lineIndex][columnIndex] != '#')
                    {
                        continue;
                    }

                    const int offsetCount = std::min(lineCount - lineIndex, columnCount - columnIndex);
                    for (int offset = 1; offset < offsetCount; ++offset)
                    {
                        if (grid[lineIndex][columnIndex + offset] != '#')
                        {
                            continue;
                        }

                        if (grid[lineIndex + offset][columnIndex] != '#')
                        {
                            continue;
                        }

                        if (grid[lineIndex + offset][columnIndex + offset] != '#')
                        {
                            continue;
                        }

                        ++squareCount;
                    }
                }
            }

            outAnswer << squareCount;
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            const std::vector<std::string>& grid = GetInputLines();
            const int lineCount = static_cast<int>(grid.size());
            const int columnCount = static_cast<int>(grid[0].size());

            int squareCount = 0;
            for (int lineIndex = 0; lineIndex < lineCount - 1; ++lineIndex)
            {
                for (int columnIndex = 0; columnIndex < columnCount - 1; ++columnIndex)
                {
                    if (grid[lineIndex][columnIndex] != '#')
                    {
                        continue;
                    }

                    const int lineOffsetCount = lineCount - lineIndex;
                    for (int lineOffset = 0; lineOffset < lineOffsetCount - 1; ++lineOffset)
                    {
                        const int columnOffsetCount = columnCount - columnIndex;
                        for (int columnOffset = 1; columnOffset < columnOffsetCount; ++columnOffset)
                        {
                            // top right
                            const int topRightLineIndex = lineIndex + lineOffset;
                            const int topRightColumnIndex = columnIndex + columnOffset;
                            if (grid[topRightLineIndex][topRightColumnIndex] != '#')
                            {
                                continue;
                            }

                            // bottom left
                            const int bottomLeftLineIndex = lineIndex + columnOffset;
                            const int bottomLeftColumnIndex = columnIndex - lineOffset;
                            if (bottomLeftLineIndex >= lineCount ||
                                bottomLeftColumnIndex < 0 ||
                                grid[bottomLeftLineIndex][bottomLeftColumnIndex] != '#')
                            {
                                continue;
                            }

                            // bottom right
                            const int bottomRightLineIndex = topRightLineIndex + columnOffset;
                            const int bottomRightColumnIndex = topRightColumnIndex - lineOffset;
                            if (bottomRightLineIndex >= lineCount ||
                                bottomRightColumnIndex < 0 ||
                                grid[bottomRightLineIndex][bottomRightColumnIndex] != '#')
                            {
                                continue;
                            }

                            ++squareCount;
                        }
                    }
                }
            }

            outAnswer << squareCount;
        }
    };
}
