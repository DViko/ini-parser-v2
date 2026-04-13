#pragma once

#include <stdexcept>
#include <string>

struct IniException : public std::runtime_error
{
    explicit IniException(const std::string& msg) : std::runtime_error(msg)
    {
    }
};