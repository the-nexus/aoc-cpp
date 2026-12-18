
#pragma once

#include "challenges/Challenge.hpp"

#include <algorithm>
#include <array>
#include <deque>

#include <core/containers/Grid.hpp>
#include <core/math/Vector2.hpp>

namespace aoc::challenges
{
    class Challenge_2026_10 final : public Challenge<2026, 10>
    {
        using Super = Challenge<2026, 10>;

        struct Labyrinth
        {
            core::Grid<char> _layout;
            std::vector<core::Vector2<size_t>> _robots;
            std::vector<core::Vector2<size_t>> _shelters;
        };

    public:
        Challenge_2026_10(std::vector<std::string>&& inputLines)
            : Super(std::move(inputLines))
        {}

        void RunPartOne(std::ostream& outAnswer) override
        {
            std::vector<Labyrinth> labyrinths;
            ReadInput(labyrinths);

            size_t result = 1;
            for (const Labyrinth& labyrinth : labyrinths)
            {
                result *= SolveLabyrinth(labyrinth);
            }

            outAnswer << result;
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            Super::RunPartTwo(outAnswer);
        }

    private:
        void ReadInput(std::vector<Labyrinth>& outLabyrinths)
        {
            const std::vector<std::string>& inputLines = GetInputLines();
            outLabyrinths.reserve(10);

            size_t inputLineIndex = 0;
            while (inputLineIndex < inputLines.size())
            {
                const size_t firstLineIndex = inputLineIndex;
                while (++inputLineIndex < inputLines.size())
                {
                    if (inputLines[inputLineIndex].empty())
                    {
                        break;
                    }
                }

                const size_t lineCount = inputLineIndex - firstLineIndex;
                const size_t columnCount = inputLines[firstLineIndex].size();
                const size_t robotCount = static_cast<size_t>(std::count(std::cbegin(inputLines[firstLineIndex + 1]), std::cend(inputLines[firstLineIndex + 1]), '@'));

                Labyrinth& labyrinth = outLabyrinths.emplace_back();
                labyrinth._robots.reserve(robotCount);
                labyrinth._shelters.reserve(robotCount);
                labyrinth._layout.Resize(lineCount, columnCount);

                core::Vector2<size_t> position;
                for (position[0] = 0; position[0] < lineCount; ++position[0])
                {
                    for (position[1] = 0; position[1] < columnCount; ++position[1])
                    {
                        const char token = inputLines[position[0] + firstLineIndex][position[1]];
                        labyrinth._layout.WriteAt(position) = token;

                        if (token == '@')
                        {
                            labyrinth._robots.push_back(position);
                        }
                        else if (token == 'S')
                        {
                            labyrinth._shelters.push_back(position);
                        }
                    }
                }

                ++inputLineIndex; // Make sure to skip the empty line for the next iteration
            }
        }

        static size_t SolveLabyrinth(const Labyrinth& labyrinth)
        {
            size_t totalPathLength = 0;
            for (size_t robotIndex = 0; robotIndex < labyrinth._robots.size(); ++robotIndex)
            {
                totalPathLength += SolveRobot(labyrinth, robotIndex);
            }
            return totalPathLength;
        }

        static size_t SolveRobot(const Labyrinth& labyrinth, const size_t robotIndex)
        {
            const core::Vector2<size_t>& source = labyrinth._robots[robotIndex];
            const core::Vector2<size_t>& destination = labyrinth._shelters[robotIndex];

            std::vector<core::Vector2<size_t>> explored;
            explored.reserve(labyrinth._layout.GetLineCount() * labyrinth._layout.GetColumnCount());

            std::deque<std::pair<core::Vector2<size_t>, size_t>> toExplore;
            toExplore.push_back({ source, 0 });

            while (!toExplore.empty())
            {
                const core::Vector2<size_t> current = toExplore.front().first;
                const size_t pathLength = toExplore.front().second;
                toExplore.pop_front();

                if (current == destination)
                {
                    return pathLength;
                }

                if (std::find(std::cbegin(explored), std::cend(explored), current) != std::cend(explored))
                {
                    continue;
                }

                explored.push_back(current);

                const core::Vector2<size_t> up = { current[0] - 1, current[1] };
                if (labyrinth._layout.ReadAt(up) != '#')
                {
                    toExplore.emplace_back(up, pathLength + 1);
                }

                const core::Vector2<size_t> down = { current[0] + 1, current[1] };
                if (labyrinth._layout.ReadAt(down) != '#')
                {
                    toExplore.emplace_back(down, pathLength + 1);
                }

                const core::Vector2<size_t> left = { current[0], current[1] - 1 };
                if (labyrinth._layout.ReadAt(left) != '#')
                {
                    toExplore.emplace_back(left, pathLength + 1);
                }

                const core::Vector2<size_t> right = { current[0], current[1] + 1 };
                if (labyrinth._layout.ReadAt(right) != '#')
                {
                    toExplore.emplace_back(right, pathLength + 1);
                }

                std::sort(std::begin(toExplore), std::end(toExplore), [&destination] (const std::pair<core::Vector2<size_t>, int>& lhs, const std::pair<core::Vector2<size_t>, int>& rhs)
                {
                    const int lhsCost = lhs.second + GetManhattanDistance(lhs.first, destination);
                    const int rhsCost = rhs.second + GetManhattanDistance(rhs.first, destination);
                    return lhsCost < rhsCost;
                });
            }

            return 0;
        }

        static size_t GetManhattanDistance(const core::Vector2<size_t>& source, const core::Vector2<size_t>& destination)
        {
            const size_t dy = destination[0] > source[0] ? destination[0] - source[0] : source[0] - destination[0];
            const size_t dx = destination[1] > source[1] ? destination[1] - source[1] : source[1] - destination[1];
            return dy + dx;
        }
    };
}
