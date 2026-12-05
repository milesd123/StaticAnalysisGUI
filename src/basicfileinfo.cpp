#include "../include/basicfileinfo.hpp"

#include <imgui.h>
#include <elfio/elfio.hpp>
#include <pe-parse/parse.h>

#include <unistd.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <format>
#include <fstream>
#include <limits>
#include <memory>

namespace fs = std::filesystem;

static std::string FormatBytes(std::uint64_t bytes)
{
    constexpr std::array<const char*, 5> units{ "Bytes", "KB", "MB", "GB", "TB" };

    double value = static_cast<double>(bytes);
    std::size_t unit = 0;

    while (value >= 1024.0 && unit < units.size() - 1)
    {
        value /= 1024.0;
        ++unit;
    }

    if (unit == 0)
        return std::format("{} Bytes", bytes);

    return std::format("{:.2f} {} ({} bytes)", value, units[unit], bytes);
}

static std::string FormatTime(std::time_t timestamp, bool utc)
{
    std::tm tm{};

    if (!(utc ? gmtime_r(&timestamp, &tm) : localtime_r(&timestamp, &tm))) return "Unavailable";

    char buf[64];
    std::strftime(buf, sizeof(buf), utc ? "%Y-%m-%d %H:%M:%S UTC" : "%b %d, %Y %H:%M:%S", &tm);
    return buf;
}

static std::string GetElfArchitecture(ELFIO::Elf_Half machine)
{
    switch (machine)
    {
        case ELFIO::EM_386: return "x86";
        case ELFIO::EM_X86_64: return "x86-64";
        case ELFIO::EM_ARM: return "ARM";
        case ELFIO::EM_AARCH64: return "ARM64";
        case ELFIO::EM_MIPS: return "MIPS";
        case ELFIO::EM_PPC: return "PowerPC";
        case ELFIO::EM_PPC64: return "PowerPC64";
        case ELFIO::EM_RISCV: return "RISC-V";
        case ELFIO::EM_SPARC: return "SPARC";
        default: return std::format("Unknown (0x{:X})", machine);
    }
}

static std::string GetElfOS(unsigned char osabi)
{
    switch (osabi)
    {
        case ELFIO::ELFOSABI_LINUX: return "Linux";
        case ELFIO::ELFOSABI_FREEBSD: return "FreeBSD";
        case ELFIO::ELFOSABI_NETBSD: return "NetBSD";
        case ELFIO::ELFOSABI_OPENBSD: return "OpenBSD";
        case ELFIO::ELFOSABI_SOLARIS: return "Solaris";
        case ELFIO::ELFOSABI_HPUX: return "HP-UX";
        // OS/ABI 0 is what most Linux binaries use
        case ELFIO::ELFOSABI_NONE: return "Linux / Unix (System V ABI)";
        default: return "Unknown";
    }
}

// parse windows PE
void BasicFileInfo::ParsePE()
{
    fileType = "Windows Executable (PE)";
    operatingSystem = "Windows";

    std::unique_ptr<peparse::parsed_pe, decltype(&peparse::DestructParsedPE)> pe(peparse::ParsePEFromFile(filePath.c_str()), &peparse::DestructParsedPE);

    if (!pe)
    {
        note = "pe-parse could not read this file: " + peparse::GetPEErrString();
        return;
    }

    const auto& nt = pe->peHeader.nt;

    architecture = peparse::GetMachineAsString(pe.get());

    const bool isDll = (nt.FileHeader.Characteristics & 0x2000) != 0;

    // PE32 and PE32+ use different structs with identical member names
    std::uint64_t rva = 0;
    bool is64 = false;

    auto readOptional = [&](const auto& oh)
    {
        virtualSize = oh.SizeOfImage;
        imageBase   = oh.ImageBase;
        rva         = oh.AddressOfEntryPoint;
    };

    if (nt.OptionalMagic == peparse::NT_OPTIONAL_64_MAGIC)
    {
        is64 = true;
        readOptional(nt.OptionalHeader64);
    }
    else if (nt.OptionalMagic == peparse::NT_OPTIONAL_32_MAGIC)
    {
        readOptional(nt.OptionalHeader);
    }
    else
    {
        note = "Unrecognized optional header; image size and entry point unavailable.";
    }

    if (rva != 0) entryPoint = imageBase + rva;

    fileType = std::format("Windows {} (PE32{})", isDll ? "Dynamic Library" : "Executable", is64 ? "+" : "");

    // Deterministic (/Brepro) builds store a hash here instead of a real time.
    if (nt.FileHeader.TimeDateStamp != 0) compileTime = FormatTime(static_cast<std::time_t>(nt.FileHeader.TimeDateStamp), true);
    else compileTime = "Not set in header";
}

