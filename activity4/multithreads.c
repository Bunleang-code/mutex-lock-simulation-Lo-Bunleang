#include <windows.h>
#include <stdio.h>

DWORD WINAPI ThreadFunc(LPVOID lpParam) {
    int id = *(int*)lpParam;
    printf("Thread %d started (TID=%lu)\n", id, GetCurrentThreadId());
    Sleep(30000);   // keep thread alive for visualization
    printf("Thread %d finished\n", id);
    return 0;
}

int main() {
    HANDLE threads[10];
    int ids[10] = {1, 2, 3, 4, 5,6,7,8,9,10};

    for (int i = 0; i < 10; i++) {
        threads[i] = CreateThread(
            NULL,            // default security
            0,               // default stack size
            ThreadFunc,      // thread function
            &ids[i],         // parameter
            0,               // run immediately
            NULL             // thread ID (optional)
        );
    }

    WaitForMultipleObjects(5, threads, TRUE, INFINITE);

    for (int i = 0; i < 5; i++)
        CloseHandle(threads[i]);

    printf("All threads completed.\n");
    return 0;
}
