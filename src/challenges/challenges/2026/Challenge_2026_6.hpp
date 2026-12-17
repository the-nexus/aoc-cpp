
#pragma once

#include "challenges/Challenge.hpp"

#include <optional>
#include <unordered_map>

#include <core/containers/Grid.hpp>
#include <core/manip/StringSplitter.hpp>
#include <core/math/Vector2.hpp>

namespace aoc::challenges
{
    class Challenge_2026_6 final : public Challenge<2026, 6>
    {
        using Super = Challenge<2026, 6>;

    public:
        Challenge_2026_6(std::vector<std::string>&& inputLines)
            : Super(std::move(inputLines))
        {}

        void RunPartOne(std::ostream& outAnswer) override
        {
            core::Grid<int> lightGrid;
            ReadInput(lightGrid);

            const core::Vector2<size_t> dimensions = lightGrid.GetDimensions();
            if (dimensions[0] == 0 || dimensions[1] == 0)
            {
                outAnswer << "Invalid light grid dimensions";
                return;
            }

            const core::Vector2<size_t> middlePosition = dimensions / 2;
            outAnswer << lightGrid.ReadAt(middlePosition);
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            core::Grid<int> lightGrid;
            ReadInput(lightGrid);

            const core::Vector2<size_t> dimensions = lightGrid.GetDimensions();
            if (dimensions[0] == 0 || dimensions[1] == 0)
            {
                outAnswer << "Invalid light grid dimensions";
                return;
            }

            static const std::vector<std::pair<core::Vector2<size_t>, int>> referenceLights =
            {
                {{47, 30}, 1},
                {{29, 59}, 2},
                {{56, 35}, 3}
            };

            if (!FixPerspective(lightGrid, referenceLights))
            {
                outAnswer << "Could not find correct perspective";
                return;
            }

            const std::optional<core::Vector2<size_t>> localCoordinates = FindCoordinates(lightGrid, 2026);
            const std::optional<core::Vector2<size_t>> rootCoordinates = FindCoordinates(lightGrid, referenceLights[0].second);
            if (!localCoordinates.has_value() || !rootCoordinates.has_value())
            {
                outAnswer << "Could not find light coordinates";
            }

            const core::Vector2<size_t> gridOrigin = referenceLights[0].first - rootCoordinates.value();
            const core::Vector2<size_t> globalCoordinates = gridOrigin + localCoordinates.value();
            outAnswer << globalCoordinates[0] << "," << globalCoordinates[1];
        }

    private:
        void ReadInput(core::Grid<int>& outLightGrid) const
        {
            const std::vector<std::string>& inputLines = GetInputLines();
            std::unordered_map<int, std::vector<int>> lights;
            lights.reserve(inputLines.size() * 5); // Up to 1 light + 4 connections

            std::vector<std::string> inputArgs;
            inputArgs.reserve(4); // Up to 4 connections

            for (const std::string& inputLine : inputLines)
            {
                const size_t separatorIndex = inputLine.find_first_of('-');
                const int lightId = std::stoi(inputLine.substr(0, separatorIndex));
                std::vector<int>& lightConnections = CreateOrGetConnections(lights, lightId);

                core::StringSplitter::SplitString(inputLine.substr(separatorIndex + 1), ',', inputArgs);
                for (const std::string& inputArg : inputArgs)
                {
                    const int otherLightId = std::stoi(inputArg);
                    std::vector<int>& otherLightConnections = CreateOrGetConnections(lights, otherLightId);

                    otherLightConnections.push_back(lightId);
                    lightConnections.push_back(otherLightId);
                }

                inputArgs.clear();
            }

            const size_t gridLength = static_cast<size_t>(std::sqrt(lights.size()));
            outLightGrid.Resize(gridLength, gridLength);
            outLightGrid.SetAll(-1);

            // Fill the top-left corner
            for (const std::pair<int, std::vector<int>>& light : lights)
            {
                if (light.second.size() == 2)
                {
                    outLightGrid.WriteAt(0, 0) = light.first;
                    outLightGrid.WriteAt(0, 1) = light.second[0];
                    outLightGrid.WriteAt(1, 0) = light.second[1];
                    break;
                }
            }

            // Fill top row
            for (size_t x = 1; x < gridLength - 1; ++x)
            {
                const int previousLightId = outLightGrid.ReadAt(0, x - 1);
                const int lightId = outLightGrid.ReadAt(0, x);
                outLightGrid.WriteAt(0, x + 1) = FindNextEdgeLightId(lights, previousLightId, lightId);
            }

            // Fill left column
            for (size_t y = 1; y < gridLength - 1; ++y)
            {
                const int previousLightId = outLightGrid.ReadAt(y - 1, 0);
                const int lightId = outLightGrid.ReadAt(y, 0);
                outLightGrid.WriteAt(y + 1, 0) = FindNextEdgeLightId(lights, previousLightId, lightId);
            }

            for (size_t y = 1; y < gridLength; ++y)
            {
                for (size_t x = 1; x < gridLength; ++x)
                {
                    const int upLightId = outLightGrid.ReadAt(y - 1, x);
                    const int leftLightId = outLightGrid.ReadAt(y, x - 1);
                    const int diagonalLightId = outLightGrid.ReadAt(y - 1, x - 1);
                    outLightGrid.WriteAt(y, x) = FindCommonLightId(lights, upLightId, leftLightId, diagonalLightId);
                }
            }
        }

