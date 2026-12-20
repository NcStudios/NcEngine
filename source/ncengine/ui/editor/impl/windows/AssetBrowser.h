#pragma once

#include "AssetBrowserOptionsDialog.h"
#include "imfilebrowser/imfilebrowser.h"
#include "ui/editor/Editor.h"

namespace nc::ui::editor
{
class AssetBrowser
{
    public:
        explicit AssetBrowser(EditorContext& ctx);
        void Draw(EditorContext& ctx);
        void DrawToolbar(EditorContext& ctx);

    private:
        AssetBrowserOptionsDialog m_optionsDialog;
        ImGui::FileBrowser m_assetFileBrowser;
};
} // namespace nc::ui::editor