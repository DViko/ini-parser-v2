#include "IniConfig.hpp"
#include <iostream>

template<typename T>
void print_value(const T& value, const std::string& label)
{
    std::cout << "Value of : " << label << ": " << value << "\n";
}

int main()
{
    try
    {
        IniConfig cfg("../files/example.ini");

        const std::pair<const char*, const char*> tests[]
        {
            {"Section1.var1", "double"},
            {"Section2.var1", "int"},
            {"Section2.var2", "string"},
            {"Section4.Type", "bool"},
            {"Section5.var2", "double"},
        };

        for (const auto& [path, type] : tests)
        {
            try
            {
                if (std::string_view(type) == "int")
                {
                    print_value(cfg.get_value<int>(path), path);
                }
                else if (std::string_view(type) == "double")
                {
                    print_value(cfg.get_value<double>(path), path);
                }
                else if (std::string_view(type) == "bool")
                {
                    print_value(cfg.get_value<bool>(path), path);
                }
                else
                {
                    std::cout << "Value of " << path << ": " << cfg.get_value<std::string>(path) << "\n";
                }
            }
            catch (const std::exception& error)
            {
                std::cout << "Error: " << error.what() << "\n";
            }
        }
    }
    catch (const std::exception& error)
    {
        std::cout << "Error: " << error.what() << "\n";
    }
}