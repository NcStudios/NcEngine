#pragma once

#include "ncengine/config/Config.h"
#include "ui/editor/EditorStatusCode.h"
#include <string>

namespace nc::ui::editor
{
struct AssetBrowserOptions
{
        std::string ncConvertPath = std::string{};
        std::string manifestPath = std::string{};
        std::string codeGenerationNamespace = std::string{};
        std::string codeGenerationOutputDirectory = std::string{};
        std::string rawAssetBaseDirectory = std::string{};
};

class AssetBrowserOptionsConfigRepository
{
    public:
        AssetBrowserOptionsConfigRepository(const nc::config::Config& config)
            : m_config(config)
        {
        }

        auto GetOptions() const noexcept -> const AssetBrowserOptions&
        {
            return m_options;
        }

        void Load() noexcept;
        auto Save(const AssetBrowserOptions& options) -> EditorStatusCode;

    private:
        AssetBrowserOptions m_options;
        const nc::config::Config& m_config;

        auto IsValid(const AssetBrowserOptions& options) const noexcept -> EditorStatusCode;
};
} // namespace nc::ui::editor