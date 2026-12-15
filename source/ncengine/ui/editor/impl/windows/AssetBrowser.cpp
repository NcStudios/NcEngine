#include "AssetBrowser.h"

namespace nc::ui::editor
{
AssetBrowser::AssetBrowser(EditorContext&)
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
            }
            if (ImGui::MenuItem("Mesh Collider"))
            {
            }
            if (ImGui::MenuItem("Cube Map"))
            {
            }
            if (ImGui::MenuItem("Convex Hull"))
            {
            }
            if (ImGui::MenuItem("Mesh"))
            {
            }
            if (ImGui::MenuItem("Texture"))
            {
            }
            if (ImGui::MenuItem("Skeletal Animation"))
            {
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Refresh"))
        {
            ImGui::EndMenu();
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