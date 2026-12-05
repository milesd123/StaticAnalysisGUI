#pragma once
#include "imgui_headers.hpp"
#include <string>
#include <string_view>

class Hash
{
public:
    void PopulateFields(std::string_view path);
    void Display() const;

private:
    std::string sha256;
    std::string error;
};