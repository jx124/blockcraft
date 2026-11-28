find_package(cppzmq CONFIG REQUIRED)

add_executable(game_server main.cpp)

target_link_libraries(game_server PRIVATE cppzmq)
