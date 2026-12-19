# author    Dubsky Tomas

cmake_minimum_required(VERSION 4.5)
project(RealWorld)

include("cmake/GetRealWorldVersion.cmake")

if (IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../RealEngine")
    add_subdirectory(
        "${CMAKE_CURRENT_SOURCE_DIR}/../RealEngine"
        "${CMAKE_CURRENT_BINARY_DIR}/../RealEngine"
    )
elseif(NOT TARGET RealEngine)
    # Find installed RealEngine
    find_package(RealEngine 3.0.0 CONFIG REQUIRED)
endif()

re_generate_clang_tool_config_files(
    CLANG-FORMAT_PROJECT_INCLUDE_REGEX  "^<realworld/"
    CLANG-TIDY_HEADER_FILTER_REGEX      "RealWorld/(src|tools)/*\\.hpp$"
)

# RealWorld library
function(_rw_add_game_sublib target_name module_dir)
    re_add_library(${target_name} STATIC)
    re_target_init_file_sets(${target_name}
        BASE_DIR "src"
    )
    set_target_properties(${target_name} PROPERTIES
        RE_SHADER_NAMESPACE "rw::glsl"
        RE_MODULE_DIR ${module_dir}
    )
    target_link_libraries(${target_name}
        PUBLIC
            glm::glm-cpp-module
    )
endfunction()
_rw_add_game_sublib(RealWorld_constants   "realworld/constants")
_rw_add_game_sublib(RealWorld             "realworld")
target_link_libraries(RealWorld
    PUBLIC
        argparse
        RealEngine
        RealWorld_constants
)
set_target_properties(RealWorld PROPERTIES
    RE_SETUP_FILEPATH_REL  "realworld/main/Setup.gen.cppm"
    RE_SETUP_MODULE        "realworld:main.Setup_gen"
)

# Data cooking and packaging for RealWorld
include("cmake/DataCooking.cmake")
add_dependencies(RealWorld DataCooker_Cook)
re_target_package_resources(
    TARGET
        RealWorld
    PACKAGE_DIR
        ${CMAKE_CURRENT_BINARY_DIR}
    INDEX_FILE
        "${CMAKE_CURRENT_BINARY_DIR}/src/realworld/resources/ResourceIndex.gen.cppm"
    MODULE_NAME
        "realworld:resources.ResourceIndex_gen"
    INPUT_DIRS
        "${CMAKE_CURRENT_BINARY_DIR}/fonts"
        "${CMAKE_CURRENT_BINARY_DIR}/textures"
)
add_dependencies(RealWorld_PackageResources DataCooker_Cook)

# RealWorld Game
re_add_executable(RealWorld_Game)
re_target_init_file_sets(RealWorld_Game
    BASE_DIR "src"
)
target_link_libraries(RealWorld_Game PUBLIC RealWorld)

# Doxygen documentation
rw_get_game_version(realworld_version)
find_package(Doxygen)
if(Doxygen_FOUND)
    set(doxyfile_template "${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile")
    set(doxyfile "${CMAKE_CURRENT_BINARY_DIR}/Doxyfile")
    configure_file(
        "${doxyfile_template}"
        "${doxyfile}"
        @ONLY
    )

    add_custom_target(RealWorld_Documentation
        ALL
        COMMAND "${DOXYGEN_EXECUTABLE}" "${doxyfile}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
        VERBATIM
    )
endif()

# Add subdirectories
add_subdirectory("src")
add_subdirectory("tools")
add_subdirectory("perf_tests")

# Installation
install(
    TARGETS RealWorld_Game
    RUNTIME
        DESTINATION .
        COMPONENT RealWorld_Runtime
)
install(
    IMPORTED_RUNTIME_ARTIFACTS ${REALENGINE_RUNTIME_ARTIFACTS}
    RUNTIME
        DESTINATION .
        COMPONENT RealWorld_Runtime
)
install( # Install unpackaged data (in Debug builds)
    DIRECTORY
        "$<$<CONFIG:Debug>:${CMAKE_CURRENT_BINARY_DIR}/textures>"
        "$<$<CONFIG:Debug>:${CMAKE_CURRENT_BINARY_DIR}/fonts>"
    DESTINATION .
    COMPONENT RealWorld_Runtime
)
install( # Install packaged data (in non-Debug builds)
    FILES
        "$<$<NOT:$<CONFIG:Debug>>:${CMAKE_CURRENT_BINARY_DIR}/package.dat>"
    DESTINATION .
    COMPONENT RealWorld_Runtime
)
if(MSVC)
    install( # Install PDB file
        FILES
            "$<TARGET_PDB_FILE:RealWorld_Game>"
        DESTINATION .
        COMPONENT RealWorld_Runtime
        OPTIONAL
    )
endif()
