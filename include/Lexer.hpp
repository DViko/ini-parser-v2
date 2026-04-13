#pragma once

#include "Token.hpp"

#include <string>
#include <vector>

class Lexer
{
    private:
        std::string m_source_{};
        size_t m_pos_{}, m_line_{1};

        bool is_at_end_() const;
        char peek_() const;
        char move_();
        void skip_whitespace_();
        Token make_identifier_();
        Token make_value_();
        Token make_comment_();

    public:
        explicit Lexer(std::string source);
        std::vector<Token> tokenize();
};