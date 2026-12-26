
add_library(Engine STATIC
    Engine.cpp
    worlds/World.h
    worlds/above/aboveWorld.h

    Tilemap/TileMap.cpp
    Random.cpp

    worlds/above/aboveWorld.cpp
    Animation/Animator.cpp
    Noise/PerlinNoise.cpp 
    TextureLib.cpp
 "RenderQueue.h" "RenderQueue.cpp")

target_include_directories(Engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(Engine PUBLIC
    SFML::System
    SFML::Window
    SFML::Graphics
)
