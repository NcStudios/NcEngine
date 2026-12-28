#pragma once

#include "ncasset/Target.h"

#include <filesystem>

namespace nc::asset
{
struct AssetMetadata
{
        std::filesystem::path path = "";
        nc::asset::TargetOptions targetOptions = {};
};
} // namespace nc::asset