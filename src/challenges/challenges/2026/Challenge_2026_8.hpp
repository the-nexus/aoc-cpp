
#pragma once

#include "challenges/Challenge.hpp"

#include <memory>

namespace aoc::challenges
{
    class Challenge_2026_8 final : public Challenge<2026, 8>
    {
        using Super = Challenge<2026, 8>;

        struct SeedToken
        {
            explicit SeedToken(const char token) : _token(token) {}

            std::shared_ptr<SeedToken> _previous;
            std::shared_ptr<SeedToken> _next;
            char _token = '\0';
        };

    public:
        Challenge_2026_8(std::vector<std::string>&& inputLines)
            : Super(std::move(inputLines))
        {}

        void RunPartOne(std::ostream& outAnswer) override
        {
            outAnswer << GetPassword(0);
        }

        void RunPartTwo(std::ostream& outAnswer) override
        {
            outAnswer << GetPassword(100000000000000);
        }

    private:

        std::string GetPassword(const size_t offset)
        {
            const std::string seed = GetInputLine(0).substr(GetInputLine(0).find_first_of(':') + 2);
            const size_t start = std::stoi(GetInputLine(1).substr(GetInputLine(1).find_first_of(':') + 2)) + offset - 1;
            const size_t length = std::stoi(GetInputLine(2).substr(GetInputLine(2).find_first_of(':') + 2));

            std::string password(length, '?');
            for (size_t i = 0; i < length; ++i)
            {
                password[i] = GetToken(seed, start + i);
            }

            return password;
        }

        char GetToken(const std::string& seed, const size_t position)
        {
            if (position < seed.size())
            {
                return seed[position];
            }

            size_t step = 0;
            size_t requiredSize = seed.size();
            while (requiredSize <= position)
            {
                ++step;
                requiredSize += step;
            }

            const size_t nextPosition = (step - 1) + (requiredSize - position - 1);
            return GetToken(seed, nextPosition);
        }
    };
}
