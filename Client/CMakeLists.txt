
set(CLIENT_NAME "MPLClient")

add_executable(${CLIENT_NAME}
    main.cpp
 "Player.h" "Player.cpp")

target_link_libraries(${CLIENT_NAME} PRIVATE
    Engine
    Shared
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Network
)

# COPY ASSETS
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
    add_custom_command(TARGET ${CLIENT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:${CLIENT_NAME}>/assets"
        COMMENT "Copying assets..."
    )
endif()

if(MSVC)
    target_compile_options(${CLIENT_NAME} PRIVATE /utf-8)
endif()
