#pragma once

#include "AssetMetadata.h"

#include <filesystem>
#include <string>

namespace nc::asset
{
auto BackupManifest(const std::filesystem::path& manifestPath) -> std::string;
void RestoreManifest(const std::filesystem::path& manifestPath, const std::string& backup);
void Delete(std::string& manifest, const nc::asset::AssetMetadata& assetMetadata);
} // namespace nc::asset