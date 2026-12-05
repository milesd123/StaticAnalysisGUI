#pragma once
#include "file.hpp"
#include "imgui_headers.hpp"
// Retrieve the filename via the file dialog
void GetFileViaButton(File&);

void DiagnoseWindow(File&);

// Text block #defines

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

#define STRINGS_TAB_TEXT \
                    ImGui::SeparatorText("What to Look For:"); \
                    ImGui::SeparatorText("URLs, Domains, and IP Addresses"); \
                    ImGui::TextWrapped("They indicate external servers, websites, or network endpoints that the program connects to or references. Look for unfamiliar locations or IP addresses (http://, 192.268.0.1, etc)."); \
                    ImGui::SeparatorText("File Paths and Filenames"); \
                    ImGui::TextWrapped("Reveals which files and directories the program accesses. Look for references to sensitive directories, temporary folders, system files, or unexpected executables."); \
                    ImGui::SeparatorText("Commands and Shell Instructions"); \
                    ImGui::TextWrapped("Commands such as cmd.exe, powershell, bash, curl, and wget may indicate that the program executes system commands, launches other programs, or downloads files."); \
                    ImGui::SeparatorText("System Libraries and API Functions"); \
                    ImGui::TextWrapped("References to system functions can provide clues about program capabilities. Look for functions associated with process creation, memory manipulation, file access, and networking."); \
                    ImGui::SeparatorText("Credentials and Authentication"); \
                    ImGui::TextWrapped("Terms such as password, token, api_key, Authorization, and login may indicate authentication functionality or references to sensitive information."); \
                    ImGui::SeparatorText("Error Messages and Debug Information"); \
                    ImGui::TextWrapped("Logging statements, error messages, and debugging information can reveal internal operations, program components, and referenced services."); \
                    ImGui::Separator(); \

#define IMPORTS_TAB_ELF  ImGui::SeparatorText("Common Linux Libraries"); \
    ImGui::TextWrapped("libc.so - The standard C library, commonly glibc on Linux. Provides fundamental functionality such as file operations, memory allocation, process management, and system call wrappers."); \
    ImGui::TextWrapped("libstdc++.so - The GNU C++ standard library. Provides C++ functionality including strings, containers, streams, and other standard library components."); \
    ImGui::TextWrapped("libpthread.so - Historically provided POSIX threading functionality. On modern glibc systems, pthread functionality is integrated into libc, although older binaries may still list this dependency."); \
    ImGui::TextWrapped("libm.so - Provides mathematical functions such as trigonometry, logarithms, and other numerical operations."); \
    ImGui::TextWrapped("libdl.so - Traditionally provides dynamic library loading functionality, allowing programs to load libraries and resolve symbols at runtime."); \
    ImGui::SeparatorText("Libraries with Sensitive Capabilities"); \
    ImGui::TextWrapped("libcurl.so - Provides network communication using protocols such as HTTP, HTTPS, and FTP. May indicate that a program communicates with remote servers or transfers files."); \
    ImGui::TextWrapped("libssl.so / libcrypto.so - OpenSSL libraries providing encryption, hashing, TLS communication, and other cryptographic operations."); \
    ImGui::TextWrapped("libpam.so - Provides Pluggable Authentication Modules. Used by Linux applications and services to interact with system authentication mechanisms."); \
    ImGui::TextWrapped("libcap.so - Provides functionality for inspecting and managing Linux process capabilities. Capabilities divide traditionally root-only privileges into more specific permissions."); \
    ImGui::TextWrapped("libpcap.so - Provides packet capture functionality. Used by network analyzers and monitoring tools, but can also be relevant when investigating software that observes network traffic."); \
    ImGui::TextWrapped("libselinux.so - Provides access to SELinux security features and policy-related functionality."); \
    ImGui::TextWrapped("libudev.so / libkmod.so - Provide functionality for interacting with device information and kernel module management. Investigate programs that interact with hardware or kernel components."); \
    ImGui::TextWrapped("libmount.so - Provides functionality for working with mounted filesystems. Mount and unmount operations can require elevated permissions."); \
    ImGui::SeparatorText("How to Investigate"); \
    ImGui::TextWrapped("Look for functionality associated with process creation (fork, execve, system), process inspection (ptrace), permission changes (setuid, setgid), and memory protection changes (mmap, mprotect)."); \
    ImGui::TextWrapped("Network-related functions such as socket, connect, bind, send, and recv may indicate communication with other systems."); \
    ImGui::TextWrapped("Dynamic loading functions such as dlopen and dlsym can allow a program to load additional libraries or resolve functions at runtime, potentially making static analysis more difficult."); \
    ImGui::TextWrapped("Important: Running as root or possessing specific Linux capabilities can grant access to sensitive operations. Importing a library does not grant those permissions by itself. Actual permissions depend on the process, user, Linux capabilities, and security policies.");

#define IMPORTS_TAB_PE ImGui::SeparatorText("Common Windows Libraries"); \
                    ImGui::TextWrapped("KERNEL32.dll - Provides fundamental Windows functionality, including file operations, memory management, process creation, and thread management."); \
                    ImGui::TextWrapped("USER32.dll / GDI32.dll - Provide Windows graphical interface functionality, including windows, keyboard input, mouse input, and graphics."); \
                    ImGui::TextWrapped("MSVCRT.dll / VCRUNTIME / UCRT - C and C++ runtime libraries. Commonly used for memory allocation, standard IO, and other language features."); \
                    ImGui::TextWrapped("SHELL32.dll / OLE32.dll - Provide Windows shell functionality and COM support."); \
                    ImGui::SeparatorText("Libraries with Sensitive Capabilities"); \
                    ImGui::TextWrapped("ADVAPI32.dll - Provides access to the Windows registry, security tokens, service management, and security-related functions. Investigate programs that modify security settings or create system services."); \
                    ImGui::TextWrapped("NTDLL.dll - Provides lower-level Windows Native API functionality. Can be used for process, thread, and memory operations that interact more directly with Windows internals."); \
                    ImGui::TextWrapped("WS2_32.dll - Provides Windows socket networking. Look for functions such as socket, connect, send, and recv, which may indicate network communication."); \
                    ImGui::TextWrapped("WINHTTP.dll / WININET.dll - Provide HTTP and internet communication functionality. May indicate that a program communicates with remote servers or downloads data."); \
                    ImGui::TextWrapped("CRYPT32.dll / BCRYPT.dll / NCRYPT.dll - Provide cryptographic and certificate functionality. Can be used for encryption, decryption, hashing, and certificate verification."); \
                    ImGui::TextWrapped("SETUPAPI.dll - Provides functionality for device installation and configuration. May be relevant when investigating software that interacts with hardware or device drivers."); \
                    ImGui::SeparatorText("How to Investigate"); \
                    ImGui::TextWrapped("Pay particular attention to imports associated with process manipulation, remote memory access, service creation, registry modification, and network communication."); \
                    ImGui::TextWrapped("For example: OpenProcess, WriteProcessMemory, and CreateRemoteThread can be used in process injection techniques. They are also used by legitimate debuggers and security tools."); \
                    ImGui::TextWrapped("Important: Imported libraries do not prove that a program uses every available function, nor do they grant additional privileges. Actual capabilities depend on the functions called and the permissions of the running process.");


