#pragma once

#include "dialogs/ModalDialog.h"
#include "ui/editor/Editor.h"

#include "imfilebrowser/imfilebrowser.h"

namespace
{
auto CreateExeFileBrowser(std::string title) -> ImGui::FileBrowser
{
    auto fileBrowser = ImGui::FileBrowser{ImGuiFileBrowserFlags_ConfirmOnEnter | ImGuiFileBrowserFlags_CloseOnEsc, std::filesystem::current_path()};
    fileBrowser.SetTitle(title);
    fileBrowser.SetTypeFilters({".exe"});
    return fileBrowser;
}

auto CreateJsonFileBrowser(std::string title) -> ImGui::FileBrowser
{
    auto fileBrowser = ImGui::FileBrowser{ImGuiFileBrowserFlags_ConfirmOnEnter | ImGuiFileBrowserFlags_CloseOnEsc, std::filesystem::current_path()};
    fileBrowser.SetTitle(title);
    fileBrowser.SetTypeFilters({".json"});
    return fileBrowser;
}

auto CreateDirectoryBrowser(std::string title) -> ImGui::FileBrowser
{
    auto fileBrowser = ImGui::FileBrowser{ImGuiFileBrowserFlags_ConfirmOnEnter | ImGuiFileBrowserFlags_CloseOnEsc | ImGuiFileBrowserFlags_SelectDirectory |
                                              ImGuiFileBrowserFlags_HideRegularFiles,
                                          std::filesystem::current_path()};
    fileBrowser.SetTitle(title);
    return fileBrowser;
}
} // namespace

namespace nc::ui::editor
{
class AssetBrowserOptionsDialog : public ModalDialog
{
        static constexpr auto DialogSize = Vector2{650.0f, 380.0f};

    public:
        explicit AssetBrowserOptionsDialog() noexcept
            : ModalDialog{DialogSize},
              m_ncConvertFileBrowser{CreateExeFileBrowser("Select nc-convert.exe")},
              m_manifestFileBrowser{CreateJsonFileBrowser("Select the Asset Manifest")},
              m_codeGenerationOutputDirectoryFileBrowser{CreateDirectoryBrowser("Select the Code Generator Output Directory")},
              m_rawAssetBaseDirectoryFileBrowser{CreateDirectoryBrowser("Select the Raw Asset Base Directory")},
              m_loaded{false}
        {
        }

        void Open()
        {
            OpenPopup();
        }

        void Save(const EditorContext& ctx);
        void Load(const EditorContext& ctx);
        void Draw(const EditorContext& ctx);

    private:
        ImGui::FileBrowser m_ncConvertFileBrowser;
        ImGui::FileBrowser m_manifestFileBrowser;
        ImGui::FileBrowser m_codeGenerationOutputDirectoryFileBrowser;
        ImGui::FileBrowser m_rawAssetBaseDirectoryFileBrowser;
        std::string m_ncConvertPath;
        std::string m_manifestPath;
        std::string m_codeGenerationNamespace;
        std::string m_codeGenerationOutputDirectory;
        std::string m_rawAssetBaseDirectory;
        bool m_loaded;
};
} // namespace nc::ui::editor