#include "AssetBrowserOptionsConfigRepository.h"
#include "fmt/format.h"

namespace nc::ui::editor
{
void AssetBrowserOptionsConfigRepository::Load() noexcept
{
    auto assetBrowserConfigOptions = m_config;
    m_options.ncConvertPath = assetBrowserConfigOptions.assetImportSettings.ncConvertPath;
    m_options.manifestPath = assetBrowserConfigOptions.assetImportSettings.manifestPath;
    m_options.codeGenerationNamespace = assetBrowserConfigOptions.assetImportSettings.codeGenerationNamespace;
    m_options.codeGenerationOutputPath = assetBrowserConfigOptions.assetImportSettings.codeGenerationOutputPath;
    m_options.rawAssetBasePath = assetBrowserConfigOptions.assetImportSettings.rawAssetsBasePath;
}

auto AssetBrowserOptionsConfigRepository::Save(const AssetBrowserOptions& options) -> EditorStatusCode
{
    const auto result = IsValid(options);
    if (!result.success)
    {
        return result;
    }

    m_options = options;

    auto configCopy = m_config;
    configCopy.assetImportSettings.ncConvertPath = m_options.ncConvertPath;
    configCopy.assetImportSettings.manifestPath = m_options.manifestPath;
    configCopy.assetImportSettings.codeGenerationNamespace = m_options.codeGenerationNamespace;
    configCopy.assetImportSettings.codeGenerationOutputPath = m_options.codeGenerationOutputPath;
    configCopy.assetImportSettings.rawAssetsBasePath = m_options.rawAssetBasePath;

    try
    {
        nc::config::Save(m_config.configPath, configCopy);
        return EditorStatusCode{true, std::string{}};
    }
    catch (const std::exception& e)
    {
        return EditorStatusCode{false, fmt::format("Failed to save asset browser options: {}", e.what())};
    }
}

auto AssetBrowserOptionsConfigRepository::IsValid(const AssetBrowserOptions& options) const noexcept -> EditorStatusCode
{
    EditorStatusCode status;
    status.success = !options.ncConvertPath.empty() && !options.manifestPath.empty() && !options.codeGenerationNamespace.empty() &&
                     !options.codeGenerationOutputPath.empty() && !options.rawAssetBasePath.empty();
    if (!status.success)
    {
        status.message = std::string{"One or more required fields are empty."};
    }
    return status;
}
} // namespace nc::ui::editor