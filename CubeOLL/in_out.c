#include "cube.h"
#include < string.h >
static HWND g_hWnd = NULL;
static HANDLE g_threadHandle = NULL;
static int g_corner[4] = { 0 };
static int g_line[4] = { 0 };
static volatile LONG g_windowReady = 0;
static char g_formula[128] = { 0 };

static INIT_ONCE g_lockInitOnce = INIT_ONCE_STATIC_INIT;
static CRITICAL_SECTION g_stateLock;

static BOOL CALLBACK InitStateLockCallback(PINIT_ONCE initOnce, PVOID parameter, PVOID* context) {
    (void)initOnce;
    (void)parameter;
    (void)context;
    InitializeCriticalSection(&g_stateLock);
    return TRUE;
}

static void EnsureStateLock(void) {
    InitOnceExecuteOnce(&g_lockInitOnce, InitStateLockCallback, NULL, NULL);
}

static LRESULT CALLBACK CubeWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        int localCorner[4] = { 0 };
        int localLine[4] = { 0 };
        char localFormula[128] = { 0 }; // 新增：接收公式快照
        EnsureStateLock();
        EnterCriticalSection(&g_stateLock);
        for (int i = 0; i < 4; i++) {
            localCorner[i] = g_corner[i];
            localLine[i] = g_line[i];
        }
        strncpy(localFormula, g_formula, sizeof(localFormula) - 1);
        localFormula[sizeof(localFormula) - 1] = '\0';
        LeaveCriticalSection(&g_stateLock);

        int cell = 56;
        int gap = 4;
        int ox = 60, oy = 60;
        int barT = 8;
        int barLen = 40;
        int barOff = 12;

        HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));
        HBRUSH whiteBrush = CreateSolidBrush(RGB(255, 255, 255));
        HPEN borderPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));

        RECT clientRect;
        GetClientRect(hwnd, &clientRect);
        FillRect(hdc, &clientRect, whiteBrush);

        HGDIOBJ oldPen = SelectObject(hdc, borderPen);
        HGDIOBJ oldBrush = SelectObject(hdc, whiteBrush);

        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                RECT rc = { ox + c * cell, oy + r * cell,
                            ox + (c + 1) * cell, oy + (r + 1) * cell };
                Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
            }
        }

        RECT centerRc = { ox + cell + gap, oy + cell + gap,
                          ox + 2 * cell - gap, oy + 2 * cell - gap };
        FillRect(hdc, &centerRc, blackBrush);

        int cRow[4] = { 0, 0, 2, 2 };
        int cCol[4] = { 0, 2, 0, 2 };
        int lRow[4] = { 0, 1, 2, 1 };
        int lCol[4] = { 1, 0, 1, 2 };

        for (int i = 0; i < 4; i++) {
            int r = cRow[i], c = cCol[i];
            if (localCorner[i] == 0) {
                RECT rc = { ox + c * cell + gap, oy + r * cell + gap,
                            ox + (c + 1) * cell - gap, oy + (r + 1) * cell - gap };
                FillRect(hdc, &rc, blackBrush);
            }
            else {
                int isSideBar = ((localCorner[i] == 1 && (i == 0 || i == 3)) ||
                    (localCorner[i] == 2 && (i == 1 || i == 2)));
                RECT bar;
                if (isSideBar) {
                    if (i == 0 || i == 2) {
                        bar.left = ox - barOff - barT;
                        bar.right = ox - barOff;
                    }
                    else {
                        bar.left = ox + 3 * cell + barOff;
                        bar.right = ox + 3 * cell + barOff + barT;
                    }
                    bar.top = oy + r * cell + (cell - barLen) / 2;
                    bar.bottom = bar.top + barLen;
                }
                else {
                    if (i == 0 || i == 1) {
                        bar.top = oy - barOff - barT;
                        bar.bottom = oy - barOff;
                    }
                    else {
                        bar.top = oy + 3 * cell + barOff;
                        bar.bottom = oy + 3 * cell + barOff + barT;
                    }
                    bar.left = ox + c * cell + (cell - barLen) / 2;
                    bar.right = bar.left + barLen;
                }
                FillRect(hdc, &bar, blackBrush);
            }
        }

        for (int i = 0; i < 4; i++) {
            int r = lRow[i], c = lCol[i];
            if (localLine[i] == 0) {
                RECT rc = { ox + c * cell + gap, oy + r * cell + gap,
                            ox + (c + 1) * cell - gap, oy + (r + 1) * cell - gap };
                FillRect(hdc, &rc, blackBrush);
            }
            else {
                RECT bar;
                if (i == 0) {
                    bar.left = ox + c * cell + (cell - barLen) / 2;
                    bar.right = bar.left + barLen;
                    bar.top = oy - barOff - barT;
                    bar.bottom = oy - barOff;
                }
                else if (i == 2) {
                    bar.left = ox + c * cell + (cell - barLen) / 2;
                    bar.right = bar.left + barLen;
                    bar.top = oy + 3 * cell + barOff;
                    bar.bottom = oy + 3 * cell + barOff + barT;
                }
                else if (i == 1) {
                    bar.left = ox - barOff - barT;
                    bar.right = ox - barOff;
                    bar.top = oy + r * cell + (cell - barLen) / 2;
                    bar.bottom = bar.top + barLen;
                }
                else {
                    bar.left = ox + 3 * cell + barOff;
                    bar.right = ox + 3 * cell + barOff + barT;
                    bar.top = oy + r * cell + (cell - barLen) / 2;
                    bar.bottom = bar.top + barLen;
                }
                FillRect(hdc, &bar, blackBrush);
            }
        }
        if (localFormula[0] != '\0') {
            wchar_t wFormula[128] = { 0 };
            int converted = MultiByteToWideChar(CP_UTF8, 0, localFormula, -1, wFormula, 128);
            if (converted <= 0) {
                MultiByteToWideChar(CP_ACP, 0, localFormula, -1, wFormula, 128);
            }
            RECT formulaRc = { 16, oy + 3 * cell + barOff + barT + 14,
                               clientRect.right - 16, clientRect.bottom - 10 };
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(0, 0, 0));
            DrawTextW(hdc, wFormula, -1, &formulaRc, DT_CENTER | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        }
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(blackBrush);
        DeleteObject(whiteBrush);
        DeleteObject(borderPen);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DESTROY:
        EnsureStateLock();
        EnterCriticalSection(&g_stateLock);
        g_hWnd = NULL;
        LeaveCriticalSection(&g_stateLock);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static DWORD WINAPI CubeWindowThread(LPVOID lpParam) {
    (void)lpParam;

    WNDCLASSW wc = { 0 };
    wc.lpfnWndProc = CubeWndProc;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.lpszClassName = L"CubeOLLWindow";
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        L"CubeOLLWindow",
        L"OLL 图形预览",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 305, 330,
        NULL, NULL, wc.hInstance, NULL
    );

    EnsureStateLock();
    EnterCriticalSection(&g_stateLock);
    g_hWnd = hwnd;
    LeaveCriticalSection(&g_stateLock);

    if (hwnd) {
        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);
    }
    InterlockedExchange(&g_windowReady, 1);

    if (!hwnd) {
        return 1;
    }

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    EnterCriticalSection(&g_stateLock);
    if (g_hWnd == hwnd) {
        g_hWnd = NULL;
    }
    LeaveCriticalSection(&g_stateLock);
    return 0;
}

