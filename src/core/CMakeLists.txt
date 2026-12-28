
# Functional core: application state and logic.
# This target must not depend on any UI, windowing or graphics library.

add_library(core)

target_include_directories(core
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
)

target_sources(core
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/application.cpp
)

target_link_libraries(core
    PUBLIC
        project_info
)

target_compile_options(core PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:${CXX_FLAGS}>
)
