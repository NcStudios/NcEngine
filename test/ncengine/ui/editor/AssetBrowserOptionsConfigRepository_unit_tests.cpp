#include "gtest/gtest.h"

#include "ncengine/config/Config.h"
#include "ui/editor/impl/windows/AssetBrowserOptionsConfigRepository.h"

const auto g_collateralDir = std::string{NC_TEST_COLLATERAL_DIR};

TEST(AssetBrowserOptionsConfigRepositoryTests, Save_assetBrowserOptionsAllEmpty_returnsFailureStatus)
{
    const auto configPath = g_collateralDir + "/config.ini";
    const auto config = nc::config::Load(configPath);

    auto uut = std::make_unique<nc::ui::editor::AssetBrowserOptionsConfigRepository>(config);

    const auto assetBrowserOptions = nc::ui::editor::AssetBrowserOptions{};
    const auto result = uut->Save(assetBrowserOptions);
    EXPECT_FALSE(result.success);
}

TEST(AssetBrowserOptionsConfigRepositoryTests, Save_assetBrowserOptionsAllFilled_returnsSuccessStatus)
{
    const auto configPath = g_collateralDir + "/config.ini";
    const auto config = nc::config::Load(configPath);

    auto uut = std::make_unique<nc::ui::editor::AssetBrowserOptionsConfigRepository>(config);

    const auto assetBrowserOptions = nc::ui::editor::AssetBrowserOptions{.ncConvertPath = "some/path",
                                                                         .manifestPath = "some/manifest/path",
                                                                         .codeGenerationNamespace = "ns",
                                                                         .codeGenerationOutputPath = "some/output/dir",
                                                                         .rawAssetBasePath = "some/raw/asset/dir"};

    const auto result = uut->Save(assetBrowserOptions);
    EXPECT_TRUE(result.success);
}

TEST(AssetBrowserOptionsConfigRepositoryTests, Save_assetBrowserOptionsSomeEmpty_returnsFailureStatus)
{
    const auto configPath = g_collateralDir + "/config.ini";
    const auto emptyConfig = nc::config::Load(configPath);
    auto uut = std::make_unique<nc::ui::editor::AssetBrowserOptionsConfigRepository>(emptyConfig);

    const auto assetBrowserOptions = nc::ui::editor::AssetBrowserOptions{.ncConvertPath = std::string{"some/path"},
                                                                         .manifestPath = std::string{"some/manifest/path"},
                                                                         .codeGenerationNamespace = std::string{"ns"},
                                                                         .codeGenerationOutputPath = std::string{""},
                                                                         .rawAssetBasePath = std::string{""}};

    const auto result = uut->Save(assetBrowserOptions);
    EXPECT_FALSE(result.success);
}

TEST(AssetBrowserOptionsConfigRepositoryTests, Save_assetBrowserOptionsAllFilledBadConfigFile_returnsFailureStatus)
{
    const auto emptyConfig = nc::config::Config{};

    auto uut = std::make_unique<nc::ui::editor::AssetBrowserOptionsConfigRepository>(emptyConfig);
    const auto assetBrowserOptions = nc::ui::editor::AssetBrowserOptions{.ncConvertPath = std::string{"some/path"},
                                                                         .manifestPath = std::string{"some/manifest/path"},
                                                                         .codeGenerationNamespace = std::string{"ns"},
                                                                         .codeGenerationOutputPath = std::string{"some/output/dir"},
                                                                         .rawAssetBasePath = std::string{"some/raw/asset/dir"}};

    const auto result = uut->Save(assetBrowserOptions);
    EXPECT_FALSE(result.success);
}

TEST(AssetBrowserOptionsConfigRepositoryTests, Save_configFilled)
{
    const auto configPath = g_collateralDir + "/config.ini";
    const auto config = nc::config::Load(configPath);

    auto uut = std::make_unique<nc::ui::editor::AssetBrowserOptionsConfigRepository>(config);

    const auto assetBrowserOptions = nc::ui::editor::AssetBrowserOptions{.ncConvertPath = std::string{"some/path"},
                                                                         .manifestPath = std::string{"some/manifest/path"},
                                                                         .codeGenerationNamespace = std::string{"ns"},
                                                                         .codeGenerationOutputPath = std::string{"some/output/dir"},
                                                                         .rawAssetBasePath = std::string{"some/raw/asset/dir"}};

    const auto result = uut->Save(assetBrowserOptions);

    EXPECT_TRUE(result.success);
    EXPECT_EQ(config.assetImportSettings.ncConvertPath, std::string{"some/path"});
    EXPECT_EQ(config.assetImportSettings.manifestPath, std::string{"some/manifest/path"});
    EXPECT_EQ(config.assetImportSettings.codeGenerationNamespace, std::string{"ns"});
    EXPECT_EQ(config.assetImportSettings.codeGenerationOutputPath, std::string{"some/output/dir"});
    EXPECT_EQ(config.assetImportSettings.rawAssetsBasePath, std::string{"some/raw/asset/dir"});
}