        static std::vector<int>& CreateOrGetConnections(std::unordered_map<int, std::vector<int>>& lights, const int lightId)
        {
            auto [it, hasEmplaced] = lights.try_emplace(lightId);
            if (hasEmplaced)
            {
                it->second.reserve(4); // Up to 4 connections
            }
            return it->second;
        }

        static int FindNextEdgeLightId(const std::unordered_map<int, std::vector<int>>& lights, const int previousLightId, const int lightId)
        {
            const std::vector<int>& connections = lights.at(lightId);
            for (const int nextLightId : connections)
            {
                if (nextLightId == previousLightId)
                {
                    // Same as previous light, its already in the grid
                    continue;
                }

                const std::vector<int>& nextConnections = lights.at(nextLightId);
                if (nextConnections.size() == 4)
                {
                    // Not an edge or a corner
                    continue;
                }

                return nextLightId;
            }

            return -1;
        }

        static int FindCommonLightId(const std::unordered_map<int, std::vector<int>>& lights, const int firstLightId, const int secondLightId, const int ignoredLightId)
        {
            const std::vector<int>& firstConnections = lights.at(firstLightId);
            const std::vector<int>& secondConnections = lights.at(secondLightId);

            for (const int firstConnectedLightId : firstConnections)
            {
                if (firstConnectedLightId == ignoredLightId)
                {
                    continue;
                }

                for (const int secondConnectedLightId : secondConnections)
                {
                    if (secondConnectedLightId == ignoredLightId)
                    {
                        continue;
                    }

                    if (firstConnectedLightId != secondConnectedLightId)
                    {
                        continue;
                    }

                    return firstConnectedLightId;
                }
            }

            return -1;
        }

        static bool FixPerspective(core::Grid<int>& lightGrid, const std::vector<std::pair<core::Vector2<size_t>, int>>& referenceLights)
        {
            for (int i = 0; i < 4; ++i)
            {
                if (HasValidPerspective(lightGrid, referenceLights))
                {
                    return true;
                }

                ClockwiseRotate(lightGrid);
            }

            VerticalFlip(lightGrid);

            for (int i = 0; i < 4; ++i)
            {
                if (HasValidPerspective(lightGrid, referenceLights))
                {
                    return true;
                }

                ClockwiseRotate(lightGrid);
            }

            return false;
        }

        static bool HasValidPerspective(const core::Grid<int>& lightGrid, const std::vector<std::pair<core::Vector2<size_t>, int>>& referenceLights)
        {
            if (referenceLights.empty())
            {
                return true;
            }

            const std::optional<core::Vector2<size_t>> rootCoordinates = FindCoordinates(lightGrid, referenceLights[0].second);
            if (!rootCoordinates.has_value())
            {
                return false;
            }

            const core::Vector2<size_t> gridOrigin = referenceLights[0].first - rootCoordinates.value();

            for (size_t i = 1; i < referenceLights.size(); ++i)
            {
                const core::Vector2<size_t> relativeCoordinates = referenceLights[i].first - gridOrigin;
                if (relativeCoordinates[0] >= lightGrid.GetColumnCount() || relativeCoordinates[1] >= lightGrid.GetLineCount())
                {
                    return false;
                }

                const int lightId = lightGrid.ReadAt(relativeCoordinates[1], relativeCoordinates[0]);
                if (lightId != referenceLights[i].second)
                {
                    return false;
                }
            }

            return true;
        }

        static std::optional<core::Vector2<size_t>> FindCoordinates(const core::Grid<int>& lightGrid, const int lightId)
        {
            for (size_t y = 0; y < lightGrid.GetLineCount(); ++y)
            {
                for (size_t x = 0; x < lightGrid.GetLineCount(); ++x)
                {
                    if (lightGrid.ReadAt(y, x) == lightId)
                    {
                        return std::make_optional<core::Vector2<size_t>>(x, y);
                    }
                }
            }

            return std::nullopt;
        }

        static void ClockwiseRotate(core::Grid<int>& lightGrid)
        {
            const core::Grid<int> initialLightGrid = lightGrid;
            lightGrid.ForEach([&initialLightGrid](int& lightId, size_t y, size_t x)
            {
                lightId = initialLightGrid.ReadAt(initialLightGrid.GetLineCount() - x - 1, y);
            });
        }

        static void VerticalFlip(core::Grid<int>& lightGrid)
        {
            const core::Grid<int> initialLightGrid = lightGrid;
            lightGrid.ForEach([&initialLightGrid](int& lightId, size_t y, size_t x)
            {
                lightId = initialLightGrid.ReadAt(initialLightGrid.GetLineCount() - y - 1, x);
            });
        }
    };
}
