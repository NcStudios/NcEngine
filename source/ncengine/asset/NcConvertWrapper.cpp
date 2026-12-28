#include "NcConvertWrapper.h"

#include "ncasset/Manifest.h"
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
    auto manifest = nc::asset::Manifest{m_assetImportSettings.manifestPath};

    try
    {
        manifest.AddOrUpdateTarget(assetMetadata.path, assetMetadata.targetOptions);
        manifest.Save(m_assetImportSettings.manifestPath);
    }
    catch (const std::exception& e)
    {
        return {false, fmt::format("AddOrUpdate failed: {}", e.what())};
    }

    return {true, "AddOrUpdate succeeded"};
}

auto NcConvertWrapper::AddOrUpdate(std::span<const AssetMetadata> assetMetadata) const noexcept -> AssetImportStatus
{
    auto manifest = nc::asset::Manifest{m_assetImportSettings.manifestPath};

    try
    {
        for (const auto& metadata : assetMetadata)
        {
            manifest.AddOrUpdateTarget(metadata.path, metadata.targetOptions);
        }
        manifest.Save(m_assetImportSettings.manifestPath);
    }
    catch (const std::exception& e)
    {
        return {false, fmt::format("AddOrUpdate failed: {}", e.what())};
    }

    return {true, "AddOrUpdate succeeded"};
}

auto NcConvertWrapper::Delete(const AssetMetadata& assetMetadata) const noexcept -> AssetImportStatus
{
    auto manifest = nc::asset::Manifest{m_assetImportSettings.manifestPath};

    try
    {
        manifest.DeleteTarget(assetMetadata.path, assetMetadata.targetOptions);
        manifest.Save(m_assetImportSettings.manifestPath);
    }
    catch (const std::exception& e)
    {
        return {false, fmt::format("Delete failed: {}", e.what())};
    }

    return {true, "Delete succeeded"};
}

auto NcConvertWrapper::Delete(std::span<const AssetMetadata> assetMetadata) const noexcept -> AssetImportStatus
{
    auto manifest = nc::asset::Manifest{m_assetImportSettings.manifestPath};

    try
    {
        for (const auto& metadata : assetMetadata)
        {
            manifest.DeleteTarget(metadata.path, metadata.targetOptions);
        }
        manifest.Save(m_assetImportSettings.manifestPath);
    }
    catch (const std::exception& e)
    {
        return {false, fmt::format("Delete failed: {}", e.what())};
    }

    return {true, "Delete succeeded"};
}

auto NcConvertWrapper::Refresh() const noexcept -> AssetImportStatus
{
    // Import manifest implementation
    return {true, "Refresh succeeded"};
}
} // namespace nc::asset