cmake_minimum_required(VERSION 3.16)
project(VarDLL LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# ---- Injected shared lib ----
add_library(VarDLL SHARED
    src/VarDLL.cpp
    src/offsets.hpp
)
target_include_directories(VarDLL PRIVATE src)
target_compile_options(VarDLL PRIVATE -O2 -fPIC)
target_link_libraries(VarDLL PRIVATE dl pthread)

# ---- External ImGui menu ----
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(X11 REQUIRED)

# Dear ImGui sources (you must place them in third_party/imgui or adjust path)
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/third_party/imgui)

add_executable(VarMenu
    src/menu/main.cpp
    src/menu/gui.cpp
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(VarMenu PRIVATE
    src
    src/menu
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

target_link_libraries(VarMenu PRIVATE
    OpenGL::GL
    glfw
    X11
    ${CMAKE_DL_LIBS}
    pthread
)

target_compile_definitions(VarMenu PRIVATE IMGUI_IMPL_OPENGL_LOADER_GL3W)
