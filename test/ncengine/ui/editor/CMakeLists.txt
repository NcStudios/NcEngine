### AssetBrowserOptionsConfigRepository Tests ###

add_executable(AssetBrowserOptionsConfigRepository_unit_tests
    AssetBrowserOptionsConfigRepository_unit_tests.cpp
    ${NC_SOURCE_DIR}/ui/editor/impl/windows/AssetBrowserOptionsConfigRepository.cpp
    ${NC_SOURCE_DIR}/config/Config.cpp
)

target_include_directories(AssetBrowserOptionsConfigRepository_unit_tests
    PRIVATE
        ${NC_INCLUDE_DIR}
        ${NC_SOURCE_DIR}
        ${NC_EXTERNAL_DIR}
)

target_compile_options(AssetBrowserOptionsConfigRepository_unit_tests
    PUBLIC
        ${NC_COMPILER_FLAGS}
)

target_compile_definitions(AssetBrowserOptionsConfigRepository_unit_tests
    PRIVATE
        NC_TEST_COLLATERAL_DIR="${CMAKE_CURRENT_SOURCE_DIR}/collateral"
)

target_link_libraries(AssetBrowserOptionsConfigRepository_unit_tests
    PRIVATE
        gtest_main
        fmt::fmt
)

add_test(AssetBrowserOptionsConfigRepository_unit_tests AssetBrowserOptionsConfigRepository_unit_tests)