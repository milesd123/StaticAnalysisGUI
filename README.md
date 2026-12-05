# StaticAnalysisGUI
Ubuntu static analysis GUI tool with DearImGUI, for Ubuntu 26.

## Dependencies
### Linux(Ubuntu 26)
```
sudo apt install -y cmake libglfw3-dev libicu-dev 
```

## Installation
```
git clone https://github.com/milesd123/StaticAnalysisGUI.git app
cd app
cmake -S . -B build
cmake --build build
./build/app
```

## Running 
./build/app 

## Resources Used
Boilerplate code from ImGUI Examples: 
https://pthom.github.io/imgui_explorer/?lib=imgui&demo=Window%20options

ImGUI File dialog:
https://github.com/aiekick/ImGuiFileDialog

FetchContent for cmake:
https://cmake.org/cmake/help/latest/module/FetchContent.html
https://www.youtube.com/watch?v=88LttP2BNI0

3rd party file parsers:
https://github.com/trailofbits/pe-parse
https://github.com/serge1/elfio


## Timeline
Nov 12: Project Plan Due
Nov 13-20: Gathering static analysis skills, resources, and playing around with ImGUI and file dialogue library
Nov 28-30: Getting program to build with cmake. 
Dec 3-5: Implementing tools, debugging, refining, finishing GUI,
