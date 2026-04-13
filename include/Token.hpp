#pragma once
#include <string>

enum class TokenType
{
    section_start, section_end, identifier, equals, value, comment, end_of_file
};

struct Token
{
    TokenType type{};
    std::string lexeme{};
    size_t line{1};
};