#pragma once

#include <string>

namespace nc::asset
{
struct AssetImportStatus
{
        bool success = false;
        std::string message = "";
};
} // namespace nc::asset