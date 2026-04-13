#pragma once

#include <algorithm>
#include <string>
#include <string_view>
#include <vector>

namespace helpers
{
    inline size_t levenshtein(std::string_view a, std::string_view b)
    {
        const auto n{ a.size() }, m{ b.size() };

        std::vector<size_t> dp(m + 1);

        for (size_t j{}; j <= m; ++j)
        {
            dp[j] = j;
        }

        for (size_t i{1}; i <= n; ++i)
        {
            size_t prev{ dp[0] };

            dp[0] = i;

            for (size_t j{1}; j <= m; ++j)
            {
                const size_t temp{ dp[j] };

                dp[j] = (a[i - 1] == b[j - 1]) ? prev : 1 + std::min({prev, dp[j], dp[j - 1]});
                prev = temp;
            }
        }

        return dp[m];
    }

    inline std::string format_suggestions(const std::vector<std::string>& input)
    {
        if (input.empty())
        {
            return {};
        }

        std::string out{ " Did you mean: " };

        for (size_t i{}; i < input.size(); ++i)
        {
            if (i)
            {
                out += ", ";
            }
            
            out += input[i];
        }

        return out;
    }

    template<typename Map>
    std::vector<std::string> suggest(std::string_view target, const Map& container)
    {
        if (container.size() <= 3)
        {
            std::vector<std::string> result{};
            result.reserve(container.size());

            for (const auto& [name, _] : container)
            {
                result.push_back(name);
            }

            return result;
        }

        std::vector<std::pair<size_t, std::string>> candidates{};

        for (const auto& [name, _] : container)
        {
            const size_t dist{ levenshtein(target, name) };

            if (dist <= 3)
            {
                candidates.emplace_back(dist, name);
            }
        }

        std::sort(
            candidates.begin(), candidates.end(),
            [](auto const& a, auto const& b) { return a.first < b.first; }
        );

        std::vector<std::string> result{};

        result.reserve(std::min(candidates.size(), static_cast<size_t>(3)));

        for (size_t i{}; i < candidates.size() && i < 3; ++i)
        {
            result.push_back(candidates[i].second);
        }

        return result;
    }
}