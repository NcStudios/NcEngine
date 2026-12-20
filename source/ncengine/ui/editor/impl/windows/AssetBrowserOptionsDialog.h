#pragma once

#include "dialogs/ModalDialog.h"
#include "ui/editor/Editor.h"

#include "imfilebrowser/imfilebrowser.h"

namespace nc::ui::editor
{
enum class AssetBrowserType : uint8_t
{
    None,
    NcConvertPath,
    ManifestPath,
    CodeGenerationNamespace,
    CodeGenerationOutputDirectory,
    RawAssetBaseDirectory
};

class AssetBrowserOptionsDialog : public ModalDialog
{
        static constexpr auto DialogSize = Vector2{650.0f, 380.0f};

    public:
        explicit AssetBrowserOptionsDialog() noexcept
            : ModalDialog{DialogSize},
              m_fileBrowser{ImGuiFileBrowserFlags_ConfirmOnEnter | ImGuiFileBrowserFlags_CloseOnEsc, std::filesystem::current_path()},
              m_directoryBrowser{ImGuiFileBrowserFlags_ConfirmOnEnter | ImGuiFileBrowserFlags_CloseOnEsc | ImGuiFileBrowserFlags_SelectDirectory |
                                     ImGuiFileBrowserFlags_HideRegularFiles,
                                 std::filesystem::current_path()},
              m_currentAssetBrowserType{AssetBrowserType::None},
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
        void ReadPathFromFileBrowser();
        void ReadPathFromDirectoryBrowser();

    private:
        ImGui::FileBrowser m_fileBrowser;
        ImGui::FileBrowser m_directoryBrowser;
        AssetBrowserType m_currentAssetBrowserType;
        std::string m_ncConvertPath;
        std::string m_manifestPath;
        std::string m_codeGenerationNamespace;
        std::string m_codeGenerationOutputDirectory;
        std::string m_rawAssetBaseDirectory;
        bool m_loaded;
};
} // namespace nc::ui::editor