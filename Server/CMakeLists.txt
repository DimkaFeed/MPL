
set(SERVER_NAME "MPLServer")

add_executable(${SERVER_NAME}
    main.cpp
 "PlayerData.h")

target_link_libraries(${SERVER_NAME} PRIVATE
    Engine
    SFML::Network
    SFML::System
)

if(MSVC)
    target_compile_options(${SERVER_NAME} PRIVATE /utf-8)
endif()
