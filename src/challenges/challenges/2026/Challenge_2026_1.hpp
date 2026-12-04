
#pragma once

#include "challenges/Challenge.hpp"

#include <algorithm>
#include <functional>
#include <unordered_map>
#include <vector>

namespace aoc::challenges
{
    class Challenge_2026_1 final : public Challenge<2026, 1>
    {
        using Super = Challenge<2026, 1>;

    public:
        Challenge_2026_1(std::vector<std::string>&& inputLines)
            : Super(std::move(inputLines))
        {}

        void RunPartOne(std::ostream& outAnswer) override
        {
            std::vector<std::pair<int, int>> idList;
            CountIds(idList);

            std::sort(std::begin(idList), std::end(idList), [](const std::pair<int, int>& lhs, const std::pair<int, int>& rhs)
            {
                return rhs.second < lhs.second;
            });

            const int result = idList[0].first * idList[1].first * idList[2].first;
            outAnswer << result;
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            std::vector<std::pair<int, int>> idList;
            CountIds(idList);

            std::sort(std::begin(idList), std::end(idList), [](const std::pair<int, int>& lhs, const std::pair<int, int>& rhs)
            {
                return lhs.second < rhs.second;
            });

            const int result = idList[0].first * idList[1].first * idList[2].first;
            outAnswer << result;
        }

        void CountIds(std::vector<std::pair<int, int>>& outIdList)
        {
            std::vector<std::string> const& lines = GetInputLines();
            std::unordered_map<int, int> idMap;
            idMap.reserve(lines.size());

            for (const std::string& line : lines)
            {
                const int id = std::stoi(line);
                const auto [pairIt, hasEmplaced] = idMap.try_emplace(id, 1);
                if (!hasEmplaced)
                {
                    ++pairIt->second;
                }
            }

            outIdList = { std::begin(idMap), std::end(idMap) };
        }
    };
}
