
#pragma once
#include "imgui_headers.hpp"

#include <string>
#include <string_view>
#include <vector>
#include <cstdint>

class Imports
{
public:
    void PopulateFields(std::string_view path);
    void Display() const;

private:
    std::vector<std::string> imports;

    std::string fileFormat = "Unknown";
    std::string status = "No file analyzed.";

    bool isPlainText = false;
};
