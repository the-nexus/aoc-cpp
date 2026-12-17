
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

        enum class LocationRuleType
        {
            Relative,
            Between
        };

        struct LocationRule
        {
            std::pair<size_t, size_t> _relativeIds = { 0, 0 };
            core::Vector2<int> _offset = { 0, 0 };
            LocationRuleType _type = LocationRuleType::Relative;
        };

        struct Location
        {
            std::string _label = "";
            std::vector<LocationRule> _rules;
            std::optional<core::Vector2<int>> _position;
            size_t _id = 0;
        };

    public:
        Challenge_2026_7(std::vector<std::string>&& inputLines)
            : Super(std::move(inputLines))
        {}

        void RunPartOne(std::ostream& outAnswer) override
        {
            static constexpr std::string label = "SHOVEL";
            const std::optional<core::Vector2<int>> position = FindLocationPosition(label);
            if (!position.has_value())
            {
                outAnswer << "Could not find location \"" << label << "\"";
                return;
            }

            outAnswer << position.value()[0] << "," << position.value()[1];
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            static constexpr std::string label = "X";
            const std::optional<core::Vector2<int>> position = FindLocationPosition(label);
            if (!position.has_value())
            {
                outAnswer << "Could not find location \"" << label << "\"";
                return;
            }

            outAnswer << position.value()[0] << "," << position.value()[1];
        }

    private:
        std::optional<core::Vector2<int>> FindLocationPosition(const std::string& label) const
        {
            std::unordered_map<size_t, Location> locations;
            ReadInput(locations);

            Location& location = GetOrCreateLocation(locations, label);

            std::unordered_set<size_t> implicatedIds;
            if (!ResolveLocation(locations, location, implicatedIds))
            {
                return std::nullopt;
            }

            return location._position;
        }

        void ReadInput(std::unordered_map<size_t, Location>& outLocations) const
        {
            const std::vector<std::string>& inputLines = GetInputLines();
            outLocations.reserve(inputLines.size());

            std::vector<std::string> inputArgs;
            inputArgs.reserve(6);

            for (const std::string& inputLine : inputLines)
            {
                core::StringSplitter::SplitString(inputLine, ' ', inputArgs);

                Location& location = GetOrCreateLocation(outLocations, inputArgs[0]);

                if (inputArgs[2][0] == 'a')
                {
                    // No need to create any rule, just set the position directly since it is known
                    const size_t splitterIndex = inputArgs[3].find_first_of(',');
                    location._position = std::make_optional<core::Vector2<int>>
                    (
                        std::stoi(inputArgs[3].substr(0, splitterIndex)),
                        std::stoi(inputArgs[3].substr(splitterIndex + 1))
                    );
                }
                else if (inputArgs[2][0] == 'b')
                {
                    LocationRule& rule = location._rules.emplace_back();
                    rule._type = LocationRuleType::Between;

                    rule._relativeIds.first = GetOrCreateLocation(outLocations, inputArgs[3])._id;
                    rule._relativeIds.second = GetOrCreateLocation(outLocations, inputArgs[5])._id;
                }
                else
                {
                    LocationRule& rule = location._rules.emplace_back();
                    rule._type = LocationRuleType::Relative;

                    rule._relativeIds.first = GetOrCreateLocation(outLocations, inputArgs[4])._id;

                    const size_t splitterIndex = inputArgs[2].find_first_of(',');
                    rule._offset[0] = std::stoi(inputArgs[2].substr(0, splitterIndex));
                    rule._offset[1] = std::stoi(inputArgs[2].substr(splitterIndex + 1));
                }

                inputArgs.clear();
            }
        }

        static Location& GetOrCreateLocation(std::unordered_map<size_t, Location>& locations, const std::string& label)
        {
            const std::hash<std::string> stringHasher;
            const size_t id = stringHasher(label);

            auto [it, hasEmplaced] = locations.try_emplace(id);
            if (hasEmplaced)
            {
                Location& location = it->second;
                location._id = id;
                location._label = label;
            }

            return it->second;
        }

        static bool ResolveLocation(std::unordered_map<size_t, Location>& locations, Location& locationToResolve, std::unordered_set<size_t>& implicatedIds)
        {
            if (locationToResolve._position.has_value())
            {
                return true;
            }

            if (implicatedIds.find(locationToResolve._id) != std::cend(implicatedIds))
            {
                return false;
            }

            implicatedIds.emplace(locationToResolve._id);
            bool result = false;

            for (const LocationRule& rule : locationToResolve._rules)
            {
                if (rule._type == LocationRuleType::Relative)
                {
                    Location& relativeLocation = locations[rule._relativeIds.first];
                    if (!ResolveLocation(locations, relativeLocation, implicatedIds))
                    {
                        continue;
                    }

                    const core::Vector2<int> relativePosition = relativeLocation._position.value() + rule._offset;
                    locationToResolve._position = std::make_optional<core::Vector2<int>>(relativePosition);

                    result = true;
                    break;
                }
                else if (rule._type == LocationRuleType::Between)
                {
                    Location& relativeLocationA = locations[rule._relativeIds.first];
                    if (!ResolveLocation(locations, relativeLocationA, implicatedIds))
                    {
                        continue;
                    }

                    Location& relativeLocationB = locations[rule._relativeIds.second];
                    if (!ResolveLocation(locations, relativeLocationB, implicatedIds))
                    {
                        continue;
                    }

                    const core::Vector2<int> middlePosition = (relativeLocationA._position.value() + relativeLocationB._position.value()) / 2;
                    locationToResolve._position = std::make_optional<core::Vector2<int>>(middlePosition);

                    result = true;
                    break;
                }
            }

            if (!result)
            {
                // Last ditch effort, try to resolve from other rules referencing this location
                result = InverseResolveLocation(locations, locationToResolve, implicatedIds);
            }

            implicatedIds.erase(locationToResolve._id);
            return result;
        }

        static bool InverseResolveLocation(std::unordered_map<size_t, Location>& locations, Location& locationToResolve, std::unordered_set<size_t>& implicatedIds)
        {
            for (auto it = std::begin(locations); it != std::end(locations); ++it)
            {
                Location& location = it->second;
                for (const LocationRule& rule : location._rules)
                {
                    if (rule._type == LocationRuleType::Relative)
                    {
                        if (rule._relativeIds.first != locationToResolve._id)
                        {
                            continue;
                        }

                        if (!ResolveLocation(locations, location, implicatedIds))
                        {
                            continue;
                        }

                        const core::Vector2<int> relativePosition = location._position.value() - rule._offset;
                        locationToResolve._position = std::make_optional<core::Vector2<int>>(relativePosition);
                        return true;
                    }
                    else if (rule._type == LocationRuleType::Between)
                    {
                        if (rule._relativeIds.first != locationToResolve._id &&
                            rule._relativeIds.second != locationToResolve._id)
                        {
                            continue;
                        }

                        if (!ResolveLocation(locations, location, implicatedIds))
                        {
                            continue;
                        }

                        const size_t otherLocationId = rule._relativeIds.first != locationToResolve._id ? rule._relativeIds.first : rule._relativeIds.second;
                        Location& otherLocation = locations[rule._relativeIds.second];
                        if (!ResolveLocation(locations, otherLocation, implicatedIds))
                        {
                            continue;
                        }

                        const core::Vector2<int> offsetFromMiddle = (location._position.value() - otherLocation._position.value());
                        const core::Vector2<int> relativePosition = location._position.value() + offsetFromMiddle;
                        locationToResolve._position = std::make_optional<core::Vector2<int>>(relativePosition);
                        return true;
                    }
                }
            }
            return false;
        }
    };
}
