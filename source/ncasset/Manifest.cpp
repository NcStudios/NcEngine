#include "Manifest.h"
#include "Target.h"
#include "utility/EnumExtensions.h"
#include "utility/Log.h"

#include "ncasset/DefaultAssets.h"
#include "ncutility/NcError.h"
#include "nlohmann/json.hpp"

#include <chrono>
#include <fstream>

namespace
{
auto AssetNameToNcaPath(const std::filesystem::path& assetName, const std::filesystem::path& outDir) -> std::filesystem::path
{
    return (outDir / assetName).replace_extension(".nca").make_preferred();
}
namespace key
{
using namespace std::string_view_literals;
constexpr auto globalOptions = "globalOptions"sv;
constexpr auto outputDirectory = "outputDirectory"sv;
constexpr auto workingDirectory = "workingDirectory"sv;
constexpr auto defaultMeshOptions = "defaultMeshOptions"sv;
constexpr auto defaultCubeMapOptions = "defaultCubeMapOptions"sv;
constexpr auto defaultDiffuseTextureOptions = "defaultDiffuseTextureOptions"sv;
constexpr auto defaultNormalTextureOptions = "defaultNormalTextureOptions"sv;
constexpr auto defaultParticleTextureOptions = "defaultParticleTextureOptions"sv;
constexpr auto defaultEffectTextureOptions = "defaultEffectTextureOptions"sv;

constexpr auto audioClip = "audio-clip"sv;
constexpr auto convexHull = "convex-hull"sv;
constexpr auto cubeMap = "cube-map"sv;
constexpr auto mesh = "mesh"sv;
constexpr auto meshCollider = "mesh-collider"sv;
constexpr auto skeletalAnimation = "skeletal-animation"sv;
constexpr auto texture = "texture"sv;

constexpr auto diffuse = "diffuse"sv;
constexpr auto normal = "normal"sv;
constexpr auto particle = "particle"sv;
constexpr auto effect = "effect"sv;

constexpr auto sourcePath = "sourcePath"sv;
constexpr auto assetName = "assetName"sv;
constexpr auto assetNames = "assetNames"sv;
constexpr auto subResourceName = "subResourceName"sv;

constexpr auto options = "options"sv;
constexpr auto textureFormat = "textureFormat"sv;
constexpr auto generateMips = "generateMips"sv;
constexpr auto optimizeMesh = "optimizeMesh"sv;
} // namespace key

const auto jsonAssetObjectTags = std::array<std::string, 1>{"texture"};

const auto jsonAssetArrayTags = std::array<std::string, 7>{"audio-clip", "convex-hull", "cube-map", "mesh", "mesh-collider", "skeletal-animation"};

auto GetTypeTag = [](nc::asset::AssetType type) -> std::string_view {
    switch (type)
    {
    case nc::asset::AssetType::AudioClip:
        return key::audioClip;
    case nc::asset::AssetType::ConvexHull:
        return key::convexHull;
    case nc::asset::AssetType::CubeMap:
        return key::cubeMap;
    case nc::asset::AssetType::Mesh:
        return key::mesh;
    case nc::asset::AssetType::MeshCollider:
        return key::meshCollider;
    case nc::asset::AssetType::SkeletalAnimation:
        return key::skeletalAnimation;
    case nc::asset::AssetType::Texture:
        return key::texture;
    default:
        throw nc::NcError("Unknown asset type.");
    }
};

void ProcessOptions(nc::asset::GlobalManifestOptions& options, const std::filesystem::path& manifestPath)
{
    options.outputDirectory.make_preferred();
    options.workingDirectory.make_preferred();
    auto&& parentPath = std::filesystem::absolute(manifestPath.parent_path());

    if (options.workingDirectory.is_relative())
    {
        options.workingDirectory = parentPath / options.workingDirectory;
    }

    if (options.outputDirectory.is_relative())
    {
        options.outputDirectory = parentPath / options.outputDirectory;
    }

    LOG("Setting working directory: {}", options.workingDirectory.string());
    std::filesystem::current_path(options.workingDirectory);

    if (!std::filesystem::exists(options.outputDirectory))
    {
        LOG("Creating directory: {}", options.outputDirectory.string());
        if (!std::filesystem::create_directories(options.outputDirectory))
        {
            throw nc::NcError("Failed to create output directory: ", options.outputDirectory.string());
        }
    }
}

auto GetDefaultTargetOptions(const nc::asset::GlobalManifestOptions& options, nc::asset::AssetType type, std::string_view subGroupName = "")
    -> nc::asset::TargetOptions
{
    using enum nc::asset::AssetType;
    switch (type)
    {
    case CubeMap:
        return options.defaultCubeMapOptions;
    case Mesh:
        return options.defaultMeshOptions;
    case Texture: {
        if (subGroupName == key::diffuse)
            return options.defaultDiffuseTextureOptions;
        if (subGroupName == key::normal)
            return options.defaultNormalTextureOptions;
        if (subGroupName == key::particle)
            return options.defaultParticleTextureOptions;
        if (subGroupName == key::effect)
            return options.defaultEffectTextureOptions;
        [[fallthrough]];
    }
    default:
        return nc::asset::TargetOptions{};
    }
}

auto IsUpToDate(const nc::asset::Target& target) -> bool
{
    if (!std::filesystem::exists(target.destinationPath))
    {
        return false;
    }

    return std::filesystem::last_write_time(target.destinationPath) > std::filesystem::last_write_time(target.sourcePath);
}

auto AssetNameToRelativePath(const std::filesystem::path& name) -> std::filesystem::path
{
    auto strippedPath = std::filesystem::path{};
    for (auto it = ++name.begin(); it != name.end(); ++it)
    {
        strippedPath /= *it;
    }

    strippedPath.replace_extension(".nca");
    return strippedPath;
}

auto RelativePathToIdentifier(std::filesystem::path path) -> std::string
{
    path.replace_extension("");
    auto it = path.begin();
    auto end = path.end();

    auto string = std::string{it->string()};
    for (++it; it != end; ++it)
    {
        string.append("_");
        string.append(it->string());
    }

    return string;
}

auto ReflectDefaults(std::span<const std::string_view> defaultPaths) -> std::vector<nc::asset::ReflectedTarget>
{
    auto targets = std::vector<nc::asset::ReflectedTarget>{};
    targets.reserve(defaultPaths.size());
    for (const auto& path : defaultPaths)
    {
        targets.emplace_back(RelativePathToIdentifier(path), std::string{path});
    }

    return targets;
}

auto ReflectDefaults(nc::asset::AssetType type) -> std::vector<nc::asset::ReflectedTarget>
{
    using namespace nc::asset;
    switch (type)
    {
    case AssetType::AudioClip:
        return ReflectDefaults(GetDefaultAudioClipPaths());
    case AssetType::ConvexHull:
        return ReflectDefaults(GetDefaultConvexHullPaths());
    case AssetType::CubeMap:
        return ReflectDefaults(GetDefaultCubeMapPaths());
    case AssetType::Mesh:
        return ReflectDefaults(GetDefaultMeshPaths());
    case AssetType::MeshCollider:
        return ReflectDefaults(GetDefaultMeshColliderPaths());
    case AssetType::SkeletalAnimation:
        return ReflectDefaults(GetDefaultSkeletalAnimationPaths());
    case AssetType::Texture:
        return ReflectDefaults(GetDefaultTexturePaths());
    default:
        return {};
    }
}
} // anonymous namespace

