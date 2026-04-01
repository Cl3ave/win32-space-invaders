#include "game.h"

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
    const wchar_t CLASS_NAME[] = L"Sample Window Class";

    WNDCLASSEX wc = { 0 };
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassEx(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        L"Space Invaders x86",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (hwnd == NULL)
    {
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);

    RECT rect;
    GetClientRect(hwnd, &rect);
    int w = rect.right - rect.left;
    int h = rect.bottom - rect.top;

    InitializeRender(hwnd, w, h);
    InitializeGame();

    LARGE_INTEGER freq;
    LARGE_INTEGER lastTime;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&lastTime);
    double accumulator = 0;
    const double dt = 1.0 / 60.0;

    MSG msg = { 0 };
    while (1)
    {
        LARGE_INTEGER currentTime;
        QueryPerformanceCounter(&currentTime);
        double frameTime =
            (double)(currentTime.QuadPart - lastTime.QuadPart)
            / (double)freq.QuadPart;
        lastTime = currentTime;
        accumulator += frameTime;

        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) > 0)
        {
            if (msg.message == WM_QUIT)
                return 0;

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        if (GAMESTATE == GAME_OVER)
        {
            wchar_t buffer[256];
            swprintf(buffer, 256, L"You Lost On Wave %d!", wave.currentWave);
            int result = MessageBox(hwnd, L"Restart", buffer, MB_OKCANCEL | MB_TOPMOST);

            if (result == IDOK)
            {
                QueryPerformanceCounter(&lastTime);
                Restart();
            }
            else if (result == IDCANCEL)
            {
                break;
            }

            continue;
        }

        while (accumulator >= dt)
        {
            GameLoop(1.f / 60.f);
            accumulator -= dt;
        }

        Render();

        InvalidateRect(hwnd, NULL, FALSE);
    }

    Clear();
    return 0;
}