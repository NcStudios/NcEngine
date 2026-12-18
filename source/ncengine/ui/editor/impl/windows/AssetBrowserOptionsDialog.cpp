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

    if (m_ncConvertFileBrowser.HasSelected())
    {
        m_ncConvertPath = m_ncConvertFileBrowser.GetSelected().string();
    }

    if (m_manifestFileBrowser.HasSelected())
    {
        m_manifestPath = m_manifestFileBrowser.GetSelected().string();
    }

    if (m_codeGenerationOutputDirectoryFileBrowser.HasSelected())
    {
        m_codeGenerationOutputDirectory = m_codeGenerationOutputDirectoryFileBrowser.GetSelected().string();
    }

    if (m_rawAssetBaseDirectoryFileBrowser.HasSelected())
    {
        m_rawAssetBaseDirectory = m_rawAssetBaseDirectoryFileBrowser.GetSelected().string();
    }

    DrawPopup("Asset Import Options", ctx.dimensions, [&]() {
        ImGui::TextWrapped("NC Convert");
        ImGui::Separator();
        nc::ui::InputText(m_ncConvertPath, "NC Convert Path");
        ImGui::SameLine();

        ImGui::PushID("nc-convert");
        if (ImGui::Button("Browse...", ImVec2{75, 23}))
        {
            m_ncConvertFileBrowser.Open();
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
            m_manifestFileBrowser.Open();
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
            m_codeGenerationOutputDirectoryFileBrowser.Open();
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
            m_rawAssetBaseDirectoryFileBrowser.Open();
        }
        ImGui::PopID();
        ImGui::Spacing();

        m_manifestFileBrowser.Display();
        m_codeGenerationOutputDirectoryFileBrowser.Display();
        m_rawAssetBaseDirectoryFileBrowser.Display();

        ImGui::Spacing();
        ImGui::Spacing();

        if (ImGui::Button("Save"))
        {
            Save(ctx);
        }
    });
}
} // namespace nc::ui::editor