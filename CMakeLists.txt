
cmake_minimum_required(VERSION 3.16)

project(MPL LANGUAGES CXX)

# C++ STANDARD
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# SFML PATH
set(SFML_DIR "C:/libs/SFML-3.1.0/lib/cmake/SFML")

# INCLUDE PATHS
include_directories("C:/libs/include")

# SFML
find_package(SFML 3.0 REQUIRED COMPONENTS
    Graphics
    Window
    System
    Network
)

# PROJECTS
add_subdirectory(Shared)
add_subdirectory(Engine)
add_subdirectory(Client)
add_subdirectory(Server)
