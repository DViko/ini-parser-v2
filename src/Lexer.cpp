#include "Lexer.hpp"

#include <cctype>
#include <string_view>

Lexer::Lexer(std::string source) : m_source_(std::move(source)) {}

bool Lexer::is_at_end_() const { return m_pos_ >= m_source_.size(); }
char Lexer::peek_() const { return is_at_end_() ? '\0' : m_source_[m_pos_]; }
char Lexer::move_() { return m_source_[m_pos_++]; }

void Lexer::skip_whitespace_()
{
    while (!is_at_end_())
    {
        unsigned char elem{ static_cast<unsigned char>(peek_()) };

        if (!std::isspace(elem)) break;

        if (elem == '\n')
        {
            ++m_line_;
        }
        else if (elem == '\r')
        {
            ++m_line_;

            if (m_pos_ + 1 < m_source_.size() && m_source_[m_pos_ + 1] == '\n')
            {
                ++m_pos_;
            }
        }
        move_();
    }
}

std::vector<Token> Lexer::tokenize()
{
    std::vector<Token> tokens{};

    while (!is_at_end_())
    {
        skip_whitespace_();

        if (is_at_end_())
        {
            break;
        }
        char elem{ peek_() };

        switch (elem)
        {
            case ';':
                tokens.push_back(make_comment_());
                break;
            case '[':
                move_(); tokens.emplace_back(TokenType::section_start, "[", m_line_);
                break;
            case ']':
                move_(); tokens.emplace_back(TokenType::section_end, "]", m_line_);
                break;
            case '=':
            {
                move_();
                tokens.emplace_back(TokenType::equals, "=", m_line_);

                size_t look{ m_pos_ };

                while (look < m_source_.size() && (m_source_[look] == ' ' || m_source_[look] == '\t'))
                {
                    ++look;
                }

                if (look >= m_source_.size() || m_source_[look] == '\n' || m_source_[look] == '\r' || m_source_[look] == ';')
                {
                    tokens.emplace_back(TokenType::value, "", m_line_);
                }
                break;
            }
            default:
                if (std::isalpha(static_cast<unsigned char>(elem)) || elem == '_')
                {
                    tokens.push_back(make_identifier_());
                }
                else
                {
                    tokens.push_back(make_value_());
                }
        }
    }

    tokens.emplace_back(TokenType::end_of_file, "", m_line_);
    return tokens;
}

Token Lexer::make_identifier_()
{
    size_t start{ m_pos_ };

    while (!is_at_end_() && (std::isalnum(peek_()) || peek_() == '_'))
    {
        move_();
    }

    return {TokenType::identifier, std::string(m_source_.data() + start, m_pos_ - start), m_line_};
}

Token Lexer::make_value_()
{
    size_t start{ m_pos_ };

    while (!is_at_end_() && peek_() != '\n' && peek_() != ';')
    {
        move_();
    }

    std::string_view raw{ m_source_.data() + start, m_pos_ - start };

    while (!raw.empty() && std::isspace(static_cast<unsigned char>(raw.back())))
    {
        raw.remove_suffix(1);
    }

    return {TokenType::value, std::string(raw), m_line_};
}

Token Lexer::make_comment_()
{
    size_t start{ m_pos_ };

    while (!is_at_end_() && peek_() != '\n')
    {
        move_();
    }

    return {TokenType::comment, std::string(m_source_.data() + start, m_pos_ - start), m_line_};
}
