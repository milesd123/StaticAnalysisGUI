#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <filesystem>

class BasicFileInfo
{
public:
    void PopulateFields(std::string_view path);
    void Display() const;

private:
    void ParsePE();
    void ParseELF();

    std::string note;   // shown as a warning when something couldn't be read

    // General information
    std::string fileName;
    std::string filePath;
    std::string fileType = "Unknown";
    std::string architecture = "Unknown";
    std::string operatingSystem = "Unknown";

    // Permissions (for the current user)
    bool canRead = false;
    bool canWrite = false;
    bool canExecute = false;

    // Sizes
    std::uint64_t physicalSize = 0;
    std::uint64_t virtualSize = 0;   // 0 = unknown

    // Executable information
    std::uint64_t imageBase = 0;   // 0 = unknown
    std::uint64_t entryPoint = 0;   // virtual address, 0 = none
    std::string   compileTime = "Unavailable";
    std::string   modifiedTime = "Unavailable";
};