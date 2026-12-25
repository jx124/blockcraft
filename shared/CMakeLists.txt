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

add_library(blockcraft_shared STATIC src/settings.cpp)

target_include_directories(blockcraft_shared PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(blockcraft_shared PUBLIC glm::glm)

if(BUILD_TESTING)
    add_executable(fixed_timestep_test tests/fixed_timestep.cpp)
    target_link_libraries(fixed_timestep_test PRIVATE blockcraft_shared)
    add_test(NAME fixed_timestep COMMAND fixed_timestep_test)

    add_executable(runtime_settings_test tests/runtime_settings.cpp)
    target_link_libraries(runtime_settings_test PRIVATE blockcraft_shared)
    add_test(NAME runtime_settings COMMAND runtime_settings_test
        "${PROJECT_SOURCE_DIR}/runtime.cfg" "${CMAKE_CURRENT_BINARY_DIR}/settings-test")
endif()
