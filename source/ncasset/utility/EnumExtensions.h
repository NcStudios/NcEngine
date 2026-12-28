#pragma once

#include "ncasset/AssetType.h"
#include "ncutility/NcError.h"

#include <algorithm>
#include <string>

namespace nc::asset
{
auto CanOutputMany(asset::AssetType type) -> bool
{
    return type == asset::AssetType::Mesh || type == asset::AssetType::SkeletalAnimation;
}

auto ToAssetType(std::string type) -> asset::AssetType
{
    std::ranges::transform(type, type.begin(), [](char c) { return std::tolower(c); });

    if (type == "audio-clip")
        return asset::AssetType::AudioClip;
    else if (type == "convex-hull")
        return asset::AssetType::ConvexHull;
    else if (type == "cube-map")
        return asset::AssetType::CubeMap;
    else if (type == "mesh")
        return asset::AssetType::Mesh;
    else if (type == "mesh-collider")
        return asset::AssetType::MeshCollider;
    else if (type == "skeletal-animation")
        return asset::AssetType::SkeletalAnimation;
    else if (type == "texture")
        return asset::AssetType::Texture;

    throw NcError("Failed to parse asset type from: " + type);
}

auto ToTextureFormat(const std::string& type) -> asset::TextureFormat
{
    using enum asset::TextureFormat;
    if (type == "UNKNOWN")
        return UNKNOWN;
    else if (type == "RGBA8_UNORM_SRGB")
        return RGBA8_UNORM_SRGB;
    else if (type == "RGBA8_UNORM")
        return RGBA8_UNORM;
    else if (type == "BC1_UNORM_SRGB")
        return BC1_UNORM_SRGB;
    else if (type == "BC1_UNORM")
        return BC1_UNORM;
    else if (type == "BC3_UNORM_SRGB")
        return BC3_UNORM_SRGB;
    else if (type == "BC3_UNORM")
        return BC3_UNORM;

    throw NcError{fmt::format("Unknown TextureFormat: {}", type)};
}

auto ToString(asset::TextureFormat format) -> std::string
{
    using enum asset::TextureFormat;
    if (format == UNKNOWN)
        return "UNKNOWN";
    else if (format == RGBA8_UNORM_SRGB)
        return "RGBA8_UNORM_SRGB";
    else if (format == RGBA8_UNORM)
        return "RGBA8_UNORM";
    else if (format == BC1_UNORM_SRGB)
        return "BC1_UNORM_SRGB";
    else if (format == BC1_UNORM)
        return "BC1_UNORM";
    else if (format == BC3_UNORM_SRGB)
        return "BC3_UNORM_SRGB";
    else if (format == BC3_UNORM)
        return "BC3_UNORM";

    throw NcError{fmt::format("Unknown TextureFormat: {}", static_cast<int>(format))};
}
} // namespace nc::asset
