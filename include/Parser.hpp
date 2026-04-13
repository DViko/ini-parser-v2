#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include "Token.hpp"

class Parser
{
    private:
        std::vector<Token> m_tokens_{};
        size_t m_pos_{};

        const Token& peek_() const;
        const Token& move_();
        bool match_(TokenType type);
        void expect_(TokenType type, const std::string& msg);

    public:
        struct Value
        {
            std::string data{};
            size_t line{};
        };

        using Section = std::unordered_map<std::string, Value>;
        using Data = std::unordered_map<std::string, Section>;

        explicit Parser(std::vector<Token> tokens);
        Data parse();
};