find_package(cppzmq CONFIG REQUIRED)

add_executable(game_client main.cpp)

target_link_libraries(game_client PRIVATE cppzmq)

