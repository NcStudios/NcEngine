#include "AssetBrowserOptionsDialog.h"
#include "ncengine/config/Config.h"

#include "imfilebrowser/imfilebrowser.h"

namespace nc::ui::editor
{
void AssetBrowserOptionsDialog::Save(const EditorContext& ctx)
{
    const auto& config = ctx.config;
    auto assetBrowserConfigOptions = config;
    assetBrowserConfigOptions.assetSettings.ncConvertPath = m_ncConvertPath;
    assetBrowserConfigOptions.assetSettings.manifestPath = m_manifestPath;
    assetBrowserConfigOptions.assetSettings.codeGenerationNamespace = m_codeGenerationNamespace;
    assetBrowserConfigOptions.assetSettings.codeGenerationOutputPath = m_codeGenerationOutputDirectory;
    assetBrowserConfigOptions.assetSettings.rawAssetsBasePath = m_rawAssetBaseDirectory;

    nc::config::Save(config.configPath, assetBrowserConfigOptions);
}

void AssetBrowserOptionsDialog::Load(const EditorContext& ctx)
{
    if (m_loaded)
    {
        return;
    }

    m_loaded = true;

    const auto& config = ctx.config;
    auto assetBrowserConfigOptions = config;
    m_ncConvertPath = assetBrowserConfigOptions.assetSettings.ncConvertPath;
    m_manifestPath = assetBrowserConfigOptions.assetSettings.manifestPath;
    m_codeGenerationNamespace = assetBrowserConfigOptions.assetSettings.codeGenerationNamespace;
    m_codeGenerationOutputDirectory = assetBrowserConfigOptions.assetSettings.codeGenerationOutputPath;
    m_rawAssetBaseDirectory = assetBrowserConfigOptions.assetSettings.rawAssetsBasePath;
}

void AssetBrowserOptionsDialog::Draw(const EditorContext& ctx)
{
    Load(ctx);

    if (m_fileBrowser.HasSelected())
    {
        ReadPathFromFileBrowser();
    }

    if (m_directoryBrowser.HasSelected())
    {
        ReadPathFromDirectoryBrowser();
    }

    DrawPopup("Asset Import Options", ctx.dimensions, [&]() {
        ImGui::TextWrapped("NC Convert");
        ImGui::Separator();
        nc::ui::InputText(m_ncConvertPath, "NC Convert Path");
        ImGui::SameLine();

        ImGui::PushID("nc-convert");
        if (ImGui::Button("Browse...", ImVec2{75, 23}))
        {
            m_currentAssetBrowserType = AssetBrowserType::NcConvertPath;
            m_fileBrowser.SetTypeFilters({".exe"});
            m_fileBrowser.SetTitle("Select nc-convert.exe");
            m_fileBrowser.Open();
        }
        ImGui::PopID();
        ImGui::Spacing();

        ImGui::TextWrapped("Manifest");
        ImGui::Separator();
        nc::ui::InputText(m_manifestPath, "Manifest Path");
        ImGui::SameLine();

        ImGui::PushID("manifest");
        if (ImGui::Button("Browse...", ImVec2{75, 23}))
        {
            m_currentAssetBrowserType = AssetBrowserType::ManifestPath;
            m_fileBrowser.SetTypeFilters({".json"});
            m_fileBrowser.SetTitle("Select Manifest Path");
            m_fileBrowser.Open();
        }
        ImGui::PopID();
        ImGui::Spacing();

        ImGui::TextWrapped("Code Generation");
        ImGui::Separator();
        nc::ui::InputText(m_codeGenerationNamespace, "Namespace");

        nc::ui::InputText(m_codeGenerationOutputDirectory, "Output Directory");

        ImGui::PushID("codeGen");
        ImGui::SameLine();
        if (ImGui::Button("Browse...", ImVec2{75, 23}))
        {
            m_currentAssetBrowserType = AssetBrowserType::CodeGenerationOutputDirectory;
            m_directoryBrowser.SetTitle("Select Code Generation Output Directory");
            m_directoryBrowser.Open();
        }
        ImGui::PopID();
        ImGui::Spacing();

        ImGui::TextWrapped("Raw Assets");
        ImGui::Separator();
        nc::ui::InputText(m_rawAssetBaseDirectory, "Base Directory");

        ImGui::PushID("rawAsset");
        ImGui::SameLine();
        if (ImGui::Button("Browse...", ImVec2{75, 23}))
        {
            m_currentAssetBrowserType = AssetBrowserType::RawAssetBaseDirectory;
            m_directoryBrowser.SetTitle("Select Raw Asset Base Directory");
            m_directoryBrowser.Open();
        }
        ImGui::PopID();
        ImGui::Spacing();

        m_directoryBrowser.Display();
        m_fileBrowser.Display();

        ImGui::Spacing();
        ImGui::Spacing();

        if (ImGui::Button("Save"))
        {
            Save(ctx);
        }
    });
}

void AssetBrowserOptionsDialog::ReadPathFromFileBrowser()
{
    switch (m_currentAssetBrowserType)
    {
    case AssetBrowserType::NcConvertPath:
        m_ncConvertPath = m_fileBrowser.GetSelected().string();
        break;
    case AssetBrowserType::ManifestPath:
        m_manifestPath = m_fileBrowser.GetSelected().string();
        break;
    default:
        break;
    }
}

void AssetBrowserOptionsDialog::ReadPathFromDirectoryBrowser()
{
    switch (m_currentAssetBrowserType)
    {
    case AssetBrowserType::CodeGenerationOutputDirectory:
        m_codeGenerationOutputDirectory = m_directoryBrowser.GetSelected().string();
        break;
    case AssetBrowserType::RawAssetBaseDirectory:
        m_rawAssetBaseDirectory = m_directoryBrowser.GetSelected().string();
        break;
    default:
        break;
    }
}
} // namespace nc::ui::editor