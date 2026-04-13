#include "Parser.hpp"
#include "IniException.hpp"

Parser::Parser(std::vector<Token> tokens) : m_tokens_(std::move(tokens))
{
}

const Token& Parser::peek_() const { return m_tokens_[m_pos_]; }
const Token& Parser::move_() { return m_tokens_[m_pos_++]; }

bool Parser::match_(TokenType type)
{
    if (peek_().type == type)
    {
        move_();
        return true;
    }
    return false;
}

void Parser::expect_(TokenType type, const std::string& msg)
{
    if (peek_().type != type)
    {
        throw IniException(msg + " at line " + std::to_string(peek_().line));
    }
}

Parser::Data Parser::parse()
{
    Data data{};

    std::string current_section{};

    while (peek_().type != TokenType::end_of_file)
    {
        if (match_(TokenType::section_start))
        {
            const auto name{ move_() };

            if (name.type != TokenType::identifier)
            {
                throw IniException("Invalid section name at line " + std::to_string(name.line));
            }

            current_section = name.lexeme;
            match_(TokenType::section_end);
        }
        else if (peek_().type == TokenType::identifier)
        {
            const auto key{ move_() };

            expect_(TokenType::equals, "Syntax error");
            move_();

            const auto value{ move_() };

            data[current_section][key.lexeme] = { value.lexeme, key.line };
        }
        else
        {
            move_();
        }
    }

    return data;
}