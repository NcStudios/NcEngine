target_sources(${NC_ENGINE_LIB}
    PRIVATE
        AssetBrowser.cpp
        AssetBrowserOptionsDialog.cpp
        AssetBrowserOptionsConfigRepository.cpp
        EntityContextMenu.cpp
        GizmoToolbar.cpp
        Inspector.cpp
        SceneGraph.cpp
)

add_subdirectory(dialogs)
