#pragma once
#include <optional>
#include <tuple>
#include <stdio.h>
#include "imgui_headers.hpp"

bool configure_opengl();

// initialize the window, configure the UI before the main loop
std::optional<std::tuple<float, GLFWwindow*>> init_cfg_gui();
