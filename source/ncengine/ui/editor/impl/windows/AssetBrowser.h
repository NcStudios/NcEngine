#pragma once

#include "AssetBrowserOptionsDialog.h"
#include "imfilebrowser/imfilebrowser.h"
#include "ui/editor/Editor.h"

namespace nc::ui::editor
{
struct CurrentAsset
{
        nc::asset::AssetType type;
        std::filesystem::path path;
        bool isTextureSrgb;
};

class AssetBrowser
{
    public:
        explicit AssetBrowser(EditorContext& ctx);
        void Draw(EditorContext& ctx);

    private:
        void DrawToolbar(EditorContext& ctx);
        void ImportAsset();

        AssetBrowserOptionsDialog m_optionsDialog;
        ImGui::FileBrowser m_assetFileBrowser;
        std::optional<CurrentAsset> m_currentAsset;
        bool m_isImportingAsset;
};
} // namespace nc::ui::editor