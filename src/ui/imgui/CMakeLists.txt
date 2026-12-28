
# Dear ImGui UI frontend (adapter between the core and Dear ImGui).

add_library(ui_imgui)

set(BACKEND_SRC "")
if(IMGUI_BACKEND STREQUAL "SDL")
    set(BACKEND_SRC ${CMAKE_CURRENT_LIST_DIR}/backend/backend_sdl.cpp)
else()
    set(BACKEND_SRC ${CMAKE_CURRENT_LIST_DIR}/backend/backend_glfw.cpp)
endif()

target_include_directories(ui_imgui
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/backend
        ${CMAKE_CURRENT_LIST_DIR}/config
        ${CMAKE_CURRENT_LIST_DIR}/..
)

target_sources(ui_imgui
    PRIVATE
        ${BACKEND_SRC}
        ${CMAKE_CURRENT_LIST_DIR}/imgui_user_interface.cpp
        ${CMAKE_CURRENT_LIST_DIR}/ui_main.cpp
)

target_link_libraries(ui_imgui
    PUBLIC
        core
    PUBLIC
        assets_font
    PRIVATE
        imgui
)

target_compile_definitions(ui_imgui PRIVATE ${COMPILE_DEFS})

target_compile_options(ui_imgui PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:${CXX_FLAGS}>
)
