
set(SERVER_NAME "MPLServer")

add_executable(${SERVER_NAME}
    main.cpp
 "PlayerData.h")

target_link_libraries(${SERVER_NAME} PRIVATE
    Engine
    SFML::Network
    SFML::System
)

# COPY ASSETS
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
    add_custom_command(TARGET ${SERVER_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:${SERVER_NAME}>/assets"
        COMMENT "Copying assets..."
    )
endif()

if(MSVC)
    target_compile_options(${SERVER_NAME} PRIVATE /utf-8)
endif()