int mygetch(void) {
    return _getch();
}

int ReadFromText(int line, FILE* fp) {
    int i;
    int Nline = 0;
    extern int CLCornerNum, CLLineNum;
    if (fp == NULL) {
        printf("无法打开公式文件。\n");
        return -1;
    }
    rewind(fp);
    for (i = 0; i < line; i++) {
        if (fscanf(fp, "%d %d %d", &Nline, &CLCornerNum, &CLLineNum) != 3) {
            printf("在第 %d 行前遇到文件尾或格式错误。\n", line);
            return -1;
        }
    }
    //printf("%d: %d %d\n", Nline, CLCornerNum, CLLineNum);
    return 0;
}

void SetDisplayFormula(const char* formula) {
    EnsureStateLock();
    EnterCriticalSection(&g_stateLock);
    if (formula == NULL || formula[0] == '\0') {
        g_formula[0] = '\0';
    }
    else {
        strncpy(g_formula, formula, sizeof(g_formula) - 1);
        g_formula[sizeof(g_formula) - 1] = '\0';
    }
    HWND targetWnd = g_hWnd;
    LeaveCriticalSection(&g_stateLock);

    if (targetWnd && IsWindow(targetWnd)) {
        InvalidateRect(targetWnd, NULL, TRUE);
    }
}

