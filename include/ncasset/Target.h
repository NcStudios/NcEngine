#pragma once

#include "ncasset/AssetType.h"

#include <filesystem>
#include <optional>

namespace nc::asset
{
/** @brief Target-specific options */
struct TargetOptions
{
        asset::AssetType type = asset::AssetType::AudioClip;
        asset::TextureFormat textureFormat = asset::TextureFormat::RGBA8_UNORM_SRGB;
        bool generateMips = false;
        bool optimizeMesh = false;

        auto operator==(const TargetOptions& other) const -> bool
        {
            return type == other.type && textureFormat == other.textureFormat && generateMips == other.generateMips && optimizeMesh == other.optimizeMesh;
        }
};

/** @brief Data describing a required asset conversion. */
struct Target
{
        Target(std::filesystem::path source,
               std::filesystem::path destination,
               std::optional<std::string> subResource = std::nullopt,
               TargetOptions options_ = TargetOptions{})
            : sourcePath{std::move(source)},
              destinationPath{std::move(destination)},
              subResourceName{std::move(subResource)},
              options{options_}
        {
        }

        std::filesystem::path sourcePath;
        std::filesystem::path destinationPath;
        std::optional<std::string> subResourceName;
        TargetOptions options;
};

/** @brief Data describing an asset for source code generation. */
struct ReflectedTarget
{
        std::string name;
        std::string path;
};
} // namespace nc::asset
