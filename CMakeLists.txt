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
    GIT_TAG        v0.6.8
)

FetchContent_MakeAvailable(filedialog)

target_link_libraries(ImGuiFileDialog PUBLIC
    imgui
)

# elfio for elf files
include(FetchContent)
FetchContent_Declare(
    elfio
    GIT_REPOSITORY https://github.com/serge1/ELFIO.git
    GIT_TAG        Release_3.12
)
FetchContent_MakeAvailable(elfio)

# pe-parse for windows exes
FetchContent_Declare(
  pe-parse
  GIT_REPOSITORY https://github.com/trailofbits/pe-parse.git
  GIT_TAG        v2.1.1 # or master
)
FetchContent_MakeAvailable(pe-parse)
target_compile_options(pe-parse PRIVATE -Wno-deprecated-declarations) #hehe


# translatio n units
add_executable(app
src/basicfileinfo.cpp
src/imports.cpp
src/strings.cpp

src/file.cpp
src/tabs.cpp
src/boilerplate.cpp 
src/main.cpp
)

target_compile_definitions(app PRIVATE
    GL_SILENCE_DEPRECATION
)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

# Link GLFW
target_link_libraries(app PRIVATE 
    imgui
    ImGuiFileDialog
    elfio::elfio
    pe-parse
)
target_link_libraries(imgui PUBLIC
    glfw
    OpenGL::GL

    
)


# cmake -S . -B build
# cmake --build build