namespace nc::asset
{
void from_json(const nlohmann::json& json, nc::asset::TargetOptions& options)
{
    if (json.contains(key::textureFormat))
    {
        options.textureFormat = ToTextureFormat(json.at(key::textureFormat));
    }

    options.generateMips = json.value(key::generateMips, false);
    options.optimizeMesh = json.value(key::optimizeMesh, false);
}

void to_json(nlohmann::json& json, const nc::asset::TargetOptions& options)
{
    json[key::textureFormat] = ToString(options.textureFormat);
    json[key::generateMips] = options.generateMips;
    json[key::optimizeMesh] = options.optimizeMesh;
}

void from_json(const nlohmann::json& json, GlobalManifestOptions& options)
{
    options.outputDirectory = json.value(key::outputDirectory, "./");
    options.workingDirectory = json.value(key::workingDirectory, "./");
    options.defaultMeshOptions = json.value(key::defaultMeshOptions, TargetOptions{});
    options.defaultCubeMapOptions = json.value(key::defaultCubeMapOptions, TargetOptions{});
    options.defaultDiffuseTextureOptions = json.value(key::defaultDiffuseTextureOptions, TargetOptions{});
    options.defaultNormalTextureOptions = json.value(key::defaultNormalTextureOptions, TargetOptions{});
    options.defaultParticleTextureOptions = json.value(key::defaultParticleTextureOptions, TargetOptions{});
    options.defaultEffectTextureOptions = json.value(key::defaultEffectTextureOptions, TargetOptions{});
}

void to_json(nlohmann::json& json, const GlobalManifestOptions& options)
{
    json[key::outputDirectory] = options.outputDirectory;
    json[key::workingDirectory] = options.workingDirectory;
    json[key::defaultMeshOptions] = options.defaultMeshOptions;
    json[key::defaultCubeMapOptions] = options.defaultCubeMapOptions;
    json[key::defaultDiffuseTextureOptions] = options.defaultDiffuseTextureOptions;
    json[key::defaultNormalTextureOptions] = options.defaultNormalTextureOptions;
    json[key::defaultParticleTextureOptions] = options.defaultParticleTextureOptions;
    json[key::defaultEffectTextureOptions] = options.defaultEffectTextureOptions;
}

Manifest::Manifest(std::filesystem::path path)
    : m_path{std::move(path)}
{
    m_targets.emplace(nc::asset::AssetType::AudioClip, std::vector<nc::asset::Target>{});
    m_targets.emplace(nc::asset::AssetType::ConvexHull, std::vector<nc::asset::Target>{});
    m_targets.emplace(nc::asset::AssetType::CubeMap, std::vector<nc::asset::Target>{});
    m_targets.emplace(nc::asset::AssetType::Mesh, std::vector<nc::asset::Target>{});
    m_targets.emplace(nc::asset::AssetType::MeshCollider, std::vector<nc::asset::Target>{});
    m_targets.emplace(nc::asset::AssetType::SkeletalAnimation, std::vector<nc::asset::Target>{});
    m_targets.emplace(nc::asset::AssetType::Texture, std::vector<nc::asset::Target>{});
    ReadManifest(m_path);
}

void Manifest::PrepareForBuild()
{
    ::ProcessOptions(m_options, m_path);
    for (auto& [_, targetList] : m_targets)
    {
        for (auto& target : targetList)
        {
            if (!std::filesystem::is_regular_file(target.sourcePath))
            {
                throw nc::NcError("Invalid source file: ", target.sourcePath.string());
            }

            target.destinationPath = AssetNameToNcaPath(target.destinationPath, m_options.outputDirectory);
        }

        std::erase_if(targetList, [](const Target& target) {
            if (::IsUpToDate(target))
            {
                LOG("Up-to-date: {}", target.destinationPath.string());
                return true;
            }

            return false;
        });
    }
}

auto Manifest::ExtractTargetsForBuild() -> TargetMap
{
    PrepareForBuild();
    return std::move(m_targets);
}

auto Manifest::GetTargetsForSourceGeneration() -> ReflectedTargetMap
{
    auto out = ReflectedTargetMap{};
    for (const auto& [type, targetList] : m_targets)
    {
        auto reflectedTargets = ReflectDefaults(type);
        reflectedTargets.reserve(reflectedTargets.size() + targetList.size());
        for (const auto& target : targetList)
        {
            auto path = AssetNameToRelativePath(target.destinationPath);
            auto name = RelativePathToIdentifier(path);
            reflectedTargets.emplace_back(std::move(name),
                                          path.generic_string() // normalize directory separators to '/'
            );
        }

        out.emplace(type, std::move(reflectedTargets));
    }

    return out;
}

void Manifest::ReadManifest(const std::filesystem::path& path)
{
    auto file = std::ifstream{path};
    if (!file.is_open())
    {
        throw nc::NcError{"Failed to open manifest: ", path.string()};
    }

    auto json = nlohmann::json::parse(file);
    m_options = json.value(key::globalOptions, GlobalManifestOptions{});

    for (const auto& typeTag : ::jsonAssetObjectTags)
    {
        if (!json.contains(typeTag))
        {
            continue;
        }

        const auto type = ToAssetType(typeTag);
        for (const auto& [subGroup, assets] : json.at(typeTag).items())
        {
            const auto defaultOptions = GetDefaultTargetOptions(m_options, type, subGroup);
            for (const auto& asset : assets)
            {
                auto targetOptions = asset.value(key::options, defaultOptions);
                m_targets.at(type).emplace_back(asset.at(key::sourcePath), asset.at(key::assetName), std::nullopt, targetOptions);
            }
        }
    }

    for (const auto& typeTag : ::jsonAssetArrayTags)
    {
        if (!json.contains(typeTag))
        {
            continue;
        }

        const auto type = ToAssetType(typeTag);
        const auto defaultOptions = GetDefaultTargetOptions(m_options, type);
        for (const auto& asset : json.at(typeTag))
        {
            const auto targetOptions = asset.value(key::options, defaultOptions);
            // Types that CanOutputMany support both single target (legacy) mode and multiple output mode.
            if (CanOutputMany(type))
            {
                // Multiple output mode
                if (asset.contains(key::assetNames))
                {
                    for (const auto& subResource : asset.at(key::assetNames))
                    {
                        m_targets.at(type).emplace_back(
                            asset.at(key::sourcePath), subResource.at(key::assetName), subResource.at(key::subResourceName), targetOptions);
                    }

                    continue;
                }
            }

            // Single target mode
            m_targets.at(type).emplace_back(asset.at(key::sourcePath), asset.at(key::assetName), std::nullopt, targetOptions);
        }
    }
}

/** @brief Add or update a target in the manifest. */
void Manifest::AddOrUpdateTarget(const std::filesystem::path& path, TargetOptions options)
{
    // Can have subresources, need special handling
    if (CanOutputMany(options.type))
    {
        throw nc::NcError("Targets that have subresources require special handling and cannot be added or updated directly.");
    }

    auto& targetsOfType = m_targets.at(options.type);
    auto it = std::find_if(targetsOfType.begin(), targetsOfType.end(), [&](const Target& target) { return target.sourcePath == path; });

    if (it != targetsOfType.end())
    {
        it->options = options;
    }
    else
    {
        targetsOfType.emplace_back(path, path.filename(), std::nullopt, options);
    }
}

/** @brief Delete a target from the manifest. */
void Manifest::DeleteTarget(const std::filesystem::path&, TargetOptions)
{
    // Implementation goes here
}

void Manifest::Save(const std::filesystem::path& path) const
{
    const auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
    const auto localTime = std::chrono::zoned_time{std::chrono::current_zone(), now};
    const auto tempPath = path.string() + std::format("{:%Y%m%d_%H%M%S}.tmp.json", localTime);

    try
    {
        nlohmann::json json;
        json[key::globalOptions] = m_options;

        const auto AddOptions = [&](nlohmann::json& targetJson, const Target& target, AssetType type, std::string_view subgroup = {}) {
            const auto defaultOptions = GetDefaultTargetOptions(m_options, type, subgroup);

            if (target.options != defaultOptions)
            {
                targetJson[key::options] = target.options;
            }
        };

        for (const auto& [type, targets] : m_targets)
        {
            const auto typeTag = GetTypeTag(type);

            // Texture assets are grouped by subgroup.
            if (type == AssetType::Texture)
            {
                for (const auto& target : targets)
                {
                    const auto subgroup = target.destinationPath.parent_path().filename().string();

                    nlohmann::json targetJson;

                    targetJson[key::sourcePath] = target.sourcePath.generic_string();

                    targetJson[key::assetName] = target.destinationPath.generic_string();

                    AddOptions(targetJson, target, type, subgroup);

                    json[typeTag][subgroup].push_back(std::move(targetJson));
                }

                continue;
            }

            // Asset types that can have multiple output subresources.
            if (CanOutputMany(type))
            {
                for (const auto& target : targets)
                {
                    auto& sourceJson = json[typeTag];

                    auto it = std::find_if(sourceJson.begin(), sourceJson.end(), [&](const nlohmann::json& asset) {
                        return asset[key::sourcePath] == target.sourcePath.generic_string();
                    });

                    if (it == sourceJson.end())
                    {
                        sourceJson.push_back({{key::sourcePath, target.sourcePath.generic_string()}, {key::assetNames, nlohmann::json::array()}});

                        it = std::prev(sourceJson.end());
                    }

                    it->at(key::assetNames)
                        .push_back({{key::subResourceName, target.subResourceName.value_or("")}, {key::assetName, target.destinationPath.generic_string()}});

                    AddOptions(*it, target, type);
                }

                continue;
            }

            // Regular asset types.
            for (const auto& target : targets)
            {
                nlohmann::json targetJson;

                targetJson[key::sourcePath] = target.sourcePath.generic_string();

                targetJson[key::assetName] = target.destinationPath.generic_string();

                AddOptions(targetJson, target, type);

                json[typeTag].push_back(std::move(targetJson));
            }
        }

        // Write JSON.
        std::ofstream ofs(tempPath);

        if (!ofs)
        {
            throw nc::NcError("Failed to create temporary manifest file: ", tempPath);
        }

        ofs << json.dump(4);
        ofs.close();

        if (!ofs)
        {
            throw nc::NcError("Failed to write temporary manifest file: ", tempPath);
        }

        // Replace original manifest.
        std::filesystem::rename(tempPath, path);
    }
    catch (const std::exception& e)
    {
        std::filesystem::remove(tempPath);

        throw nc::NcError("Failed to save manifest: " + std::string(e.what()));
    }
}

auto Manifest::ValidateManifest() -> bool
{
    // Implementation goes here
    return false;
}

} // namespace nc::asset
