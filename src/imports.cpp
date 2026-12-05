#include "../include/imports.hpp"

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

    bool IsPE(const std::string& path)
    {
        // convert to binary
        std::ifstream file(path, std::ios::binary);

        unsigned char magic[2]{};
        file.read(reinterpret_cast<char*>(magic), 2);

        return file.gcount() == 2 && magic[0] == 'M' && magic[1] == 'Z';
    }

    bool IsELF(const std::string& path)
    {
        std::ifstream file(path, std::ios::binary);

        unsigned char magic[4]{};
        file.read(reinterpret_cast<char*>(magic), 4);

        return file.gcount() == 4 && magic[0] == 0x7F && magic[1] == 'E' && magic[2] == 'L' && magic[3] == 'F';
    }
}


void Imports::PopulateFields(std::string_view path)
{
    imports.clear();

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

        // PE imports
        if (IsPE(filePath))
        {
            fileFormat = "Windows PE";

            peparse::parsed_pe* pe =
                peparse::ParsePEFromFile(filePath.c_str());

            if (pe)
            {
                auto callback =
                    [](void* context, const peparse::VA&, const std::string& module,const std::string& function) -> int
                {
                    auto* output = static_cast<std::vector<std::string>*>(context);

                    output->push_back( module + "!" + (function.empty() ? "<ordinal>" : function)
                    );

                    return 0;
                };

                peparse::IterImpVAString(pe, callback, &imports);

                peparse::DestructParsedPE(pe);

                status = "PE executable analyzed.";
            }
            else
            {
                status = "PE detected, but its imports could not be parsed.";
            }
        }

        //elf imports
        else if (IsELF(filePath))
        {
            fileFormat = "ELF";

            ELFIO::elfio reader;

            if (reader.load(filePath))
            {
                // Dynamic symbols contain symbols used by dynamically linked executables

                for (const auto& section : reader.sections)
                {
                    if (section->get_type() != SHT_DYNSYM) continue;

                    ELFIO::symbol_section_accessor symbols( reader, section.get() );

                    for ( ELFIO::Elf_Xword i = 0; i < symbols.get_symbols_num(); ++i)
                    {
                        std::string name;

                        ELFIO::Elf64_Addr value = 0;
                        ELFIO::Elf_Xword size = 0;

                        unsigned char bind = 0;
                        unsigned char type = 0;
                        unsigned char other = 0;

                        ELFIO::Elf_Half sectionIndex = SHN_UNDEF;

                        if (!symbols.get_symbol( i, name, value, size, bind, type, sectionIndex, other)) continue;


                        // Undefined function symbols are
                        // references that must be resolved externally.

                        if (sectionIndex == SHN_UNDEF && (type == STT_FUNC || type == STT_NOTYPE) && !name.empty())  imports.push_back(name);
                    }
                }

                status = "ELF executable analyzed.";
            }
            else
            {
                status = "ELF detected, but its sections could not be parsed.";
            }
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
void Imports::Display() const
{
    ImGui::TextDisabled("%s", status.c_str());

    ImGui::Text("Format: %s", fileFormat.c_str());

    if (isPlainText) return;

    ImGui::Separator();


//IMPORTS
    ImGui::Text("Imported Functions: %zu", imports.size());

    if (imports.empty())
    {
        ImGui::TextDisabled("No imported functions identified.");
        return;
    }

    if (ImGui::BeginTable( "ImportsTable", 1, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY, ImVec2(0, 250)))
    {
        ImGui::TableSetupColumn("Function");
        ImGui::TableHeadersRow();

        for (const auto& name : imports)
        {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted(name.c_str());
        }

        ImGui::EndTable();
    }
}
