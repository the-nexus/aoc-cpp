
#pragma once

#include "challenges/Challenge.hpp"

#include <core/containers/Grid.hpp>
#include <core/math/Vector2.hpp>

namespace aoc::challenges
{
    class Challenge_2026_9 final : public Challenge<2026, 9>
    {
        using Super = Challenge<2026, 9>;

    public:
        Challenge_2026_9(std::vector<std::string>&& inputLines)
            : Super(std::move(inputLines))
        {}

        void RunPartOne(std::ostream& outAnswer) override
        {
            core::Grid<char> grid;
            std::vector<core::Vector2<size_t>> emptyCoordinates;

            ReadInput(grid, emptyCoordinates);
            DeduceGrid(grid, emptyCoordinates);

            outAnswer << GetPrintTime(grid);
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            core::Grid<char> grid;
            std::vector<core::Vector2<size_t>> emptyCoordinates;

            ReadInput(grid, emptyCoordinates);
            DeduceGrid(grid, emptyCoordinates);

            PrintGrid(grid);

            outAnswer << GetPrintTime(grid);
        }

    private:
        void ReadInput(core::Grid<char>& outGrid, std::vector<core::Vector2<size_t>>& outEmptyCoordinates) const
        {
            const std::vector<std::string>& inputLines = GetInputLines();
            const size_t lineCount = inputLines.size();
            const size_t columnCount = inputLines[0].size();

            outEmptyCoordinates.reserve(lineCount * columnCount);
            outGrid.Resize(lineCount + 2, columnCount + 2);
            outGrid.SetAll('#');

            for (size_t lineIndex = 0; lineIndex < lineCount; ++lineIndex)
            {
                for (size_t columnIndex = 0; columnIndex < columnCount; ++columnIndex)
                {
                    const char token = inputLines[lineIndex][columnIndex];
                    outGrid.WriteAt(lineIndex + 1, columnIndex + 1) = token;

                    if (token == '.')
                    {
                        outEmptyCoordinates.emplace_back(lineIndex + 1, columnIndex + 1);
                    }
                }
            }
        }

        static void DeduceGrid(core::Grid<char>& grid, std::vector<core::Vector2<size_t>>& emptyCoordinates)
        {
            size_t previousEmptyCoordinatesCount = 0;
            do
            {
                previousEmptyCoordinatesCount = emptyCoordinates.size();

                for (size_t i = 0; i < emptyCoordinates.size(); ++i)
                {
                    const core::Vector2<size_t>& coordinates = emptyCoordinates[i];
                    const char token = DeduceToken(grid, coordinates);
                    if (token == '.')
                    {
                        continue;
                    }

                    grid.WriteAt(coordinates) = token;
                    std::swap(emptyCoordinates[i], emptyCoordinates.back());
                    emptyCoordinates.pop_back();
                }
            }
            while (emptyCoordinates.size() < previousEmptyCoordinatesCount);
        }

        static char DeduceToken(const core::Grid<char>& grid, const core::Vector2<size_t>& coordinates)
        {
            const char token = grid.ReadAt(coordinates);
            if (token != '.')
            {
                return token;
            }

            const char upToken = grid.ReadAt(coordinates[0] - 1, coordinates[1]);
            const char downToken = grid.ReadAt(coordinates[0] + 1, coordinates[1]);
            const char leftToken = grid.ReadAt(coordinates[0], coordinates[1] - 1);
            const char rightToken = grid.ReadAt(coordinates[0], coordinates[1] + 1);

            bool hasUpConnection = false;
            bool hasDownConnection = false;
            bool hasLeftConnection = false;
            size_t connectionCount = 0;

            bool isUpEmpty = false;
            bool isDownEmpty = false;
            bool isLeftEmpty = false;
            size_t emptyCount = 0;

            if (upToken == '|' || upToken == 'F' || upToken == '7')
            {
                hasUpConnection = true;
                ++connectionCount;
            }
            else if (upToken == '.' )
            {
                isUpEmpty = true;
                ++emptyCount;
            }

            if (downToken == '|' || downToken == 'L' || downToken == 'J')
            {
                hasDownConnection = true;
                ++connectionCount;
            }
            else if (downToken == '.' )
            {
                isDownEmpty = true;
                ++emptyCount;
            }

            if (leftToken == '-' ||leftToken == 'F' || leftToken == 'L')
            {
                hasLeftConnection = true;
                ++connectionCount;
            }
            else if (leftToken == '.' )
            {
                isLeftEmpty = true;
                ++emptyCount;
            }

            if (rightToken == '-' || rightToken == '7' || rightToken == 'J')
            {
                ++connectionCount;
            }
            else if (rightToken == '.' )
            {
                ++emptyCount;
            }

            if (connectionCount == 2)
            {
                return DeduceToken(
                    hasUpConnection,
                    hasDownConnection,
                    hasLeftConnection
                );
            }
            else if ((connectionCount + emptyCount) == 2)
            {
                return DeduceToken(
                    hasUpConnection || isUpEmpty,
                    hasDownConnection || isDownEmpty,
                    hasLeftConnection || isLeftEmpty
                );
            }
            else
            {
                return token;
            }
        }

        static char DeduceToken(const bool connectUp, const bool connectDown, const bool connectLeft)
        {
            if (connectUp)
            {
                if (connectDown)
                {
                    return '|';
                }
                else if (connectLeft)
                {
                    return 'J';
                }
                else // right
                {
                    return 'L';
                }
            }
            else if (connectDown)
            {
                if (connectLeft)
                {
                    return '7';
                }
                else // right
                {
                    return 'F';
                }
            }
            else // left / right
            {
                return '-';
            }
        }

        static size_t GetPrintTime(const core::Grid<char>& grid)
        {
            size_t printTime = 0;
            for (size_t lineIndex = 1; lineIndex < grid.GetLineCount() - 1; ++lineIndex)
            {
                for (size_t columnIndex = 1; columnIndex < grid.GetLineCount() - 1; ++columnIndex)
                {
                    const size_t base = GetPrintTime(grid.ReadAt(lineIndex, columnIndex));
                    const size_t factor = lineIndex + (columnIndex - 1) * 1000;
                    printTime += base * factor;
                }
            }

            return printTime;
        }

        static size_t GetPrintTime(const char token)
        {
            switch (token)
            {
            case '|': return 2;
            case '-': return 3;
            case 'F': return 5;
            case '7': return 7;
            case 'L': return 11;
            case 'J': return 13;

            default:  return 0;
            }
        }

        static void PrintGrid(const core::Grid<char>& grid)
        {
            for (size_t lineIndex = 1; lineIndex < grid.GetLineCount() - 1; ++lineIndex)
            {
                for (size_t columnIndex = 1; columnIndex < grid.GetLineCount() - 1; ++columnIndex)
                {
                    std::cout << grid.ReadAt(lineIndex, columnIndex);
                }
                std::cout << std::endl;
            }
            std::cout << std::endl;
        }
    };
}
