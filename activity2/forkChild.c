#include <stdio.h>
#include <windows.h>

int main(void) {
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    ZeroMemory(&pi, sizeof(pi));
    si.cb = sizeof(si);

    // Command line (resolved via PATH)
    char cmdLine[] = "C:\\Program Files\\WindowsApps\\Microsoft.Paint_11.2511.291.0_x64__8wekyb3d8bbwe\\PaintApp\\mspaint.exe";

    BOOL success = CreateProcess(
        NULL,        // Application name (use PATH)
        cmdLine,     // Command line
        NULL,        // Process security attributes
        NULL,        // Thread security attributes
        FALSE,       // Do not inherit handles
        0,           // Creation flags
        NULL,        // Use parent's environment
        NULL,        // Use parent's current directory
        &si,         // Startup info
        &pi          // Process info
    );

    if (!success) {
        printf("Failed to create process. Error code: %lu\n", GetLastError());
        return 1;
    }

    printf("mspaint.exe launched successfully!\n");

    // Wait until Paint is closed
    WaitForSingleObject(pi.hProcess, INFINITE);

    printf("Child process terminated.\n");

    // Cleanup
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}
