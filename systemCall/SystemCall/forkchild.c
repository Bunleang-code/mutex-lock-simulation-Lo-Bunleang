#include <stdio.h>
#include <windows.h>

int main(void) {
    STARTUPINFO si = {0};
    PROCESS_INFORMATION pi = {0};

    si.cb = sizeof(si);

    // Launch mspaint.exe as a child process
    BOOL success = CreateProcess(
        NULL,                                // Application name
        "C:\\Program Files\\WindowsApps\\Microsoft.Paint_11.2509.441.0_x64__8wekyb3d8bbwe\\PaintApp\\mspaint.exe", // Command line
        NULL,                                // Process handle not inheritable
        NULL,                                // Thread handle not inheritable
        FALSE,                               // Handle inheritance disabled
        0,                                   // No creation flags
        NULL,                                // Use parent's environment
        NULL,                                // Use parent's current directory
        &si,                                 // Pointer to STARTUPINFO
        &pi                                  // Pointer to PROCESS_INFORMATION
    );
    
    if (!success) {
        fprintf(stderr, "Failed to create process.\n");
        return -1;
    }

    // Wait for the child process to finish
    WaitForSingleObject(pi.hProcess, INFINITE);
    printf("Child process completed.\n");

    // Clean up handles
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

}
