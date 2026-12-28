#pragma once

#include "ncasset/AssetType.h"
#include <filesystem>

namespace nc::asset
{
struct AssetMetadata
{
        const nc::asset::AssetType& assetType = AssetType::AudioClip;
        std::filesystem::path path = "";
        bool isTextureSrgb = false;
};
} // namespace nc::asset