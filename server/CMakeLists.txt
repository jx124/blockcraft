find_package(cppzmq CONFIG REQUIRED)
find_package(Threads REQUIRED)

add_executable(game_server
    src/managers/server_chunk_manager.cpp
    src/world/terrain_generator.cpp
    src/managers/server_network_manager.cpp
    main.cpp
)

target_include_directories(game_server PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

target_link_libraries(game_server PRIVATE cppzmq blockcraft_shared Threads::Threads)
