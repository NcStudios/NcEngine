#include "AssetBrowserOptionsConfigRepository.h"
#include "fmt/format.h"

namespace nc::ui::editor
{
void AssetBrowserOptionsConfigRepository::Load() noexcept
{
    auto assetBrowserConfigOptions = m_config;
    m_options.ncConvertPath = assetBrowserConfigOptions.assetSettings.ncConvertPath;
    m_options.manifestPath = assetBrowserConfigOptions.assetSettings.manifestPath;
    m_options.codeGenerationNamespace = assetBrowserConfigOptions.assetSettings.codeGenerationNamespace;
    m_options.codeGenerationOutputDirectory = assetBrowserConfigOptions.assetSettings.codeGenerationOutputPath;
    m_options.rawAssetBaseDirectory = assetBrowserConfigOptions.assetSettings.rawAssetsBasePath;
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
    configCopy.assetSettings.ncConvertPath = m_options.ncConvertPath;
    configCopy.assetSettings.manifestPath = m_options.manifestPath;
    configCopy.assetSettings.codeGenerationNamespace = m_options.codeGenerationNamespace;
    configCopy.assetSettings.codeGenerationOutputPath = m_options.codeGenerationOutputDirectory;
    configCopy.assetSettings.rawAssetsBasePath = m_options.rawAssetBaseDirectory;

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
                     !options.codeGenerationOutputDirectory.empty() && !options.rawAssetBaseDirectory.empty();
    if (!status.success)
    {
        status.message = std::string{"One or more required fields are empty."};
    }
    return status;
}
} // namespace nc::ui::editor