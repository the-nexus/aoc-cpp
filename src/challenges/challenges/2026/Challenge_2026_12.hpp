
#pragma once

#include "challenges/Challenge.hpp"

#include <deque>
#include <unordered_map>

#include "core/containers/Grid.hpp"

namespace aoc::challenges
{
    class Challenge_2026_12 final : public Challenge<2026, 12>
    {
        using Super = Challenge<2026, 12>;

        enum class DirectionType
        {
            Up = 0,
            Down = 1,
            Left = 2,
            Right = 3
        };

        struct Room
        {
            explicit Room(const char id) : _id(id) {}

            core::Grid<char> _recursiveRoom;
            core::Grid<char> _mundaneRoom;
            core::Grid<std::optional<size_t>> _mundaneRoomPathCosts;
            size_t _averageMundaneRoomPathCost = 0;
            char _id = '?';
        };

    public:
        Challenge_2026_12(std::vector<std::string>&& inputLines)
            : Super(std::move(inputLines))
        {}

        void RunPartOne(std::ostream& outAnswer) override
        {
            std::unordered_map<char, Room> rooms;
            ReadInput(rooms);

            const std::optional<size_t> leftRightPathCost = FindLeftRightPathCost(rooms);
            if (leftRightPathCost.has_value())
            {
                outAnswer << leftRightPathCost.value();
            }
            else
            {
                outAnswer << "No path found";
            }
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            Super::RunPartTwo(outAnswer);
        }

    private:
        void ReadInput(std::unordered_map<char, Room>& outRooms) const
        {
            const std::vector<std::string>& inputLines = GetInputLines();

            size_t roomSize = 2;
            for (; roomSize < inputLines.size(); ++roomSize)
            {
                if (inputLines[roomSize].empty())
                {
                    roomSize -= 2;
                    break;
                }
            }

            if (roomSize >= inputLines.size())
            {
                return;
            }

            outRooms.reserve(inputLines.size() / (2 * roomSize));

            size_t inputLineIndex = 0;
            while (inputLineIndex < inputLines.size())
            {
                const char id = inputLines[inputLineIndex][6];
                auto [it, wasEmplaced] = outRooms.emplace(id, Room { id });

                inputLineIndex += 2;

                core::Grid<char>& recursiveRoom = it->second._recursiveRoom;
                recursiveRoom.Resize(roomSize, roomSize);
                for (size_t lineIndex = 0; lineIndex < roomSize; ++lineIndex)
                {
                    const std::string& inputLine = inputLines[inputLineIndex + lineIndex];
                    for (size_t columnIndex = 0; columnIndex < roomSize; ++columnIndex)
                    {
                        recursiveRoom.WriteAt(lineIndex, columnIndex) = inputLine[columnIndex];
                    }
                }

                inputLineIndex += roomSize + 1;

                core::Grid<char>& mundaneRoom = it->second._mundaneRoom;
                mundaneRoom.Resize(roomSize, roomSize);
                for (size_t lineIndex = 0; lineIndex < roomSize; ++lineIndex)
                {
                    const std::string& inputLine = inputLines[inputLineIndex + lineIndex];
                    for (size_t columnIndex = 0; columnIndex < roomSize; ++columnIndex)
                    {
                        mundaneRoom.WriteAt(lineIndex, columnIndex) = inputLine[columnIndex];
                    }
                }

                inputLineIndex += roomSize + 2;

                InitMundaneRoomPathCosts(mundaneRoom, it->second._mundaneRoomPathCosts, it->second._averageMundaneRoomPathCost);
            }
        }

