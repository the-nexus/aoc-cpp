
#pragma once

#include "challenges/Challenge.hpp"

#include <unordered_map>

#include "core/manip/StringSplitter.hpp"
#include "core/math/Vector2.hpp"

namespace aoc::challenges
{
    class Challenge_2026_7 final : public Challenge<2026, 7>
    {
        using Super = Challenge<2026, 7>;

        enum class LocationType
        {
            Fixed,
            Relative,
            Between
        };

        struct Location
        {
            std::string _label = "";
            std::pair<size_t, size_t> _relativeIds = { 0, 0 };
            size_t _id = 0;
            core::Vector2<int> _position = { 0, 0 };
            LocationType _type = LocationType::Fixed;
        };

    public:
        Challenge_2026_7(std::vector<std::string>&& inputLines)
            : Super(std::move(inputLines))
        {}

        void RunPartOne(std::ostream& outAnswer) override
        {
            std::unordered_map<size_t, Location> locations;
            ReadInput(locations);

            const size_t shovelId = std::hash<std::string>()("SHOVEL");
            auto it = locations.find(shovelId);
            if (it == std::end(locations))
            {
                outAnswer << "Could not find 'SHOVEL' location";
                return;
            }

            Location& shovelLocation = it->second;
            ResolveLocation(locations, shovelLocation);

            outAnswer << shovelLocation._position[0] << "," << shovelLocation._position[1];
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            std::unordered_map<size_t, Location> locations;
            ReadInput(locations);

            const size_t targetId = std::hash<std::string>()("X");
            auto it = locations.find(targetId);
            if (it == std::end(locations))
            {
                outAnswer << "Could not find 'X' location";
                return;
            }

            Location& targetLocation = it->second;
            ResolveLocation(locations, targetLocation);

            outAnswer << targetLocation._position[0] << "," << targetLocation._position[1];
        }

    private:
        void ReadInput(std::unordered_map<size_t, Location>& outLocations)
        {
            const std::vector<std::string>& inputLines = GetInputLines();
            outLocations.reserve(inputLines.size());

            std::hash<std::string> stringHasher;
            std::vector<std::string> inputArgs;
            inputArgs.reserve(6);

            for (const std::string& inputLine : inputLines)
            {
                core::StringSplitter::SplitString(inputLine, ' ', inputArgs);
                const size_t id = stringHasher(inputArgs[0]);

                auto [it, hasEmplaced] = outLocations.emplace(id, Location {});
                Location& newLocation = it->second;
                newLocation._id = id;
                newLocation._label = inputArgs[0];

                if (inputArgs[2][0] == 'a')
                {
                    newLocation._type = LocationType::Fixed;

                    const size_t splitterIndex = inputArgs[3].find_first_of(',');
                    newLocation._position[0] = std::stoi(inputArgs[3].substr(0, splitterIndex));
                    newLocation._position[1] = std::stoi(inputArgs[3].substr(splitterIndex + 1));
                }
                else if (inputArgs[2][0] == 'b')
                {
                    newLocation._type = LocationType::Between;

                    newLocation._relativeIds.first = stringHasher(inputArgs[3]);
                    newLocation._relativeIds.second = stringHasher(inputArgs[5]);
                }
                else
                {
                    newLocation._type = LocationType::Relative;

                    const size_t splitterIndex = inputArgs[2].find_first_of(',');
                    newLocation._position[0] = std::stoi(inputArgs[2].substr(0, splitterIndex));
                    newLocation._position[1] = std::stoi(inputArgs[2].substr(splitterIndex + 1));

                    newLocation._relativeIds.first = stringHasher(inputArgs[4]);
                }

                inputArgs.clear();
            }
        }

        static void ResolveLocation(std::unordered_map<size_t, Location>& locations, Location& locationToResolve)
        {
            if (locationToResolve._type == LocationType::Relative)
            {
                Location& relativeLocation = locations[locationToResolve._relativeIds.first];
                ResolveLocation(locations, relativeLocation);

                locationToResolve._position += relativeLocation._position;
                locationToResolve._type = LocationType::Fixed;
            }
            else if (locationToResolve._type == LocationType::Between)
            {

                Location& relativeLocationA = locations[locationToResolve._relativeIds.first];
                ResolveLocation(locations, relativeLocationA);

                Location& relativeLocationB = locations[locationToResolve._relativeIds.second];
                ResolveLocation(locations, relativeLocationB);

                locationToResolve._position = (relativeLocationA._position + relativeLocationB._position) / 2;
                locationToResolve._type = LocationType::Fixed;
            }
        }
    };
}