// ELF file using elfio
void BasicFileInfo::ParseELF()
{
    fileType = "ELF";

    ELFIO::elfio reader;
    std::ifstream in(filePath, std::ios::binary);

    if (!in || !reader.load(in))
    {
        note = "ELFIO could not read this file.";
        return;
    }

    const bool is64 = reader.get_class() == ELFIO::ELFCLASS64;
    const bool le = reader.get_encoding() == ELFIO::ELFDATA2LSB;

    architecture = std::format("{} ({}-bit, {})", GetElfArchitecture(reader.get_machine()), is64 ? 64 : 32, le ? "little-endian" : "big-endian");
    operatingSystem = GetElfOS(reader.get_os_abi());
    entryPoint = reader.get_entry();

    // Image size = span of the loadable segments (like SizeOfImage in PE).
    std::uint64_t lo = std::numeric_limits<std::uint64_t>::max();
    std::uint64_t hi = 0;
    bool hasInterp = false;

    for (ELFIO::Elf_Half i = 0; i < reader.segments.size(); ++i)
    {
        const ELFIO::segment* seg = reader.segments[i];

        if (seg->get_type() == ELFIO::PT_LOAD)
        {
            const std::uint64_t va  = seg->get_virtual_address();
            const std::uint64_t mem = seg->get_memory_size();

            if (mem <= std::numeric_limits<std::uint64_t>::max() - va)
            {
                lo = std::min(lo, va);
                hi = std::max(hi, va + mem);
            }
        }
        else if (seg->get_type() == ELFIO::PT_INTERP)
        {
            hasInterp = true;
        }
    }

    if (hi > lo)
    {
        virtualSize = hi - lo;
        imageBase   = lo;
    }

    const char* kind = "Unknown type";

    switch (reader.get_type())
    {
        case ELFIO::ET_REL: kind = "Relocatable object"; break;
        case ELFIO::ET_EXEC: kind = "Executable"; break;
        case ELFIO::ET_DYN: kind = hasInterp ? "Position-independent executable" : "Shared library"; break;
        case ELFIO::ET_CORE: kind = "Core dump"; break;
        default: break;
    }

    fileType = std::format("ELF {}-bit {}", is64 ? 64 : 32, kind);
    compileTime = "Not stored in ELF files";
}


void BasicFileInfo::PopulateFields(std::string_view sv)
{
    *this = BasicFileInfo{}; // resets all fields

    if (sv.empty()) return;

    filePath = std::string(sv);

    const fs::path path(filePath);
    std::error_code ec;

    if (!fs::exists(path, ec))
    {
        note = "File does not exist.";
        return;
    }

    if (!fs::is_regular_file(path, ec))
    {
        note = "Not a regular file.";
        return;
    }

    // Everything below is filled for any regular file, whatever its format.
    fileName = path.filename().string();
    physicalSize = fs::file_size(path, ec);

    canRead = access(filePath.c_str(), R_OK) == 0;
    canWrite = access(filePath.c_str(), W_OK) == 0;
    canExecute = access(filePath.c_str(), X_OK) == 0;

    #ifndef __APPLE__ // REMEMBER when building on linux to check hjere...
        const auto mtime = fs::last_write_time(path, ec);
        if (!ec)
        {
                const auto sys = std::chrono::clock_cast<std::chrono::system_clock>(mtime);
                modifiedTime = FormatTime(std::chrono::system_clock::to_time_t(sys), false);
        
        }
    #endif

    // get format by magic bytes
    std::array<unsigned char, 4> magic{};
    std::ifstream in(path, std::ios::binary);

    if (!in)
    {
        note = "Could not open the file for reading.";
        return;
    }

    in.read(reinterpret_cast<char*>(magic.data()), magic.size());
    const auto got = in.gcount();
    in.close();

    if (got >= 2 && magic[0] == 'M' && magic[1] == 'Z')
        ParsePE();
    else if (got == 4 && magic[0] == 0x7F && magic[1] == 'E' && magic[2] == 'L' && magic[3] == 'F')
        ParseELF();
    else
        note = "Unsupported format (only PE and ELF are analysed).";
}

// ImGUI Display
void BasicFileInfo::Display() const
{
    // Nothing selected, or the file couldn't be examined at all
    if (fileName.empty())
    {
        if (note.empty())
        {
            ImGui::TextDisabled("Upload a file!");
        }
        else
        {
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.35f, 0.35f, 1.0f));
            ImGui::TextWrapped("%s", note.c_str());
            ImGui::PopStyleColor();
        }
        return;
    }

    ImGui::Text("%s", fileName.c_str());
    ImGui::TextDisabled("%s", filePath.c_str());

    if (!note.empty())
    {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.8f, 0.3f, 1.0f));
        ImGui::TextWrapped("%s", note.c_str());
        ImGui::PopStyleColor();
    }

    ImGui::Separator();

    if (!ImGui::BeginTable("BasicFileInfo", 2, ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp)) return

    ImGui::TableSetupColumn("Property");
    ImGui::TableSetupColumn("Information");
    ImGui::TableHeadersRow();

    auto row = [](const char* label, const std::string& value)
    {
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::TextUnformatted(label);
        ImGui::TableSetColumnIndex(1);
        ImGui::TextWrapped("%s", value.c_str());
    };

    auto permissionRow = [](const char* label, bool enabled)
    {
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::TextUnformatted(label);
        ImGui::TableSetColumnIndex(1);

        if (enabled)
            ImGui::TextColored(ImVec4(0.35f, 0.85f, 0.45f, 1.0f), "Yes");
        else
            ImGui::TextDisabled("No");
    };

    row("File Type", fileType);
    row("Architecture", architecture);
    row("Operating System", operatingSystem);

    permissionRow("Read", canRead);
    permissionRow("Write", canWrite);
    permissionRow("Execute", canExecute);

    row("Physical Size", FormatBytes(physicalSize));
    row("Virtual Size", virtualSize ? FormatBytes(virtualSize) : "N/A");

    if (imageBase != 0)
        row("Image Base", std::format("0x{:X}", imageBase));

    row("Entry Point", entryPoint ? std::format("0x{:X}", entryPoint) : "None");
    row("Build Timestamp", compileTime);
    row("Last Modified", modifiedTime);

    ImGui::EndTable();
}