cmake_minimum_required(VERSION 3.20)

project(A_Pirates_Tale LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# GLFW
add_subdirectory(libs/glfw)

# Assimp
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(libs/assimp)

# GLAD
add_library(glad STATIC
    libs/glad/src/glad.c
)

target_include_directories(glad PUBLIC
    libs/glad/include
)

# FastNoise
file(GLOB FASTNOISE_SOURCES
    "libs/fastnoise/*.cpp"
    "libs/fastnoise/*.c"
)

find_path(LUA_INCLUDE_DIR lua.h
    PATHS
        "${LUA_ROOT}/include/lua5.4"
        /opt/homebrew/opt/lua@5.4/include/lua5.4
    NO_DEFAULT_PATH
    REQUIRED
)

find_library(LUA_LIBRARY
    NAMES lua5.4 lua.5.4 lua
    PATHS
        "${LUA_ROOT}/lib"
        /opt/homebrew/opt/lua@5.4/lib
    NO_DEFAULT_PATH
    REQUIRED
)

if(FASTNOISE_SOURCES)
    add_library(fastnoise STATIC ${FASTNOISE_SOURCES})
    target_include_directories(fastnoise PUBLIC
        libs/fastnoise
    )
else()
    add_library(fastnoise INTERFACE)
    target_include_directories(fastnoise INTERFACE
        libs/fastnoise
    )
endif()

# Game executable
add_executable(A_Pirates_Tale
    src/main.cpp

    src/Engine/Entities/Entity.cpp
    src/Engine/Entities/
    src/Engine/Entities/Script.cpp

    src/Engine/EngineBlocks/Renderer/Mesh.cpp
    src/Engine/EngineBlocks/Renderer/ChunkRenderer.cpp
    src/Engine/EngineBlocks/Renderer/EntityRenderer.cpp
    src/Engine/EngineBlocks/Renderer/GBuffer.cpp
    src/Engine/EngineBlocks/Renderer/Material.cpp
    src/Engine/EngineBlocks/Renderer/DebugRenderer.cpp
    src/Engine/EngineBlocks/Renderer/Shader.cpp
    src/Engine/EngineBlocks/Renderer/Lighting/Light.cpp
    src/Engine/EngineBlocks/Renderer/Lighting/DirectionalLight.cpp
    src/Engine/EngineBlocks/Renderer/Lighting/PointLight.cpp

    src/Engine/EngineBlocks/Texture.cpp
    src/Engine/EngineBlocks/TextureAtlas.cpp

    src/Engine/EngineBlocks/AABB.cpp
    src/Engine/EngineBlocks/Model.cpp
    src/Engine/EngineBlocks/VoxelGrid.cpp
    src/Engine/EngineBlocks/Voxel.cpp
    src/Engine/EngineBlocks/BlockMesh.cpp

    src/Engine/EngineBlocks/Animation/Rig.cpp
    src/Engine/EngineBlocks/Animation/Animation.cpp
    src/Engine/EngineBlocks/Animation/Animation.cpp
    src/Engine/EngineBlocks/Animation/Animator.cpp
    src/Engine/EngineBlocks/Animation/BoneTrack.cpp

    src/Engine/EngineBlocks/Storage/BiomeStorage.cpp
    src/Engine/EngineBlocks/Storage/StructureStorage.cpp
    src/Engine/EngineBlocks/Storage/AnimationStorage.cpp
    src/Engine/EngineBlocks/Storage/RigStorage.cpp
    src/Engine/EngineBlocks/Storage/BlockModelStorage.cpp
    src/Engine/EngineBlocks/Storage/VoxelStorage.cpp
    src/Engine/EngineBlocks/Storage/ModelStorage.cpp
    src/Engine/EngineBlocks/Storage/TextureStorage.cpp
    src/Engine/EngineBlocks/Storage/TextureAtlasStorage.cpp
    src/Engine/EngineBlocks/Storage/EntityStorage.cpp
    src/Engine/EngineBlocks/Storage/ScriptStorage.cpp

    src/Engine/EngineBlocks/Math/Spline.cpp
    src/Engine/EngineBlocks/InputManager.cpp
    src/Engine/EngineBlocks/Packages/CameraController.cpp

    src/Engine/WorldGeneration/WorldGeneratorThread.cpp
    src/Engine/WorldGeneration/Biome.cpp
    src/Engine/WorldGeneration/TreeStructure.cpp
    src/Engine/WorldGeneration/TerrainBuilder.cpp
    src/Engine/WorldGeneration/TreeBuilder.cpp

)

target_include_directories(A_Pirates_Tale PRIVATE
    libs
    libs/fastnoise
    src/Engine/EngineBlocks
    src/Engine/EngineBlocks/Packages
    src/Engine/EngineBlocks/Animation
    src/Engine/EngineBlocks/Math
    src/Engine/EngineBlocks/Storage
    src/Engine/EngineBlocks/Renderer
    src/Engine/EngineBlocks/Renderer/Lighting
    src/Engine/WorldGeneration
    src/Engine/Entities
    ${LUA_INCLUDE_DIR}
)

target_link_libraries(A_Pirates_Tale PRIVATE
    glad
    glfw
    assimp
    fastnoise
    ${LUA_LIBRARY}
    )

if(APPLE)

    find_library(OPENGL_FRAMEWORK OpenGL REQUIRED)

    target_link_libraries(A_Pirates_Tale PRIVATE
        ${OPENGL_FRAMEWORK}
    )

    target_compile_definitions(A_Pirates_Tale PRIVATE
        GL_SILENCE_DEPRECATION
        GLFW_INCLUDE_NONE
    )

elseif(WIN32)

    find_package(OpenGL REQUIRED)

    target_link_libraries(A_Pirates_Tale PRIVATE
        OpenGL::GL
    )

elseif(UNIX)

    find_package(OpenGL REQUIRED)

    target_link_libraries(A_Pirates_Tale PRIVATE
        OpenGL::GL
    )

endif()