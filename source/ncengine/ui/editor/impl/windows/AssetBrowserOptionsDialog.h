#pragma once

#include "AssetBrowserOptionsConfigRepository.h"
#include "dialogs/ModalDialog.h"
#include "ui/editor/Editor.h"
#include "ui/editor/EditorStatusCode.h"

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
              m_configRepository{},
              m_configRepositoryInitialized{false},
              m_saveResult{std::nullopt}
        {
        }

        void Open()
        {
            OpenPopup();
        }

        auto GetOptions() const noexcept -> const AssetBrowserOptions&
        {
            return m_configRepository->GetOptions();
        }

        void Draw(const EditorContext& ctx);

    private:
        auto Save(const AssetBrowserOptions& options) -> EditorStatusCode
        {
            return m_configRepository->Save(options);
        }

        void ReadPathFromFileBrowser(AssetBrowserOptions& options);
        void ReadPathFromDirectoryBrowser(AssetBrowserOptions& options);

        void InitializeConfigRepository(const nc::config::Config& config);
        ImGui::FileBrowser m_fileBrowser;
        ImGui::FileBrowser m_directoryBrowser;
        AssetBrowserType m_currentAssetBrowserType;
        std::unique_ptr<AssetBrowserOptionsConfigRepository> m_configRepository;
        AssetBrowserOptions m_assetBrowserOptions;
        bool m_configRepositoryInitialized;
        std::optional<EditorStatusCode> m_saveResult;
};
} // namespace nc::ui::editor