        static void InitMundaneRoomPathCosts(const core::Grid<char>& room, core::Grid<std::optional<size_t>>& outPathCosts, size_t& outAveragePathCost)
        {
            // Vector2 coordinates are Y-X because grids are Line-Column

            size_t pathCount = 0;
            outAveragePathCost = 0;
            outPathCosts.Resize(4, 4);

            const size_t lastIndex = room.GetLineCount() - 1;
            const size_t halfIndex = room.GetLineCount() / 2;

            const std::vector<core::Vector2<size_t>> doors
            {
                { 0, halfIndex },           // up
                { lastIndex, halfIndex },   // down
                { halfIndex, 0 },           // left
                { halfIndex, lastIndex }    // right
            };

            auto heuristicCost = [] (const core::Vector2<size_t>& sourcePos, const core::Vector2<size_t>& destinationPos) -> size_t
            {
                const size_t dx = sourcePos[0] <= destinationPos[0] ? destinationPos[0] - sourcePos[0] : sourcePos[0] - destinationPos[0];
                const size_t dy = sourcePos[1] <= destinationPos[1] ? destinationPos[1] - sourcePos[1] : sourcePos[1] - destinationPos[1];
                return dx + dy;
            };

            auto findPathCost = [&] (const core::Vector2<size_t>& sourcePos, const core::Vector2<size_t>& destinationPos) -> std::optional<size_t>
            {
                std::deque<std::pair<core::Vector2<size_t>, size_t>> queue;
                queue.push_back({ sourcePos, 0 });

                std::vector<core::Vector2<size_t>> explored;
                explored.reserve(room.GetLineCount() * room.GetColumnCount());

                while (!queue.empty())
                {
                    const core::Vector2<size_t> pos = queue.front().first;
                    const size_t cost = queue.front().second;
                    queue.pop_front();

                    if (pos == destinationPos)
                    {
                        return std::make_optional<size_t>(cost);
                    }

                    if (std::find(std::cbegin(explored), std::cend(explored), pos) != std::cend(explored))
                    {
                        continue;
                    }

                    explored.push_back(pos);

                    // up
                    if (pos[0] > 0)
                    {
                        const core::Vector2<size_t> upPos { pos[0] - 1, pos[1] };
                        if (room.ReadAt(upPos) == '.')
                        {
                            queue.push_back({ upPos, cost + 1 });
                        }
                    }

                    // down
                    if (pos[0] < lastIndex)
                    {
                        const core::Vector2<size_t> downPos { pos[0] + 1, pos[1] };
                        if (room.ReadAt(downPos) == '.')
                        {
                            queue.push_back({ downPos, cost + 1 });
                        }
                    }

                    // left
                    if (pos[1] > 0)
                    {
                        const core::Vector2<size_t> leftPos { pos[0], pos[1] - 1 };
                        if (room.ReadAt(leftPos) == '.')
                        {
                            queue.push_back({ leftPos, cost + 1 });
                        }
                    }

                    // right
                    if (pos[1] < lastIndex)
                    {
                        const core::Vector2<size_t> rightPos { pos[0], pos[1] + 1 };
                        if (room.ReadAt(rightPos) == '.')
                        {
                            queue.push_back({ rightPos, cost + 1 });
                        }
                    }

                    std::sort(std::begin(queue), std::end(queue), [&heuristicCost, &destinationPos] (const std::pair<core::Vector2<size_t>, int>& lhs, const std::pair<core::Vector2<size_t>, int>& rhs)
                    {
                        const int lhsCost = lhs.second + heuristicCost(lhs.first, destinationPos);
                        const int rhsCost = rhs.second + heuristicCost(rhs.first, destinationPos);
                        return lhsCost < rhsCost;
                    });
                }

                return std::nullopt;
            };

            auto initPathCost = [&] (const DirectionType source, const DirectionType destination)
            {
                const size_t sourceIndex = static_cast<size_t>(source);
                const size_t destinationIndex = static_cast<size_t>(destination);

                const std::optional<size_t> pathCost = findPathCost(doors[sourceIndex], doors[destinationIndex]);
                if (pathCost.has_value())
                {
                    ++pathCount;
                    outAveragePathCost += pathCost.value();
                    outPathCosts.WriteAt(sourceIndex, destinationIndex) = pathCost.value();
                    outPathCosts.WriteAt(destinationIndex, sourceIndex) = pathCost.value();
                }
            };

            initPathCost(DirectionType::Up, DirectionType::Down);
            initPathCost(DirectionType::Up, DirectionType::Left);
            initPathCost(DirectionType::Up, DirectionType::Right);
            initPathCost(DirectionType::Down, DirectionType::Left);
            initPathCost(DirectionType::Down, DirectionType::Right);
            initPathCost(DirectionType::Left, DirectionType::Right);

            if (pathCount > 0)
            {
                outAveragePathCost = outAveragePathCost / pathCount;
            }
        }

        std::optional<size_t> FindLeftRightPathCost(const std::unordered_map<char, Room>& outRooms)
        {
            // TODO
            return std::nullopt;
        }

        char GetRoomId(const std::unordered_map<char, Room>& outRooms, const core::Vector2<size_t> pos, const size_t recursionCount)
        {
            std::vector<core::Vector2<size_t>> positions;
            positions.reserve(recursionCount);
            positions.push_back(pos);

            // TODO
            return 'T';
        }
    };
}
