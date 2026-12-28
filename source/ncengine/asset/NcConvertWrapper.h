#pragma once

#include "AssetImportStatus.h"
#include "AssetMetadata.h"
#include "ncengine/config/Config.h"

#include <span>

namespace nc::asset
{
/**
 * NcConvertWrapper is a wrapper for nc-convert: responsible for handling asset import, deletion, and manifest management at runtime.
 */
class NcConvertWrapper
{
    public:
        explicit NcConvertWrapper(const nc::config::AssetImportSettings& assetImportSettings);
        auto AddOrUpdate(const AssetMetadata& assetMetadata) const noexcept -> AssetImportStatus;
        auto AddOrUpdate(std::span<const AssetMetadata> assetMetadata) const noexcept -> AssetImportStatus;
        auto Delete(const AssetMetadata& assetMetadata) const noexcept -> AssetImportStatus;
        auto Delete(std::span<const AssetMetadata> assetMetadata) const noexcept -> AssetImportStatus;
        auto Refresh() const noexcept -> AssetImportStatus;

    private:
        void AddOrUpdateManifest(const AssetMetadata& assetMetadata) const;
        void DeleteFromManifest(const AssetMetadata& assetMetadata) const;
        auto ValidateManifest() const -> bool;

        nc::config::AssetImportSettings m_assetImportSettings;
};
} // namespace nc::asset