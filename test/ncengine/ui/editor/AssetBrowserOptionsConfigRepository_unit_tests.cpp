#include "gtest/gtest.h"

#include "ncengine/config/Config.h"
#include "ui/editor/impl/windows/AssetBrowserOptionsConfigRepository.h"

const auto g_collateralDir = std::string{NC_TEST_COLLATERAL_DIR};

TEST(AssetBrowserOptionsConfigRepositoryTests, Save_assetBrowserOptionsAllEmpty_returnsFailureStatus)
{
    const auto emptyConfig = nc::config::Config{};
    auto uut = std::make_unique<nc::ui::editor::AssetBrowserOptionsConfigRepository>(emptyConfig);

    const auto assetBrowserOptions = nc::ui::editor::AssetBrowserOptions{};
    const auto result = uut->Save(assetBrowserOptions);
    EXPECT_FALSE(result.success);
}

TEST(AssetBrowserOptionsConfigRepositoryTests, Save_assetBrowserOptionsAllFilled_returnsSuccessStatus)
{
    auto emptyConfig = nc::config::Config{};
    emptyConfig.configPath = g_collateralDir + "/config.ini";
    auto uut = std::make_unique<nc::ui::editor::AssetBrowserOptionsConfigRepository>(emptyConfig);

    const auto assetBrowserOptions = nc::ui::editor::AssetBrowserOptions{.ncConvertPath = "some/path",
                                                                         .manifestPath = "some/manifest/path",
                                                                         .codeGenerationNamespace = "ns",
                                                                         .codeGenerationOutputDirectory = "some/output/dir",
                                                                         .rawAssetBaseDirectory = "some/raw/asset/dir"};

    const auto result = uut->Save(assetBrowserOptions);
    EXPECT_TRUE(result.success);
}

TEST(AssetBrowserOptionsConfigRepositoryTests, Save_assetBrowserOptionsSomeEmpty_returnsFailureStatus)
{
    const auto emptyConfig = nc::config::Config{};
    auto uut = std::make_unique<nc::ui::editor::AssetBrowserOptionsConfigRepository>(emptyConfig);

    const auto assetBrowserOptions = nc::ui::editor::AssetBrowserOptions{.ncConvertPath = "some/path", .manifestPath = "some/manifest/path"};

    const auto result = uut->Save(assetBrowserOptions);
    EXPECT_FALSE(result.success);
}

TEST(AssetBrowserOptionsConfigRepositoryTests, Save_assetBrowserOptionsAllFilledBadConfigFile_returnsFailureStatus)
{
    auto emptyConfig = nc::config::Config{};
    auto uut = std::make_unique<nc::ui::editor::AssetBrowserOptionsConfigRepository>(emptyConfig);

    const auto assetBrowserOptions = nc::ui::editor::AssetBrowserOptions{.ncConvertPath = "some/path",
                                                                         .manifestPath = "some/manifest/path",
                                                                         .codeGenerationNamespace = "ns",
                                                                         .codeGenerationOutputDirectory = "some/output/dir",
                                                                         .rawAssetBaseDirectory = "some/raw/asset/dir"};

    const auto result = uut->Save(assetBrowserOptions);
    EXPECT_FALSE(result.success);
}