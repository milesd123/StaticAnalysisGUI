#include "../include/strings.hpp"

#include <imgui.h>
#include <elfio/elfio.hpp>
#include <pe-parse/parse.h>

#include <filesystem>
#include <fstream>
#include <sstream>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <sys/wait.h>

using namespace ELFIO;

namespace
{
    // quote file paths for the shell
    std::string ShellQuote(const std::string& value)
    {
        std::string result = "'";

        for (char c : value)
        {
            if (c == '\'')
                result += "'\\''";
            else
                result += c;
        }

        result += "'";
        return result;
    }

    // Detect ordinary ASCII text files.
    bool IsPlainText(const std::string& path)
    {
        std::ifstream file(path, std::ios::binary);

        if (!file)
            return false;

        char c;
        bool hasContent = false;

        while (file.get(c))
        {
            hasContent = true;

            unsigned char byte = static_cast<unsigned char>(c);

            bool allowed = (byte >= 0x20 && byte <= 0x7E) || byte == '\n' || byte == '\r' || byte == '\t' || byte == '\f';

            if (!allowed) return false;
        }

        return hasContent;
    }

}


void Strings::PopulateFields(std::string_view path)
{
    strings.clear();

    fileFormat = "Unknown";
    status = "Analyzing file...";
    isPlainText = false;

    try
    {
        std::string filePath = std::filesystem::absolute( std::filesystem::path(path) ).string();

        if (!std::filesystem::exists(filePath) || !std::filesystem::is_regular_file(filePath))
        {
            status = "File does not exist or is not a regular file.";
            return;
        }

        // skip ascii text
        if (IsPlainText(filePath))
        {
            isPlainText = true;
            fileFormat = "Plain-text file";
            status = "Plain-text file detected. String extraction skipped.";
            return;
        }

        //get strings via strings cmd
        std::string command = "strings -a -t x -n 4 " + ShellQuote(filePath) + " 2>/dev/null";

        FILE* pipe = popen(command.c_str(), "r");

        if (!pipe)
        {
            status = "Could not execute the strings utility.";
            return;
        }

        std::string line;

        auto processLine = [&]()
        {
            if (line.empty()) return;

            std::istringstream stream(line);

            std::string offset;
            std::string value;

            if (stream >> offset)
            {
                stream >> std::ws;
                std::getline(stream, value);

                if (!value.empty())
                {
                    try
                    {
                        strings.push_back({std::stoull(offset, nullptr, 16), value });
                    }
                    catch (...)
                    {
                        // ignore malformed output lines
                    }
                }
            }

            line.clear();
        };

        int c;

        while ((c = std::fgetc(pipe)) != EOF)
        {
            if (c == '\n') processLine();
            else line.push_back(static_cast<char>(c));
        }

        processLine();

        int result = pclose(pipe);

        if (result == -1 || !WIFEXITED(result) || WEXITSTATUS(result) != 0)
        {
            status = "The strings utility failed.";
            return;
        }
        // unknown
        else
        {
            fileFormat = "Unknown binary";
            status = "Unrecognized executable format. Strings were extracted.";
        }
    }
    catch (const std::exception& e)
    {
        status = std::string("Analysis failed: ") + e.what();
    }
}

// Display
void Strings::Display() const
{
    ImGui::TextDisabled("%s", status.c_str());

    ImGui::Text("Format: %s", fileFormat.c_str());

    if (isPlainText) return;

    ImGui::Separator();

// STRINGS
    ImGui::Text("Strings: %zu", strings.size());

    ImGui::SliderInt( "Minimum Length", &minStringLength, 4, 64);

    if (ImGui::BeginTable( "StringsTable", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY, ImVec2(0, 300)))
    {
        ImGui::TableSetupColumn("Offset", ImGuiTableColumnFlags_WidthFixed, 100);
        ImGui::TableSetupColumn("Length", ImGuiTableColumnFlags_WidthFixed, 65);
        ImGui::TableSetupColumn("String", ImGuiTableColumnFlags_WidthStretch);

        ImGui::TableHeadersRow();

        // filter strings by size
        for (const auto& entry : strings)
        {
            if (entry.value.size() < static_cast<std::size_t>(minStringLength)) continue;

            ImGui::TableNextRow();

            ImGui::TableSetColumnIndex(0);
            ImGui::Text("0x%llX", static_cast<unsigned long long>(entry.offset));

            ImGui::TableSetColumnIndex(1);
            ImGui::Text("%zu", entry.value.size());

            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(entry.value.c_str());
        }

        ImGui::EndTable();
    }

    ImGui::Separator();

}
