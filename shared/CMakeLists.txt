include(FetchContent)

set(GLM_BUILD_LIBRARY OFF)
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.2
    GIT_SHALLOW TRUE
    SYSTEM
)
FetchContent_MakeAvailable(glm)

add_library(blockcraft_shared INTERFACE)

target_include_directories(blockcraft_shared INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(blockcraft_shared INTERFACE glm::glm)
