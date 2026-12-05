#include "../include/hash.hpp"
#include "utils.hpp"

void Hash::PopulateFields(std::string_view path)
{
    sha256.clear();
    error.clear();

    if (path.empty())
    {
        error = "No file path provided.";
        return;
    }

    const std::string quotedPath = ShellQuote(std::string(path));

    // linux only 
    const std::string command = "sha256sum -- " + quotedPath;

    FILE* pipe = popen(command.c_str(), "r");

    if (!pipe)
    {
        error = "Failed to execute hashing command.";
        return;
    }

    std::array<char, 256> buffer{};
    std::string output;

    while (fgets(buffer.data(), buffer.size(), pipe))
    {
        output += buffer.data();
    }

    const int status = pclose(pipe);

    if (status == -1 || !WIFEXITED(status) || WEXITSTATUS(status) != 0)
    {
        error = "Failed to calculate SHA-256. Check the file path.";
        return;
    }

    // Output format <sha256>  <filename>
    std::istringstream stream(output);
    stream >> sha256;

    if (sha256.size() != 64)
    {
        sha256.clear();
        error = "Invalid SHA-256 output.";
    }
}

void Hash::Display() const
{
    ImGui::SeparatorText("File Hash (SHA-256)");

    if (!error.empty())
    {
        ImGui::TextColored(
            ImVec4(1.0f, 0.3f, 0.3f, 1.0f),
            "%s", error.c_str()
        );
        return;
    }

    if (sha256.empty())
    {
        ImGui::TextDisabled("No hash available.");
        return;
    }

    ImGui::TextWrapped("%s", sha256.c_str());

    if (ImGui::SmallButton("Copy Hash"))
    {
        ImGui::SetClipboardText(sha256.c_str());
    }

    ImGui::SameLine();

    const std::string vtURL = "https://www.virustotal.com/gui/file/" + sha256 + "/detection";

    ImGui::TextLinkOpenURL("Search on VirusTotal", vtURL.c_str());

    ImGui::Spacing();

    ImGui::TextDisabled("Searches VirusTotal for an existing file report.");
}