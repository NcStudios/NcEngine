#include "AssetBrowser.h"

#include <iostream>

namespace nc::ui::editor
{
AssetBrowser::AssetBrowser(EditorContext&)
    : m_assetFileBrowser{ImGui::FileBrowser{ImGuiFileBrowserFlags_ConfirmOnEnter | ImGuiFileBrowserFlags_CloseOnEsc, std::filesystem::current_path()}},
      m_currentAsset{},
      m_isImportingAsset{false}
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

    if (m_currentAsset.has_value())
    {
        m_isImportingAsset = true;
    }

    if (m_isImportingAsset)
    {
        ImportAsset();
        m_isImportingAsset = false;
        m_currentAsset.reset();
        m_assetFileBrowser.ClearSelected();
    }
}

void AssetBrowser::DrawToolbar(EditorContext&)
{
    if (ImGui::BeginMenuBar())
    {
        auto selectedAssetType = nc::asset::AssetType::AudioClip;
        auto isSelectedAssetTextureSrgb = false;

        if (ImGui::BeginMenu("Import"))
        {
            if (ImGui::MenuItem("Audio Clip"))
            {
                selectedAssetType = nc::asset::AssetType::AudioClip;
                m_assetFileBrowser.SetTypeFilters({".wav"});
                m_assetFileBrowser.SetTitle("Choose an Audio Clip");
                m_assetFileBrowser.Open();
            }
            if (ImGui::MenuItem("Mesh Collider"))
            {
                selectedAssetType = nc::asset::AssetType::MeshCollider;
                m_assetFileBrowser.SetTypeFilters({".obj", ".fbx"});
                m_assetFileBrowser.SetTitle("Choose a Mesh Collider");
                m_assetFileBrowser.Open();
            }
            if (ImGui::MenuItem("Cube Map"))
            {
                selectedAssetType = nc::asset::AssetType::CubeMap;
                m_assetFileBrowser.SetTypeFilters({".png", ".bmp", ".jpg"});
                m_assetFileBrowser.SetTitle("Choose a Cube Map");
                m_assetFileBrowser.Open();
            }
            if (ImGui::MenuItem("Convex Hull"))
            {
                selectedAssetType = nc::asset::AssetType::ConvexHull;
                m_assetFileBrowser.SetTypeFilters({".obj", ".fbx"});
                m_assetFileBrowser.SetTitle("Choose a Convex Hull");
                m_assetFileBrowser.Open();
            }
            if (ImGui::MenuItem("Mesh"))
            {
                selectedAssetType = nc::asset::AssetType::Mesh;
                m_assetFileBrowser.SetTypeFilters({".obj", ".fbx"});
                m_assetFileBrowser.SetTitle("Choose a Mesh");
                m_assetFileBrowser.Open();
            }
            if (ImGui::MenuItem("Image (SRGB)"))
            {
                selectedAssetType = nc::asset::AssetType::Texture;
                isSelectedAssetTextureSrgb = true;
                m_assetFileBrowser.SetTypeFilters({".png", ".bmp", ".jpg"});
                m_assetFileBrowser.SetTitle("Choose an Image (SRGB)");
                m_assetFileBrowser.Open();
            }
            if (ImGui::MenuItem("Image (Normal)"))
            {
                selectedAssetType = nc::asset::AssetType::Texture;
                isSelectedAssetTextureSrgb = false;
                m_assetFileBrowser.SetTypeFilters({".png", ".bmp", ".jpg"});
                m_assetFileBrowser.SetTitle("Choose an Image (Normal)");
                m_assetFileBrowser.Open();
            }
            if (ImGui::MenuItem("Skeletal Animation"))
            {
                selectedAssetType = nc::asset::AssetType::SkeletalAnimation;
                m_assetFileBrowser.SetTypeFilters({".fbx"});
                m_assetFileBrowser.SetTitle("Choose an Animation");
                m_assetFileBrowser.Open();
            }
            ImGui::EndMenu();
        }

        m_assetFileBrowser.Display();

        if (m_assetFileBrowser.HasSelected())
        {
            m_currentAsset = CurrentAsset{selectedAssetType, m_assetFileBrowser.GetSelected(), isSelectedAssetTextureSrgb};
        }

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

void AssetBrowser::ImportAsset()
{
    ImGui::Text("Importing asset: %s", m_currentAsset->path.string().c_str());
    std::cout << "Importing asset: " << m_currentAsset->path.string() << std::endl;

    // m_converter = std::make_unique<ConvertWrapper>();

    // m_converter.UpsertManifest(m_currentAsset->type, m_currentAsset->path, m_currentAsset->isTextureSrgb);

    // if (!m_converter.ValidateManifest(m_currentAsset->type, m_currentAsset->path))
}
} // namespace nc::ui::editor