void dis(int a[], int b[]) {
    EnsureStateLock();
    EnterCriticalSection(&g_stateLock);
    for (int i = 0; i < 4; i++) {
        g_corner[i] = a[i];
        g_line[i] = b[i];
    }
    HWND targetWnd = g_hWnd;
    HANDLE existingThread = g_threadHandle;
    LeaveCriticalSection(&g_stateLock);

    if (!targetWnd) {
        if (existingThread) {
            WaitForSingleObject(existingThread, INFINITE);
            EnterCriticalSection(&g_stateLock);
            if (g_threadHandle == existingThread) {
                CloseHandle(g_threadHandle);
                g_threadHandle = NULL;
            }
            LeaveCriticalSection(&g_stateLock);
        }

        InterlockedExchange(&g_windowReady, 0);
        HANDLE newThread = CreateThread(NULL, 0, CubeWindowThread, NULL, 0, NULL);
        if (!newThread) {
            printf("创建图形窗口线程失败。\n");
            return;
        }

        EnterCriticalSection(&g_stateLock);
        g_threadHandle = newThread;
        LeaveCriticalSection(&g_stateLock);

        while (InterlockedCompareExchange(&g_windowReady, 0, 0) == 0) {
            Sleep(10);
        }

        EnterCriticalSection(&g_stateLock);
        targetWnd = g_hWnd;
        LeaveCriticalSection(&g_stateLock);
    }

    if (targetWnd) {
        InvalidateRect(targetWnd, NULL, TRUE);
    }
}

void ShutdownDisplay(void) {
    EnsureStateLock();

    EnterCriticalSection(&g_stateLock);
    HWND targetWnd = g_hWnd;
    HANDLE threadHandle = g_threadHandle;
    g_threadHandle = NULL;
    LeaveCriticalSection(&g_stateLock);

    if (targetWnd && IsWindow(targetWnd)) {
        PostMessageW(targetWnd, WM_CLOSE, 0, 0);
    }

    if (threadHandle) {
        WaitForSingleObject(threadHandle, 5000);
        CloseHandle(threadHandle);
    }

    DeleteCriticalSection(&g_stateLock);
    //g_lockInitialized = 0; // 若需保留，可改用独立状态标志或仅在程序退出时调用一次
}

    //// 顺带保留一份简化的字符图在控制台，方便对照记录
    //typedef char SArCh[4];
    //SArCh c1, c2, c3, l1, l2;
    //for (int i = 0; i < 4; i++) {
    //    c1[i] = l1[i] = '*';
    //    c2[i] = c3[i] = l2[i] = '.';
    //    if (a[i] == 0) c1[i] = 'O';
    //    else if ((a[i] == 1 && (i == 0 || i == 3)) || (a[i] == 2 && (i == 1 || i == 2))) c2[i] = '|';
    //    else if (i == 0 || i == 1) c3[i] = '_';
    //    else c3[i] = '-';

    //    if (b[i] == 0) l1[i] = 'O';
    //    else if (i == 0) l2[i] = '_';
    //    else if (i == 2) l2[i] = '-';
    //    else l2[i] = '|';
    //}
    //printf(" %c%c%c\n", c3[0], l2[0], c3[1]);
    //printf("%c%c%c%c%c\n", c2[0], c1[0], l1[0], c1[1], c2[1]);
    //printf("%c%cO%c%c\n", l2[1], l1[1], l1[3], l2[3]);
    //printf("%c%c%c%c%c\n", c2[2], c1[2], l1[2], c1[3], c2[3]);
    //printf(" %c%c%c\n", c3[2], l2[2], c3[3]);
