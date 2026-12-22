#include "cube.h"

static HWND g_hWnd = NULL;
static int g_corner[4] = { 0 };
static int g_line[4] = { 0 };
static int g_windowReady = 0;

// 窗口绘制回调函数
static LRESULT CALLBACK CubeWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        int cell = 56;          // 每个小格的边长（像素）
        int gap = 4;            // 黑块内边距
        int ox = 60, oy = 60;   // 九宫格左上角偏移
        int barT = 8;           // 外侧黑条的厚度
        int barLen = 40;        // 外侧黑条的长度
        int barOff = 12;        // 黑条距离九宫格边框的距离

        HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));
        HBRUSH whiteBrush = CreateSolidBrush(RGB(255, 255, 255));
        HPEN borderPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));

        // 1. 清空背景为纯白
        RECT clientRect;
        GetClientRect(hwnd, &clientRect);
        FillRect(hdc, &clientRect, whiteBrush);

        SelectObject(hdc, borderPen);
        SelectObject(hdc, whiteBrush);

        // 2. 画 3x3 基础网格
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                RECT rc = { ox + c * cell, oy + r * cell,
                            ox + (c + 1) * cell, oy + (r + 1) * cell };
                Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
            }
        }

        // 3. 中心格固定为黑色
        RECT centerRc = { ox + cell + gap, oy + cell + gap,
                          ox + 2 * cell - gap, oy + 2 * cell - gap };
        FillRect(hdc, &centerRc, blackBrush);

        // 角块对应的网格坐标 (row, col): 0=左上, 1=右上, 2=左下, 3=右下
        int cRow[4] = { 0, 0, 2, 2 };
        int cCol[4] = { 0, 2, 0, 2 };
        // 棱块对应的网格坐标 (row, col): 0=上, 1=左, 2=下, 3=右
        int lRow[4] = { 0, 1, 2, 1 };
        int lCol[4] = { 1, 0, 1, 2 };

        // 4. 绘制 4 个角块
        for (int i = 0; i < 4; i++) {
            int r = cRow[i], c = cCol[i];
            if (g_corner[i] == 0) {
                RECT rc = { ox + c * cell + gap, oy + r * cell + gap,
                            ox + (c + 1) * cell - gap, oy + (r + 1) * cell - gap };
                FillRect(hdc, &rc, blackBrush);
            }
            else {
                // 复用原代码里的方向判断规则，绘制外侧短黑条
                int isSideBar = ((g_corner[i] == 1 && (i == 0 || i == 3)) ||
                    (g_corner[i] == 2 && (i == 1 || i == 2)));
                RECT bar;
                if (isSideBar) {
                    if (i == 0 || i == 2) { // 左侧竖条
                        bar.left = ox - barOff - barT;
                        bar.right = ox - barOff;
                    }
                    else {                // 右侧竖条
                        bar.left = ox + 3 * cell + barOff;
                        bar.right = ox + 3 * cell + barOff + barT;
                    }
                    bar.top = oy + r * cell + (cell - barLen) / 2;
                    bar.bottom = bar.top + barLen;
                }
                else {
                    if (i == 0 || i == 1) { // 上方横条
                        bar.top = oy - barOff - barT;
                        bar.bottom = oy - barOff;
                    }
                    else {                // 下方横条
                        bar.top = oy + 3 * cell + barOff;
                        bar.bottom = oy + 3 * cell + barOff + barT;
                    }
                    bar.left = ox + c * cell + (cell - barLen) / 2;
                    bar.right = bar.left + barLen;
                }
                FillRect(hdc, &bar, blackBrush);
            }
        }

        // 5. 绘制 4 个棱块
        for (int i = 0; i < 4; i++) {
            int r = lRow[i], c = lCol[i];
            if (g_line[i] == 0) {
                RECT rc = { ox + c * cell + gap, oy + r * cell + gap,
                            ox + (c + 1) * cell - gap, oy + (r + 1) * cell - gap };
                FillRect(hdc, &rc, blackBrush);
            }
            else {
                RECT bar;
                if (i == 0) {       // 上方横条
                    bar.left = ox + c * cell + (cell - barLen) / 2;
                    bar.right = bar.left + barLen;
                    bar.top = oy - barOff - barT;
                    bar.bottom = oy - barOff;
                }
                else if (i == 2) { // 下方横条
                    bar.left = ox + c * cell + (cell - barLen) / 2;
                    bar.right = bar.left + barLen;
                    bar.top = oy + 3 * cell + barOff;
                    bar.bottom = oy + 3 * cell + barOff + barT;
                }
                else if (i == 1) { // 左侧竖条
                    bar.left = ox - barOff - barT;
                    bar.right = ox - barOff;
                    bar.top = oy + r * cell + (cell - barLen) / 2;
                    bar.bottom = bar.top + barLen;
                }
                else {            // 右侧竖条
                    bar.left = ox + 3 * cell + barOff;
                    bar.right = ox + 3 * cell + barOff + barT;
                    bar.top = oy + r * cell + (cell - barLen) / 2;
                    bar.bottom = bar.top + barLen;
                }
                FillRect(hdc, &bar, blackBrush);
            }
        }

        DeleteObject(blackBrush);
        DeleteObject(whiteBrush);
        DeleteObject(borderPen);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DESTROY:
        g_hWnd = NULL;
        return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

// 在后台线程运行图形窗口的消息循环，避免阻塞控制台按键
static DWORD WINAPI CubeWindowThread(LPVOID lpParam) {
    WNDCLASSA wc = { 0 };
    wc.lpfnWndProc = CubeWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = L"CubeOLLWindow";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&wc);

    g_hWnd = CreateWindowA(
        L"CubeOLLWindow", L"OLL 图形预览",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 305, 330,
        NULL, NULL, wc.hInstance, NULL
    );

    ShowWindow(g_hWnd, SW_SHOW);
    UpdateWindow(g_hWnd);
    g_windowReady = 1;

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}

int mygetch(void) {
    return _getch();
}

int ReadFromText(int line, FILE* fp) {
    //FILE* fptr;
    int i;
    int Nline = 0;
    extern int CLCornerNum, CLLineNum;
    //fp = fopen("actlist.txt", "r");
    if (fp == NULL) {
        printf("Cannot Open file for reading\n");
        return -1;
    }
    for (i = 0; i < line; i++)
        fscanf(fp, "%d %d %d\n", &Nline, &CLCornerNum, &CLLineNum);
    printf("%d: %d %d\n", Nline, CLCornerNum, CLLineNum);
    //fp = fopen("actlist.txt", "r"); fclose(fptr);
    return 0;
}

void dis(int a[], int b[]) {
    for (int i = 0; i < 4; i++) {
        g_corner[i] = a[i];
        g_line[i] = b[i];
    }

    // 第一次调用时创建图形窗口
    if (!g_hWnd) {
        g_windowReady = 0;
        CreateThread(NULL, 0, CubeWindowThread, NULL, 0, NULL);
        while (!g_windowReady) Sleep(10);
    }
    else {
        // 触发窗口重绘
        InvalidateRect(g_hWnd, NULL, TRUE);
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
}