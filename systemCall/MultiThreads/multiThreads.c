#include <windows.h>
#include <stdio.h>

DWORD Sum = 0; /* shared data */

/* Thread function */
DWORD WINAPI Summation(LPVOID Param)
{
    DWORD Upper = *(DWORD*)Param;

    printf("Thread %lu started - calculating sum from 1 to %lu...\n",
           GetCurrentThreadId(), Upper);

    for (DWORD i = 1; i <= Upper; i++) {
        Sum += i;
        Sleep(200); // delay
    }

    printf("Thread %lu completed calculation.\n", GetCurrentThreadId());
    return 0;
}

int main(void)
{
    const int numThreads = 10;   // 🔥 exactly 10 threads
    HANDLE ThreadHandles[numThreads];
    DWORD Params[numThreads];

    printf("Main: Creating %d threads...\n", numThreads);

    for (int i = 0; i < numThreads; i++) {
        Params[i] = i + 1; // each thread calculates sum up to 1, 2, 3, ... 10
        ThreadHandles[i] = CreateThread(
            NULL,
            0,
            Summation,
            &Params[i],
            0,
            NULL
        );

        if (ThreadHandles[i] == NULL) {
            fprintf(stderr, "Error creating thread %d: %d\n", i, GetLastError());
            return 1;
        }

        printf("Main: Created thread %d with param %lu\n", i+1, Params[i]);
    }

    /* Wait for all threads */
    WaitForMultipleObjects(numThreads, ThreadHandles, TRUE, INFINITE);

    /* Close handles */
    for (int i = 0; i < numThreads; i++) {
        CloseHandle(ThreadHandles[i]);
    }

    printf("Main: Final sum = %lu\n", Sum);
    printf("Main: Press Enter to exit...\n");
    getchar();

    return 0;
}