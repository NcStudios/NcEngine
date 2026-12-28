#pragma once

#include "ncasset/AssetType.h"

#include <string>
#include <string_view>

namespace nc::convert
{
auto ToAssetType(std::string type) -> asset::AssetType;
auto ToString(asset::AssetType type) -> std::string_view;

auto IsCompressedTextureFormat(asset::TextureFormat format) -> bool;
auto TextureFormatHasAlpha(asset::TextureFormat format) -> bool;
auto GetMinimumDimension(asset::TextureFormat format) -> uint32_t;
auto ToTextureFormat(const std::string& type) -> asset::TextureFormat;
auto ToString(asset::TextureFormat format) -> std::string_view;
} // namespace nc::convert
