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

    // State
    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
    ImGuiIO& io = ImGui::GetIO();
    bool activeFile = false;
    std::string filePathName;
    std::string filePath;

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

                
                if (ImGui::BeginTabItem("Handbook"))
                {
                    ImGui::SeparatorText("Static Analysis");
                    ImGui::Text(" Static Analysis is the process of viewing an executable file without running it, wondering");
                    ImGui::Text(" about it's functionality. Executables are any file that can run on your computer, and ");
                    ImGui::Text(" malware is an executable with malicious intent(stealing passwords, locking hard drives for ransom, botnetting)");
                    ImGui::Text(" We can safely view many of the following properties to learn more about a file:");

                    ImGui::SeparatorText("Basic File Information");
                    ImGui::Text(" Even with looking at the file extension, the binary representation of a file may differ in functionality.");
                    ImGui::Text(" Some files may also have no extension, and we would like to view charachteristics about the file in more detail,");
                    ImGui::Text(" including what the real filetype is, what libraries it will use, and its various sizes in memory. Malware may");
                    ImGui::Text(" hide itself by using a different file extension, or using a packer to compress its instructions so that");
                    ImGui::Text(" static analysis tools will not reveal much. This will result in a much larger *Virtual Memory Size* than *Physical");
                    ImGui::Text(" Memory Size*.");

                    ImGui::SeparatorText("Imported Libraries & Strings");
                    ImGui::Text(" Strings are human readable text inside of executables. They are typically used for functions like printing(example: Hello World!)");
                    ImGui::Text(" Strings can also hint any dynamically resolved libraries common to c and c++ applications. Strings may also indicate");
                    ImGui::Text(" filenames, ip addresses, and other things that hint to a programs functionality.");
                    ImGui::Text(" Imported libraries are separate code that an executable uses but doesnt include in itself. These libraries");
                    ImGui::Text(" also help indicate what the malware or executable ");

                    ImGui::SeparatorText("File Hashes & VirusTotal");
                    ImGui::Text(" Hashing is the process of taking an input and using a formula to create an output, such that");
                    ImGui::Text(" we cannot(with high certainty) get that same output from a different input. Virus total is an");
                    ImGui::Text(" index that holds the hash outputs of many well known malicious executables. By uploading");
                    ImGui::Text(" our file's hash to VT, we can verify that it may not be malware, but newer malware could have a");
                    ImGui::Text(" hash that is not registered in VT, so we must be careful still.");
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Upload"))
                {
                    ImGui::SeparatorText(" File Upload");
                    ImGui::Text(" Upload a file to be statically analyzed. It will not be run here, and you should NOT run it if you are");
                    ImGui::Text(" Uncertain of its functionality or capabilities");
                    ImGui::Separator();

                    if (ImGui::Button("Open File Dialog")) {
                        IGFD::FileDialogConfig config;
                        config.path = ".";
                        ImGuiFileDialog::Instance()->openDialog("ChooseFileDlgKey", "Choose File", ".*", config);
                    }

                    // display
                    if (ImGuiFileDialog::Instance()->display(
                        "ChooseFileDlgKey",
                        ImGuiWindowFlags_None,
                        ImVec2(800, 500),   // Minimum size
                        ImVec2(1200, 800)   // Maximum size
                    )){
                        if (ImGuiFileDialog::Instance()->isOk()) { // action if OK
                            filePathName = ImGuiFileDialog::Instance()->getFilePathName();
                            filePath = ImGuiFileDialog::Instance()->getCurrentPath();
                        // action
                        }
                        
                        // close
                        ImGuiFileDialog::Instance()->close();
                    }
                    
                    ImGui::EndTabItem();
                }

                if(activeFile){
                    if (ImGui::BeginTabItem("File Info"))
                    {
                        ImGui::EndTabItem();
                    }

                    if (ImGui::BeginTabItem("Strings/Imports")) 
                    {
                        ImGui::EndTabItem();
                    }

                    if (ImGui::BeginTabItem("Virus Total")) 
                    {
                        ImGui::EndTabItem();
                    }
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