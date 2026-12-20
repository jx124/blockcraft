# Setup project dependencies
include(FetchContent)

find_package(cppzmq CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

set(GLFW_BUILD_DOCS OFF)
set(GLFW_BUILD_EXAMPLES OFF)
set(GLFW_BUILD_TESTS OFF)
set(GLFW_INSTALL OFF)
set(GLM_BUILD_LIBRARY OFF)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.5.1
    GIT_SHALLOW TRUE
    SYSTEM
)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.2
    GIT_SHALLOW TRUE
    SYSTEM
)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        docking
    GIT_SHALLOW    TRUE
)

# Keep blockcraft's warning flags out of upstream glfw and glm builds
get_property(blockcraft_compile_options DIRECTORY PROPERTY COMPILE_OPTIONS)
set_property(DIRECTORY PROPERTY COMPILE_OPTIONS "")
FetchContent_MakeAvailable(glfw glm)
set_property(DIRECTORY PROPERTY COMPILE_OPTIONS "${blockcraft_compile_options}")

# Add GLAD OpenGL loader, which autogenerates a header based on the user's system
set(GLAD_GL "")
set(GLAD_SOURCES_DIR "${PROJECT_SOURCE_DIR}/client/external/glad")
add_subdirectory("${GLAD_SOURCES_DIR}/cmake")

glad_add_library(glad_gl_core_46
    REPRODUCIBLE
    STATIC
    LOCATION "${CMAKE_CURRENT_BINARY_DIR}/generated"
    API gl:core=4.6
    EXTENSIONS GL_KHR_debug
)

set(GLAD_GL "${CMAKE_CURRENT_BINARY_DIR}/generated/include/glad/gl.h")

# Add ImGui as a library
FetchContent_MakeAvailable(imgui)
add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp

    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(imgui PUBLIC
    glfw
    OpenGL::GL
    ${CMAKE_DL_LIBS}
)

add_executable(game_client
    src/application.cpp
    src/graphics/glfw_context.cpp
    src/graphics/mesh.cpp
    src/graphics/render_queue.cpp
    src/graphics/render_state_cache.cpp
    src/graphics/renderer.cpp
    src/graphics/shader.cpp
    src/graphics/texture.cpp
    src/graphics/window.cpp
    src/managers/client_network_manager.cpp
    src/managers/input_manager.cpp
    src/managers/resource_manager.cpp
    src/ui/debug_ui.cpp
    src/ui/imgui_layer.cpp
    main.cpp
)

target_include_directories(game_client PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_include_directories(game_client SYSTEM PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/external/stb"
)

target_link_libraries(game_client PRIVATE cppzmq glfw glm::glm OpenGL::GL glad_gl_core_46 imgui blockcraft_shared)

