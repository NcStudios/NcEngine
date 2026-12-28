#include "NcConvertWrapper.h"
#include "ManifestFileUtilities.h"

#include "ncutility/NcError.h"

#include "fmt/format.h"

#include <fstream>

namespace nc::asset
{
NcConvertWrapper::NcConvertWrapper(const nc::config::AssetImportSettings& assetImportSettings)
    : m_assetImportSettings(assetImportSettings)
{
    if (m_assetImportSettings.ncConvertPath.empty())
    {
        throw std::invalid_argument("ncConvertPath cannot be empty");
    }

    if (m_assetImportSettings.manifestPath.empty())
    {
        throw std::invalid_argument("manifestPath cannot be empty");
    }

    if (m_assetImportSettings.codeGenerationNamespace.empty())
    {
        throw std::invalid_argument("codeGenerationNamespace cannot be empty");
    }

    if (m_assetImportSettings.codeGenerationOutputPath.empty())
    {
        throw std::invalid_argument("codeGenerationOutputPath cannot be empty");
    }

    if (m_assetImportSettings.rawAssetsBasePath.empty())
    {
        throw std::invalid_argument("rawAssetsBasePath cannot be empty");
    }
}

auto NcConvertWrapper::AddOrUpdate(const AssetMetadata& assetMetadata) const noexcept -> AssetImportStatus
{
    const auto backup = BackupManifest(m_assetImportSettings.manifestPath);

    try
    {
        AddOrUpdateManifest(assetMetadata);
    }
    catch (const std::exception& e)
    {
        RestoreManifest(m_assetImportSettings.manifestPath, backup);
        return {false, fmt::format("AddOrUpdate failed: {}", e.what())};
    }

    if (ValidateManifest())
    {
        return {true, "AddOrUpdate succeeded"};
    }

    RestoreManifest(m_assetImportSettings.manifestPath, backup);
    return {false, "AddOrUpdate failed"};
}

auto NcConvertWrapper::AddOrUpdate(std::span<const AssetMetadata> assetMetadata) const noexcept -> AssetImportStatus
{
    const auto backup = BackupManifest(m_assetImportSettings.manifestPath);

    try
    {
        for (const auto& metadata : assetMetadata)
        {
            AddOrUpdateManifest(metadata);
        }
    }
    catch (const std::exception& e)
    {
        RestoreManifest(m_assetImportSettings.manifestPath, backup);
        return {false, fmt::format("AddOrUpdate failed: {}", e.what())};
    }

    if (ValidateManifest())
    {
        return {true, "AddOrUpdate succeeded"};
    }

    RestoreManifest(m_assetImportSettings.manifestPath, backup);
    return {false, "AddOrUpdate failed"};
}

auto NcConvertWrapper::Delete(const AssetMetadata& assetMetadata) const noexcept -> AssetImportStatus
{
    const auto backup = BackupManifest(m_assetImportSettings.manifestPath);

    try
    {
        DeleteFromManifest(assetMetadata);
    }
    catch (const std::exception& e)
    {
        RestoreManifest(m_assetImportSettings.manifestPath, backup);
        return {false, fmt::format("Delete failed: {}", e.what())};
    }

    if (ValidateManifest())
    {
        return {true, "Delete succeeded"};
    }

    RestoreManifest(m_assetImportSettings.manifestPath, backup);
    return {false, "Delete failed"};
}

auto NcConvertWrapper::Delete(std::span<const AssetMetadata> assetMetadata) const noexcept -> AssetImportStatus
{
    const auto backup = BackupManifest(m_assetImportSettings.manifestPath);

    try
    {
        for (const auto& metadata : assetMetadata)
        {
            DeleteFromManifest(metadata);
        }
    }
    catch (const std::exception& e)
    {
        RestoreManifest(m_assetImportSettings.manifestPath, backup);
        return {false, fmt::format("Delete failed: {}", e.what())};
    }

    if (ValidateManifest())
    {
        return {true, "Delete succeeded"};
    }

    RestoreManifest(m_assetImportSettings.manifestPath, backup);
    return {false, "Delete failed"};
}

auto NcConvertWrapper::Refresh() const noexcept -> AssetImportStatus
{
    // Import manifest implementation
    return {true, "Refresh succeeded"};
}

void NcConvertWrapper::AddOrUpdateManifest(const AssetMetadata& assetMetadata) const
{
    // Add or update manifest implementation
    (void)assetMetadata;
}

void NcConvertWrapper::DeleteFromManifest(const AssetMetadata& assetMetadata) const
{
    // Delete from manifest implementation
    (void)assetMetadata;
}

auto NcConvertWrapper::ValidateManifest() const -> bool
{
    // Validate manifest implementation
    return true;
}
} // namespace nc::asset