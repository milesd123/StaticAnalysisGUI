#include "../include/headers.hpp"

// Main code
int main(int, char**)
{
    // initialize openGL 
    if(!configure_opengl()) return 1;
    
    // configure and initialize ImGUI
    auto opt_cfg = init_cfg_gui();
    if(!opt_cfg) return 1;

    auto [main_scale, window] = opt_cfg.value();

    
    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);     
    ImGui_ImplOpenGL3_Init();

    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
    ImGuiIO& io = ImGui::GetIO();
    // Main loop
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        if (glfwGetWindowAttrib(window, GLFW_ICONIFIED) != 0)
        {
            ImGui_ImplGlfw_Sleep(10);
            continue;
        }

        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::SetNextWindowSize(ImVec2({1280.0f / 1.5f * main_scale, 800.0f / 1.5f * main_scale}));
        {
            ImGui::Begin("Static Analysis");
            ImGuiTabBarFlags tab_bar_flags = ImGuiTabBarFlags_None;
            if (ImGui::BeginTabBar("MyTabBar", tab_bar_flags))
            {
                if (ImGui::BeginTabItem("Upload"))
                {
                    ImGui::Text("Info About this tool tab!\nblah blah blah blah blah");
                    ImGui::Text("Upload File Button");
                    ImGui::EndTabItem();
                }
                // if { Active File } ->
                if (ImGui::BeginTabItem("Handbook"))
                {
                    ImGui::Text("This is the Handbook tab!\n Rating of 1-5");
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Virus Total")) 
                {
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Strings/Imports")) 
                {
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("File Info"))
                {
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
            ImGui::Separator();
            ImGui::End();
        }


        // Render
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // Update and Render additional Platform Windows
        // (Platform functions may change the current OpenGL context, so we save/restore it to make it easier to paste this code elsewhere.
        //  For this specific demo app we could also call glfwMakeContextCurrent(window) directly)
        if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
        {
            GLFWwindow* backup_current_context = glfwGetCurrentContext();
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
            glfwMakeContextCurrent(backup_current_context);
        }

        glfwSwapBuffers(window);
    }


    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}