#pragma once

#include "Lexer.hpp"
#include "Parser.hpp"
#include "IniException.hpp"
#include "StringUtils.hpp"

#include <fstream>
#include <iterator>
#include <string>
#include <string_view>
#include <utility>

namespace {

    inline std::string read_file(const std::string& filename)
    {
        std::ifstream file(filename, std::ios::binary);

        if (!file)
        {
            throw IniException("Cannot open file");
        }

        return { std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>() };
    }

    template<typename T>
    T convert_value(std::string_view value)
    {
        try
        {
            if constexpr (std::is_same_v<T, int>)
            {
                return value.empty() ? 0 : std::stoi(std::string(value));
            }
            else if constexpr (std::is_same_v<T, double>)
            {
                return value.empty() ? 0.0 : std::stod(std::string(value));
            }   
            else if constexpr (std::is_same_v<T, bool>)
            {
                return value == "true" || value == "1";
            }
            else
            {
                return std::string(value);
            }
        }
        catch (...)
        {
            throw IniException("Conversion error for value: '" + std::string(value) + "'");
        }
    }

    inline std::pair<std::string, std::string> split_section_key(std::string_view path)
    {
        const auto dot{ path.find('.') };

        if (dot == std::string_view::npos)
        {
            throw IniException("Invalid path format");
        }

        return { std::string(path.substr(0, dot)), std::string(path.substr(dot + 1)) };
    }
}

class IniConfig
{
    private:
        Parser::Data m_data{};

    public:
        explicit IniConfig(const std::string& filename) : m_data(Parser(Lexer(read_file(filename)).tokenize()).parse())
        {
        }

        template<typename T>
        T get_value(const std::string& path) const
        {
            const auto [section, key]{ split_section_key(path) };
            const auto section_it{ m_data.find(section) };

            if (section_it == m_data.end())
            {
                throw IniException(
                    "Unknown section '" + section + "'"
                    + helpers::format_suggestions(helpers::suggest(section, m_data))
                );
            }

            const auto key_it{ section_it -> second.find(key) };

            if (key_it == section_it -> second.end())
            {
                throw IniException(
                    "Unknown key '" + key + "' in section '" + section + "'"
                    + helpers::format_suggestions(helpers::suggest(key, section_it -> second))
                );
            }

            return convert_value<T>(key_it -> second.data);
        }
};