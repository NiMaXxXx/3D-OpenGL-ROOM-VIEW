#pragma once

#include <string>
#include <fstream>

// Looks for a resource file relative to the current working directory,
// walking up the tree. This lets the .exe run from the build folder while
// resources stay in the repository root (source/).
inline std::string findResource(const std::string& relative)
{
    static const char* prefixes[] = { "", "../", "../../", "../../../", "../../../../" };

    for (const char* prefix : prefixes)
    {
        std::string candidate = std::string(prefix) + relative;
        std::ifstream file(candidate, std::ios::binary);
        if (file.good())
            return candidate;
    }

    return relative;
}
