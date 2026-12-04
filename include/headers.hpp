#pragma once

// stl
#include <tuple>
#include <optional>
#include <stdio.h>

// imgui
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include <GLFW/glfw3.h> // Will drag system OpenGL headers
#define GL_SILENCE_DEPRECATION
#if defined(IMGUI_IMPL_OPENGL_ES2)
    #include <GLES2/gl2.h>
#endif

// imgui file dialog
#include "ImGuiFileDialog.h"

// project specific
#include "boilerplate.hpp"

