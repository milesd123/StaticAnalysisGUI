#include "../include/tabs.hpp"

void GetFileViaButton(File& file)
{
    ImGui::SeparatorText(" File Upload");

    ImGui::Text(" Upload a file to be statically analyzed.");
    ImGui::Text(" It will not be run here, and you should NOT run it if you are");
    ImGui::Text(" uncertain of its functionality or capabilities.");

    ImGui::Separator();

    auto* dialog = ImGuiFileDialog::Instance();

    if (ImGui::Button("Open File Dialog"))
    {
        IGFD::FileDialogConfig config;
        config.path = ".";

        dialog->OpenDialog( "ChooseFileDlgKey", "Choose File","All files{.*,((^[^.]+$))}", config );
    }

    if (dialog->Display(
        "ChooseFileDlgKey",
        ImGuiWindowFlags_None,
        ImVec2(800, 500),
        ImVec2(1200, 800)
    ))
    {
        if (dialog->IsOk())
        {
            file.filePathName = dialog->GetFilePathName();
            file.filePath = dialog->GetCurrentPath();

            file.isPresent = true;
            file.runningDiagnosis = true;
        }

        dialog->Close();
    }

    ImGui::EndTabItem();
}

void DiagnoseWindow(File& file)
{
    ImGui::OpenPopup("Uploading File...");

    // Always center this window when appearing
    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

    if (ImGui::BeginPopupModal("Uploading File...", NULL, ImGuiWindowFlags_AlwaysAutoResize))
    {
        file.Diagnose(); // All aggregates will now self diagnose
        
        ImGui::Text("Finished!");

        if (ImGui::Button("OK", ImVec2(120, 0))) { 
            file.runningDiagnosis = false;
            ImGui::CloseCurrentPopup(); 
        }

        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));
        ImGui::PopStyleVar();
        ImGui::EndPopup();
    }
}
