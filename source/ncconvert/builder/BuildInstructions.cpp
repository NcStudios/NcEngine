#include "BuildInstructions.h"
#include "Config.h"
#include "utility/Log.h"
#include "utility/Path.h"

#include "ncasset/Manifest.h"
#include "ncasset/Target.h"

#include "ncutility/NcError.h"

namespace
{
auto BuildTargetMap() -> std::unordered_map<nc::asset::AssetType, std::vector<nc::asset::Target>>
{
    auto out = std::unordered_map<nc::asset::AssetType, std::vector<nc::asset::Target>>{};
    out.emplace(nc::asset::AssetType::AudioClip, std::vector<nc::asset::Target>{});
    out.emplace(nc::asset::AssetType::ConvexHull, std::vector<nc::asset::Target>{});
    out.emplace(nc::asset::AssetType::CubeMap, std::vector<nc::asset::Target>{});
    out.emplace(nc::asset::AssetType::Mesh, std::vector<nc::asset::Target>{});
    out.emplace(nc::asset::AssetType::MeshCollider, std::vector<nc::asset::Target>{});
    out.emplace(nc::asset::AssetType::SkeletalAnimation, std::vector<nc::asset::Target>{});
    out.emplace(nc::asset::AssetType::Texture, std::vector<nc::asset::Target>{});
    return out;
}

auto BuildTargetOptions(const nc::convert::Config& config) -> nc::asset::TargetOptions
{
    auto options = nc::asset::TargetOptions{};
    if (config.targetType == nc::asset::AssetType::Mesh)
    {
        options.optimizeMesh = config.optimizeMesh;
    }
    else if (config.targetType == nc::asset::AssetType::Texture)
    {
        options.textureFormat = config.textureFormat;
        options.generateMips = config.generateMips;
    }

    return options;
}
} // anonymous namespace

namespace nc::convert
{
BuildInstructions::BuildInstructions(const Config& config)
    : m_instructions{::BuildTargetMap()}
{
    ReadTargets(config);
}

auto BuildInstructions::GetTargetsForType(asset::AssetType type) const -> const std::vector<nc::asset::Target>&
{
    return m_instructions.at(type);
}

void BuildInstructions::ReadTargets(const Config& config)
{
    LOG("--Generating Build Targets--");
    switch (config.mode)
    {
    case OperationMode::SingleTarget: {
        LOG("Running in single target mode");
        auto& collection = m_instructions.at(config.targetType.value());
        auto sourcePath = config.targetPath.value();
        auto destinationPath = AssetNameToNcaPath(config.assetName.value(), config.outputDirectory);
        LOG("Adding build target: {} -> {}", sourcePath.string(), destinationPath.string());
        collection.emplace_back(std::move(sourcePath), std::move(destinationPath), std::nullopt, BuildTargetOptions(config));
        break;
    }
    case OperationMode::Manifest: {
        LOG("Running in manifest mode");
        auto manifest = nc::asset::Manifest{config.manifestPath.value()};
        m_instructions = manifest.ExtractTargetsForBuild();
        break;
    }
    default: {
        LOG("Unknown OperationMode. Not reading targets");
        break;
    }
    }
}
} // namespace nc::convert
