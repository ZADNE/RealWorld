# author    Dubsky Tomas

function(_rw_add_perf_test name)
    set(target_name "RealWorld_perf_test_${name}")
    re_add_executable(${target_name})
    re_target_init_file_sets(${target_name}
        BASE_DIR "."
    )
    set_target_properties(${target_name} PROPERTIES
        COMPILE_WARNING_AS_ERROR        OFF
        EXPORT_COMPILE_COMMANDS         OFF
        CXX_CLANG_TIDY                  ""
        RUNTIME_OUTPUT_DIRECTORY        "${CMAKE_CURRENT_BINARY_DIR}/../"
    )
    target_link_libraries(${target_name} PUBLIC RealWorld)
    add_subdirectory(realworld_perf_test_${name})
endfunction()

_rw_add_perf_test("combined")
