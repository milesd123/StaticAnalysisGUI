#pragma once
#include "file.hpp"
#include "imgui_headers.hpp"

#define HANDBOOK_TAB_TEXT ImGui::SeparatorText("Static Analysis"); \
                    ImGui::Text(" Static Analysis is the process of viewing an executable file without running it, wondering");\
                    ImGui::Text(" about it's functionality. Executables are any file that can run on your computer, and "); \
                    ImGui::Text(" malware is an executable with malicious intent(stealing passwords, locking hard drives for ransom, botnetting)"); \
                    ImGui::Text(" We can safely view many of the following properties to learn more about a file:"); \
                    ImGui::SeparatorText("Basic File Information"); \
                    ImGui::Text(" Even with looking at the file extension, the binary representation of a file may differ in functionality."); \
                    ImGui::Text(" Some files may also have no extension, and we would like to view charachteristics about the file in more detail,"); \
                    ImGui::Text(" including what the real filetype is, what libraries it will use, and its various sizes in memory. Malware may"); \
                    ImGui::Text(" hide itself by using a different file extension, or using a packer to compress its instructions so that"); \
                    ImGui::Text(" static analysis tools will not reveal much. This will result in a much larger *Virtual Memory Size* than *Physical"); \
                    ImGui::Text(" Memory Size*."); \
                    ImGui::SeparatorText("Imported Libraries & Strings"); \
                    ImGui::Text(" Strings are human readable text inside of executables. They are typically used for functions like printing(example: Hello World!)"); \
                    ImGui::Text(" Strings can also hint any dynamically resolved libraries common to c and c++ applications. Strings may also indicate"); \
                    ImGui::Text(" filenames, ip addresses, and other things that hint to a programs functionality."); \
                    ImGui::Text(" Imported libraries are separate code that an executable uses but doesnt include in itself. These libraries"); \
                    ImGui::Text(" also help indicate what the malware or executable "); \
                    ImGui::SeparatorText("File Hashes & VirusTotal"); \
                    ImGui::Text(" Hashing is the process of taking an input and using a formula to create an output, such that"); \
                    ImGui::Text(" we cannot(with high certainty) get that same output from a different input. Virus total is an"); \
                    ImGui::Text(" index that holds the hash outputs of many well known malicious executables. By uploading"); \
                    ImGui::Text(" our file's hash to VT, we can verify that it may not be malware, but newer malware could have a"); \
                    ImGui::Text(" hash that is not registered in VT, so we must be careful still."); \
                    ImGui::EndTabItem();

// retrieve the filename via the file dialog
void GetFileViaButton(File&);

void DiagnoseWindow(File&);

