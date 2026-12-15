#include "EditorUI.h"
#include "ncengine/Events.h"
#include "ncengine/asset/NcAsset.h"
#include "ncengine/graphics/NcGraphics.h"
#include "ncengine/input/Input.h"
#include "ncengine/physics/NcPhysics.h"
#include "ncengine/scene/NcScene.h"
#include "ncengine/ui/ImGuiUtility.h"
#include "ncengine/window/Window.h"
#include "ui/editor/Editor.h"

// Helper for setting up initial window layout:
// Runs a block only the first time its seen by wrapping in an immediately
// invoked lambda and storing an arbitrary result in a local static.
#define RUN_ONCE(f)                                                                                                                                                                                                                            \
    {                                                                                                                                                                                                                                          \
        [[maybe_unused]] static auto _ = []() {                                                                                                                                                                                                \
            f;                                                                                                                                                                                                                                 \
            return true;                                                                                                                                                                                                                       \
        }();                                                                                                                                                                                                                                   \
    }

namespace
{
constexpr auto g_initialAssetWidth = 350.0f;
constexpr auto g_initialGraphWidth = 180.0f;
constexpr auto g_initialInspectorWidth = 240.0f;
constexpr auto g_pivotLeft = ImVec2{0.0f, 0.0f};
constexpr auto g_pivotRight = ImVec2{1.0f, 0.0f};
constexpr auto g_pivotCenter = ImVec2{0.5f, 0.0f};
constexpr auto g_toolbarFlags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBackground;

void WindowLayout(float width, ImVec2 horizontalPivot, float verticalPivot = 0.f)
{
    const auto windowDimensions = nc::window::GetDimensions();
    const auto screenExtent = nc::window::GetScreenExtent();
    const auto [xPadding, yPadding] = (windowDimensions - screenExtent) / 2.0f;
    const auto size = ImVec2{width, screenExtent.y / 2.0f};
    const auto pos = ImVec2{xPadding + screenExtent.x * horizontalPivot.x - width * horizontalPivot.x, verticalPivot + yPadding};
    ImGui::SetNextWindowSize(size, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(pos, ImGuiCond_FirstUseEver);
}

void WindowLayout(float width, float height, ImVec2 horizontalPivot, float verticalPivot = 0.f)
{
    const auto windowDimensions = nc::window::GetDimensions();
    const auto screenExtent = nc::window::GetScreenExtent();
    const auto [xPadding, yPadding] = (windowDimensions - screenExtent) / 2.0f;
    const auto size = ImVec2{width, height};
    const auto pos = ImVec2{xPadding + screenExtent.x * horizontalPivot.x - width * horizontalPivot.x, verticalPivot + yPadding};
    ImGui::SetNextWindowSize(size, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(pos, ImGuiCond_FirstUseEver);
}

void ToolbarLayout()
{
    const auto windowDimensions = nc::window::GetDimensions();
    const auto screenExtent = nc::window::GetScreenExtent();
    const auto [xPadding, yPadding] = (windowDimensions - screenExtent) / 2.0f;
    const auto pos = ImVec2{xPadding + screenExtent.x * g_pivotCenter.x, yPadding};
    ImGui::SetNextWindowPos(pos, ImGuiCond_FirstUseEver, g_pivotCenter);
}

// For runtime texture test
void LoadBlackTexture()
{
    std::vector<uint8_t> blackPixels;
    blackPixels.reserve(64);
    for (int i = 0; i < 16; ++i)
    {
        blackPixels.insert(blackPixels.end(), {0, 0, 0, 255});
    }

    nc::asset::LoadTextureFromRGBA("editor::black", blackPixels, 4, 4);
}
} // anonymous namespace

namespace nc::ui::editor
{
EditorUI::EditorUI(EditorContext& ctx)
    : m_sceneGraph{ctx},
      m_assetBrowser{ctx},
      m_createEntityDialog{ctx.world},
      m_newSceneDialog{ctx.modules.Get<NcScene>()},
      m_saveSceneDialog{ctx.world},
      m_loadSceneDialog{ctx.world, ctx.modules.Get<NcScene>()},
      m_postProcessDialog{},
      m_environmentDialog{}
{
    LoadBlackTexture();
}

void EditorUI::Draw(EditorContext& ctx)
{
    if (!m_runtimeTextureLoaded)
    {
        auto& ncGraphics = *ctx.modules.Get<NcGraphics>();
        auto blackTextureAsset = nc::asset::AcquireTextureAsset("editor::black");
        m_runtimeTextureTest = static_cast<ImTextureRef>(ncGraphics.GetTextureView(nc::TextureViewType::Asset, blackTextureAsset.index));
        m_runtimeTextureLoaded = true;
    }

    ctx.dimensions = ImVec2{window::GetDimensions()};
    DrawOverlays(ctx.dimensions);
    auto& ncAsset = *ctx.modules.Get<asset::NcAsset>();
    switch (ctx.openState = ProcessInput(ctx.hotkeys, ncAsset))
    {
    case OpenState::ClosePersisted: {
        return;
    }
    case OpenState::OpenPersisted: {
        break;
    }
    case OpenState::Opened: {
        break;
    }
    case OpenState::Closed: {
        m_sceneGraph.OnClose(ctx);
        return;
    }
    }

    DrawDialogs(ctx);
    RUN_ONCE(WindowLayout(g_initialGraphWidth, g_pivotLeft));
    Window("Scene Graph", ImGuiWindowFlags_MenuBar, [&]() {
        DrawMenu(ctx);
        m_sceneGraph.Draw(ctx, m_createEntityDialog);
    });

    RUN_ONCE(WindowLayout(g_initialAssetWidth, nc::window::GetScreenExtent().y / 2.0f * 0.55f, g_pivotLeft, nc::window::GetScreenExtent().y * 0.5f));
    Window("Asset Browser", ImGuiWindowFlags_MenuBar, [&]() { m_assetBrowser.Draw(ctx); });

    if (!ctx.selectedEntity.Valid())
    {
        return;
    }

    if (m_toolbar.IsOpen())
    {
        RUN_ONCE(ToolbarLayout());
        Window("Toolbar", g_toolbarFlags, [&]() { m_toolbar.DrawToolbar(ctx); });
    }

    m_toolbar.DrawGizmos(ctx);

    RUN_ONCE(WindowLayout(g_initialInspectorWidth, g_pivotRight));
    Window("Inspector", [&]() { m_inspector.Draw(ctx, m_createEntityDialog); });
}

auto EditorUI::ProcessInput(const EditorHotkeys& hotkeys, asset::NcAsset& ncAsset) -> OpenState
{
    auto state = OpenState::ClosePersisted;
    if (KeyDown(hotkeys.toggleEditor))
    {
        m_open = !m_open;
        state = m_open ? OpenState::Opened : OpenState::Closed;
    }
    else if (m_open)
    {
        state = OpenState::OpenPersisted;
    }

    if (!m_open)
        return state;

    if (KeyDown(hotkeys.openNewSceneDialog))
        m_newSceneDialog.Open();
    else if (KeyDown(hotkeys.openSaveSceneDialog))
        m_saveSceneDialog.Open(ncAsset.GetLoadedAssets(true));
    else if (KeyDown(hotkeys.openLoadSceneDialog))
        m_loadSceneDialog.Open();

    return state;
}

void EditorUI::DrawOverlays(const ImVec2& dimensions)
{
    if (m_fpsOverlay.IsOpen())
        m_fpsOverlay.Draw(dimensions);
}

void EditorUI::DrawDialogs(EditorContext& ctx)
{
    if (m_createEntityDialog.IsOpen())
        m_createEntityDialog.Draw(ctx.dimensions, ctx.selectedEntity);
    else if (m_newSceneDialog.IsOpen())
        m_newSceneDialog.Draw(ctx);
    else if (m_saveSceneDialog.IsOpen())
        m_saveSceneDialog.Draw(ctx.dimensions);
    else if (m_loadSceneDialog.IsOpen())
        m_loadSceneDialog.Draw(ctx);
    else if (m_postProcessDialog.IsOpen())
        m_postProcessDialog.Draw(ctx.dimensions);
    else if (m_environmentDialog.IsOpen())
        m_environmentDialog.Draw(ctx.dimensions);
}

void EditorUI::DrawMenu(EditorContext& ctx)
{
    if (ImGui::BeginMenuBar())
    {
        if (ImGui::BeginMenu("Scene"))
        {
            if (ImGui::MenuItem("New"))
                m_newSceneDialog.Open();
            if (ImGui::MenuItem("Save"))
                m_saveSceneDialog.Open(ctx.modules.Get<asset::NcAsset>()->GetLoadedAssets(true));
            if (ImGui::MenuItem("Load"))
                m_loadSceneDialog.Open();

            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Modules"))
        {
            if (ImGui::BeginMenu("NcPhysics"))
            {
                auto ncPhysics = ctx.modules.Get<NcPhysics>();
                auto enabled = ncPhysics->IsUpdateEnabled();
                if (ui::Checkbox(enabled, "enableUpdate"))
                {
                    ncPhysics->EnableUpdate(enabled);
                }

                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("NcGraphics"))
            {
                ImGui::Image(m_runtimeTextureTest, ImVec2{5, 5});
                if (ImGui::MenuItem("Post Process FX"))
                {
                    m_postProcessDialog.Open(ctx.modules.Get<NcGraphics>(), ctx.modules.Get<asset::NcAsset>());
                }
                if (ImGui::MenuItem("Environment Properties"))
                {
                    m_environmentDialog.Open(ctx.modules.Get<NcGraphics>(), ctx.modules.Get<asset::NcAsset>());
                }

                ImGui::EndMenu();
            }

            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Debug"))
        {
            ImGui::Text("Display Options");
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::Spacing();

            if (ImGui::MenuItem("FPS Overlay"))
                m_fpsOverlay.ToggleOpen();

            ImGui::Spacing();
            ImGui::Spacing();
            ImGui::Text("Static Entity Options");
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::Spacing();

            if (ImGui::MenuItem("Rebuild"))
                ctx.events->rebuildStatics.Emit();

            ui::Checkbox(ctx.rebuildStaticsOnTransformWrite, "Rebuild On Transform Update");

            ImGui::EndMenu();
        }

        ImGui::EndMenuBar();
    }
}
} // namespace nc::ui::editor
