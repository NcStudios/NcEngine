#include "gtest/gtest.h"

#include "asset/NcConvertWrapper.h"

#include "ncasset/Manifest.h"
#include "ncasset/Target.h"
#include "ncutility/NcError.h"

#include <fstream>

auto RunCmd(const std::string& cmd) -> int
{
    auto result = std::system(cmd.c_str());

#ifdef WIN32
    return result;
#else
    // note: At least on Mac, this takes the address of the arg, so we need to pass a local var.
    return WEXITSTATUS(result);
#endif
}

TEST(NcConvertWrapperTests, Constructor_invalidArgs_throws)
{
    const auto assetImportSettings = nc::config::AssetImportSettings{
        .ncConvertPath = "", .manifestPath = "", .codeGenerationNamespace = "", .codeGenerationOutputPath = "", .rawAssetsBasePath = ""};

    EXPECT_THROW(nc::asset::NcConvertWrapper{assetImportSettings}, std::invalid_argument);
}

TEST(NcConvertWrapperTests, Constructor_validArgs_succeeds)
{
    const auto assetImportSettings = nc::config::AssetImportSettings{}; // valid by default

    EXPECT_NO_THROW(nc::asset::NcConvertWrapper{assetImportSettings});
}

TEST(NcConvertWrapperTests, AddOrUpdate_audioClip_succeeds)
{
    // const auto manifestPath = std::filesystem::path{NC_TEST_COLLATERAL_DIRECTORY} / "manifest_valid.json";
    const auto manifestPath = std::filesystem::path{"C:\\Source\\NcEngine\\sample\\assets\\manifest.json"};
    const auto assetImportSettings = nc::config::AssetImportSettings{.manifestPath = manifestPath.string()};
    const auto originalManifest = nc::asset::Manifest{manifestPath};

    const auto uut = nc::asset::NcConvertWrapper{assetImportSettings};

    const auto audioClipPath = std::filesystem::path{NC_TEST_COLLATERAL_DIRECTORY} / "sound2.wav";
    const auto audioClipAssetMetadata =
        nc::asset::AssetMetadata{.path = audioClipPath, .targetOptions = nc::asset::TargetOptions{.type = nc::asset::AssetType::AudioClip}};

    const auto status = uut.AddOrUpdate(audioClipAssetMetadata);
    EXPECT_TRUE(status.success);
}