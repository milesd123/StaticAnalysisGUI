include(FetchContent)

cmake_minimum_required(VERSION 3.20)
project(static VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)


# IMGUI
set(IMGUI_VERSION 1.93.1)
FetchContent_Declare(
    imgui
    URL https://github.com/ocornut/imgui/archive/refs/tags/v${IMGUI_VERSION}-docking.tar.gz
)
FetchContent_MakeAvailable(imgui)

add_library(imgui STATIC 
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp

    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp)

target_include_directories(imgui PUBLIC 
    ${imgui_SOURCE_DIR}
    include
    include/imgui/
)

# IMGUI file dialog/explorer
FetchContent_Declare(
    filedialog
    GIT_REPOSITORY https://github.com/aiekick/ImGuiFileDialog.git
)

FetchContent_MakeAvailable(filedialog)

target_link_libraries(ImGuiFileDialog PUBLIC
    imgui
)



add_executable(app
    src/boilerplate.cpp # must define this first lol for version #defines
    src/main.cpp
)

target_compile_definitions(app PRIVATE
    
)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

# Link GLFW
target_link_libraries(app PRIVATE 
    imgui
    ImGuiFileDialog
)
target_link_libraries(imgui PUBLIC
    glfw
    OpenGL::GL
)


# cmake -S . -B build
# cmake --build build
