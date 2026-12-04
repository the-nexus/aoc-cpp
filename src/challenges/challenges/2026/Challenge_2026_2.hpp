
#pragma once

#include "challenges/Challenge.hpp"

#include <unordered_map>

namespace aoc::challenges
{
    class Challenge_2026_2 final : public Challenge<2026, 2>
    {
        using Super = Challenge<2026, 2>;

        static constexpr std::string _waypointString = "roygbv";
        static constexpr size_t _waypointCount = _waypointString.size();

    public:
        Challenge_2026_2(std::vector<std::string>&& inputLines)
            : Super(std::move(inputLines))
        {}

        void RunPartOne(std::ostream& outAnswer) override
        {
            std::unordered_map<char, size_t> waypointIndices;
            InitWaypointIndices(waypointIndices);

            size_t totalDistance = 0;
            size_t currentIndex = 0;
            for (const char targetWaypoint : GetInputLine(0))
            {
                const size_t targetIndex = waypointIndices[targetWaypoint];
                totalDistance += WaypointDistance(currentIndex, targetIndex);
                currentIndex = targetIndex;
            }

            outAnswer << totalDistance;
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            std::unordered_map<char, size_t> waypointIndices;
            InitWaypointIndices(waypointIndices);

            std::vector<size_t> tokenCount(_waypointCount, 0);
            for (const char waypoint : GetInputLine(0))
            {
                const size_t tokenIndex = waypointIndices[waypoint];
                ++tokenCount[tokenIndex];
            }

            size_t currentIndex = 0;
            size_t distance = 0;
            while (currentIndex < _waypointCount)
            {
                if (tokenCount[currentIndex] > 0)
                {
                    distance += _waypointCount * tokenCount[currentIndex];
                    tokenCount[currentIndex] = 0;
                }

                size_t furthestIndex = _waypointCount;
                for (size_t offset = 1; offset < _waypointCount; ++offset)
                {
                    const size_t targetIndex = (currentIndex + offset) % _waypointCount;
                    if (tokenCount[targetIndex] > 0)
                    {
                        furthestIndex = targetIndex;
                    }
                }

                if (furthestIndex < _waypointCount)
                {
                    distance += WaypointDistance(currentIndex, furthestIndex);
                    --tokenCount[furthestIndex];
                }

                currentIndex = furthestIndex;
            }

            outAnswer << distance;
        }
    private:
        static void InitWaypointIndices(std::unordered_map<char, size_t>& outWaypointIndices)
        {
            outWaypointIndices.reserve(_waypointCount);

            for (size_t waypointIndex = 0; waypointIndex < _waypointCount; ++waypointIndex)
            {
                const char waypoint = _waypointString[waypointIndex];
                outWaypointIndices[waypoint] = waypointIndex;
            }
        }

        static size_t WaypointDistance(const size_t sourceIndex, const size_t targetIndex)
        {
            if (targetIndex > sourceIndex)
            {
                return targetIndex - sourceIndex;
            }
            else
            {
                return targetIndex + (_waypointCount - sourceIndex);
            }
        }
    };
}
