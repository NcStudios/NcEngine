#include "AssetBrowserOptionsDialog.h"
#include "imfilebrowser/imfilebrowser.h"

namespace nc::ui::editor
{
void AssetBrowserOptionsDialog::Draw(const EditorContext& ctx)
{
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
    });
}
} // namespace nc::ui::editor