#include "AssetBrowser.h"

namespace nc::ui::editor
{
AssetBrowser::AssetBrowser(EditorContext&)
    : m_assetFileBrowser{ImGui::FileBrowser{ImGuiFileBrowserFlags_ConfirmOnEnter | ImGuiFileBrowserFlags_CloseOnEsc, std::filesystem::current_path()}}
{
}

void AssetBrowser::Draw(EditorContext& ctx)
{
    DrawToolbar(ctx);
    ChildWindow("Asset Browser", [&]() { ImGui::Text("Test"); });
    if (m_optionsDialog.IsOpen())
    {
        m_optionsDialog.Draw(ctx);
    }
}

void AssetBrowser::DrawToolbar(EditorContext&)
{
    if (ImGui::BeginMenuBar())
    {
        if (ImGui::BeginMenu("Import"))
        {
            if (ImGui::MenuItem("Audio Clip"))
            {
                m_assetFileBrowser.SetTypeFilters({".wav"});
                m_assetFileBrowser.SetTitle("Choose an Audio Clip");
                m_assetFileBrowser.Open();
            }
            if (ImGui::MenuItem("Mesh Collider"))
            {
                m_assetFileBrowser.SetTypeFilters({".obj", ".fbx"});
                m_assetFileBrowser.SetTitle("Choose a Mesh Collider");
                m_assetFileBrowser.Open();
            }
            if (ImGui::MenuItem("Cube Map"))
            {
                m_assetFileBrowser.SetTypeFilters({".png", ".bmp", ".jpg"});
                m_assetFileBrowser.SetTitle("Choose a Cube Map");
                m_assetFileBrowser.Open();
            }
            if (ImGui::MenuItem("Convex Hull"))
            {
                m_assetFileBrowser.SetTypeFilters({".obj", ".fbx"});
                m_assetFileBrowser.SetTitle("Choose a Convex Hull");
                m_assetFileBrowser.Open();
            }
            if (ImGui::MenuItem("Mesh"))
            {
                m_assetFileBrowser.SetTypeFilters({".obj", ".fbx"});
                m_assetFileBrowser.SetTitle("Choose a Mesh");
                m_assetFileBrowser.Open();

                // m_converter.UpsertManifest(nc::asset::AssetType::Mesh,
            }
            if (ImGui::MenuItem("Image (SRGB)"))
            {
                m_assetFileBrowser.SetTypeFilters({".png", ".bmp", ".jpg"});
                m_assetFileBrowser.SetTitle("Choose an Image (SRGB)");
                m_assetFileBrowser.Open();
            }
            if (ImGui::MenuItem("Image (Normal)"))
            {
                m_assetFileBrowser.SetTypeFilters({".png", ".bmp", ".jpg"});
                m_assetFileBrowser.SetTitle("Choose an Image (Normal)");
                m_assetFileBrowser.Open();
            }
            if (ImGui::MenuItem("Skeletal Animation"))
            {
                m_assetFileBrowser.SetTypeFilters({".fbx"});
                m_assetFileBrowser.SetTitle("Choose an Animation");
                m_assetFileBrowser.Open();
            }
            ImGui::EndMenu();
        }

        m_assetFileBrowser.Display();

        if (ImGui::MenuItem("Refresh"))
        {
        }

        if (ImGui::BeginMenu("Options"))
        {
            m_optionsDialog.Open();
            ImGui::EndMenu();
        }
    }
    ImGui::EndMenuBar();
}
} // namespace nc::ui::editor