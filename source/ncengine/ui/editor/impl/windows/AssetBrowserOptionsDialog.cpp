#include "AssetBrowserOptionsDialog.h"

#include "imfilebrowser/imfilebrowser.h"

namespace nc::ui::editor
{

void AssetBrowserOptionsDialog::Draw(const EditorContext& ctx)
{
    if (!m_configRepositoryInitialized)
    {
        InitializeConfigRepository(ctx.config);
        m_assetBrowserOptions = m_configRepository->GetOptions();
    }

    if (m_fileBrowser.HasSelected())
    {
        ReadPathFromFileBrowser(m_assetBrowserOptions);
    }

    if (m_directoryBrowser.HasSelected())
    {
        ReadPathFromDirectoryBrowser(m_assetBrowserOptions);
    }

    DrawPopup("Asset Import Options", ctx.dimensions, [&]() {
        ImGui::TextWrapped("NC Convert");
        ImGui::Separator();
        nc::ui::InputText(m_assetBrowserOptions.ncConvertPath, "NC Convert Path");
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
        nc::ui::InputText(m_assetBrowserOptions.manifestPath, "Manifest Path");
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
        nc::ui::InputText(m_assetBrowserOptions.codeGenerationNamespace, "Namespace");

        nc::ui::InputText(m_assetBrowserOptions.codeGenerationOutputDirectory, "Output Directory");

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
        nc::ui::InputText(m_assetBrowserOptions.rawAssetBaseDirectory, "Base Directory");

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
            m_saveResult = Save(m_assetBrowserOptions);
        }

        if (m_saveResult.has_value() && !m_saveResult->success)
        {
            if (!m_saveResult->success)
            {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4{1.0f, 0.0f, 0.0f, 1.0f});
                ImGui::TextWrapped("Failed to save asset browser options: %s", m_saveResult->message.c_str());
                ImGui::PopStyleColor();
                return;
            }
            ImGui::TextWrapped("Asset browser options saved successfully.");
        }
    });
}

void AssetBrowserOptionsDialog::ReadPathFromFileBrowser(AssetBrowserOptions& options)
{
    switch (m_currentAssetBrowserType)
    {
    case AssetBrowserType::NcConvertPath:
        options.ncConvertPath = m_fileBrowser.GetSelected().string();
        break;
    case AssetBrowserType::ManifestPath:
        options.manifestPath = m_fileBrowser.GetSelected().string();
        break;
    default:
        break;
    }
}

void AssetBrowserOptionsDialog::ReadPathFromDirectoryBrowser(AssetBrowserOptions& options)
{
    switch (m_currentAssetBrowserType)
    {
    case AssetBrowserType::CodeGenerationOutputDirectory:
        options.codeGenerationOutputDirectory = m_directoryBrowser.GetSelected().string();
        break;
    case AssetBrowserType::RawAssetBaseDirectory:
        options.rawAssetBaseDirectory = m_directoryBrowser.GetSelected().string();
        break;
    default:
        break;
    }
}

void AssetBrowserOptionsDialog::InitializeConfigRepository(const nc::config::Config& config)
{
    m_configRepository = std::make_unique<AssetBrowserOptionsConfigRepository>(config);
    m_configRepository->Load();
    m_configRepositoryInitialized = true;
}
} // namespace nc::ui::editor