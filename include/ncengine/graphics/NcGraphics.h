/**
 * @file NcGraphics.h
 * @copyright Jaremie Romer and McCallister Romer 2027
 */
#pragma once

#include "ncengine/ecs/EcsFwd.h"
#include "ncengine/graphics/Camera.h"
#include "ncengine/graphics/Environment.h"
#include "ncengine/graphics/GraphicsUtility.h"
#include "ncengine/graphics/PostProcess.h"
#include "ncengine/module/Module.h"
#include "ncengine/module/ModuleProvider.h"
#include "ncengine/type/EngineId.h"
#include "ncengine/ui/IUI.h"

namespace nc
{
struct SystemEvents;

namespace config
{
struct AssetSettings;
struct GraphicsSettings;
struct MemorySettings;
struct ProjectSettings;
} // namespace config

/** @brief Graphics module interface.
 *
 * Update Tasks
 *   DebugRendererNewFrame (only in dev builds)
 *     Depends On: None
 *     Component Access: WireframeRenderer
 *   ParticleEmitterUpdate
 *     Depends On: CommitStagedChanges
 *     Component Access:
 *       Read: ParticleEmitter, Transform
 *
 * Render Tasks
 *   Render
 *     Depends On: None
 *     Component Access:
 *       Write: Camera, WireframeRenderer
 *       Read: StaticMesh, SkinnedMesh, DirectionalLight, PointLight, SpotLight, Transform
 */
struct NcGraphics : public Module
{
        explicit NcGraphics() noexcept
            : Module{NcGraphicsId}
        {
        }

        /**
         * @brief Set the main Camera.
         *
         * A valid Camera must always be registered during execution
         * except during scene changes.
         *
         * @param camera A pointer to a valid Camera.
         */
        virtual void SetCamera(Camera* camera) noexcept = 0;

        /**
         * @brief Get the main Camera.
         * @return Camera*
         */
        virtual auto GetCamera() noexcept -> Camera* = 0;

        /**
         * @brief Set a custom ui to receive draw callbacks during rendering.
         * @param ui A pointer to a valid IUI implementation.
         */
        virtual void SetUi(ui::IUI* ui) noexcept = 0;

        /**
         * @brief Returns if the ui is currently hovered by the mouse.
         */
        virtual bool IsUiHovered() const noexcept = 0;

        /**
         * @brief Gets the current skybox.
         * @return The AssetID of the current skybox, or NullAssetID if none set.
         */
        virtual auto GetSkybox() const -> nc::asset::AssetId = 0;

        /**
         * @brief Set the current skybox.
         * @param path A path to a skybox asset file.
         */
        virtual void SetSkybox(const std::string& path) = 0;

        /**
         * @brief Clears the active skybox.
         *
         * Clears the active skybox.
         */
        virtual void ClearSkybox() = 0;

        /**
         * @brief Gets the current environment properties.
         * @return A struct containing environment properties.
         */
        virtual auto GetEnvironment() const -> const Environment& = 0;

        /**
         * @brief Set the current environment properties.
         * @param environment Struct containing environment properties.
         */
        virtual void SetEnvironment(const Environment& environment) = 0;

        /**
         * @brief Clears all environment data.
         *
         * This is called automatically on scene changes. The main Camera
         * is not cleared as it can be set on a persistent Entity.
         */
        virtual void ClearEnvironment() = 0;

        /** @brief Returns if a post process effect is enabled. */
        virtual auto IsPostProcessEffectEnabled(PostProcessEffectId effectId) const -> bool = 0;

        /** @brief Enabled or disable a post process effect. */
        virtual void SetPostProcessEffectEnabled(PostProcessEffectId effectId, bool enabled) = 0;

        /** @brief Get the pass properties for a post process effect. */
        virtual auto GetPostProcessEffectProperties(PostProcessEffectId effectId, PostProcessPassFlag::type pass) const -> const PostProcessPassProperties& = 0;

        /** @brief Set the pass properties for a post process effect. */
        virtual void SetPostProcessEffectProperties(PostProcessEffectId effectId, PostProcessPassFlag::type pass, const PostProcessPassProperties& properties) = 0;

        /** @brief Get the handle to the texture view at the given index and the given type. */
        virtual auto GetTextureView(TextureViewType type, uint32_t index) -> void* = 0;
};

/**
 * @brief Build an NcGraphics instance.
 * @note The NcAsset, NcScene, and NcWindow modules must be registered prior to initializing NcGraphics.
 */
auto BuildGraphicsModule(const config::ProjectSettings& projectSettings,
                         const config::AssetSettings& assetSettings,
                         const config::GraphicsSettings& graphicsSettings,
                         const config::MemorySettings& memorySettings,
                         ModuleProvider modules,
                         ecs::Ecs world,
                         SystemEvents& events) -> std::unique_ptr<NcGraphics>;
} // namespace nc
