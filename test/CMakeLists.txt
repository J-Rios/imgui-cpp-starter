
# Core unit tests. They depend only on the core library.

add_executable(core_tests
    ${CMAKE_CURRENT_LIST_DIR}/test_application.cpp
)

target_link_libraries(core_tests
    PRIVATE
        core
)

target_compile_options(core_tests PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:${CXX_FLAGS}>
)

add_test(NAME core_tests COMMAND core_tests)
