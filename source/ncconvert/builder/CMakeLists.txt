target_sources(nc-convert
    PRIVATE
        ${PROJECT_SOURCE_DIR}/source/ncconvert/builder/Builder.cpp
        ${PROJECT_SOURCE_DIR}/source/ncconvert/builder/BuildInstructions.cpp
        ${PROJECT_SOURCE_DIR}/source/ncconvert/builder/BuildOrchestrator.cpp
        ${PROJECT_SOURCE_DIR}/source/ncconvert/builder/Inspect.cpp
        ${PROJECT_SOURCE_DIR}/source/ncconvert/builder/Serialize.cpp
)
