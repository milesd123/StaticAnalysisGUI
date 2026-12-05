#pragma once
#include <string>

inline std::string ShellQuote(const std::string& value)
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

inline bool IsPlainText(const std::string& path)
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