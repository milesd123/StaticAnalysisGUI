
#pragma once
#include "imgui_headers.hpp"

#include <string>
#include <string_view>
#include <vector>
#include <cstdint>

class Strings
{
public:
    void PopulateFields(std::string_view path);
    void Display() const;

private:
    struct StringEntry
    {
        std::uint64_t offset;
        std::string value;
    };

    std::vector<StringEntry> strings;

    std::string fileFormat = "Unknown";
    std::string status = "No file analyzed.";

    bool isPlainText = false;

    // ImGui filter state
    mutable int minStringLength = 4;
};
