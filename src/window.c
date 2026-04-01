#include "window.h"
#include "game.h"

unsigned int width = 0;
unsigned int height = 0;
HDC memDC = NULL;
HBITMAP memBM = NULL;
HBITMAP oldBM = NULL;

void InitializeRender(HWND hwnd ,int w, int h)
{
    width = w;
    height = h;

    HDC hdc = GetDC(hwnd);
    memDC = CreateCompatibleDC(hdc);
    memBM = CreateCompatibleBitmap(hdc, w, h);
    oldBM = (HBITMAP)SelectObject(memDC, memBM);
    ReleaseDC(hwnd, hdc);
}

void Render()
{
    PatBlt(memDC, 0, 0, width, height, BLACKNESS);

    HBRUSH bgBrush = CreateSolidBrush(RGB(25, 25, 25));
    FillRect(memDC, &GameVisualRect, bgBrush);
    DeleteObject(bgBrush);

    if (playerBullet.available)
    {
        HBRUSH pbBrush = CreateSolidBrush(RGB(0, 255, 255));
        FillRect(memDC, &playerBullet.rect, pbBrush);
        DeleteObject(pbBrush);
    }

    HBRUSH ebBrush = CreateSolidBrush(RGB(255, 0, 0));
    for (int i = 0; i < ENEMYBULLETBUFFERSIZE; i++)
    {
        if (enemyBulletBuffer[i].available)
            FillRect(memDC, &enemyBulletBuffer[i].rect, ebBrush);
    }
    DeleteObject(ebBrush);

    HBRUSH eBrush = CreateSolidBrush(RGB(100, 100, 100));
    for (int i = 0; i < wave.row * wave.column; i++)
    {
        if(!wave.enemies[i].destroyed)
            FillRect(memDC, &wave.enemies[i].rect, eBrush);
    }
    DeleteObject(eBrush);

    HBRUSH pBrush = CreateSolidBrush(RGB(0, 255, 0));
    FillRect(memDC, &player.rect, pBrush);
    DeleteObject(pBrush);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_SIZE:
        width = LOWORD(lParam);
        height = HIWORD(lParam);


        if (memBM)
        {
            SelectObject(memDC, oldBM);
            DeleteObject(memBM);
        }

        HDC hdc = GetDC(hwnd);
        memBM = CreateCompatibleBitmap(hdc, width, height);
        oldBM = (HBITMAP)SelectObject(memDC, memBM);
        SelectObject(memDC, memBM);
        ReleaseDC(hwnd, hdc);

        OnResize(width, height);

        return 0;
    case WM_CLOSE:
        if (MessageBox(hwnd, L"Are you gay ?", L"Space Invaders x86", MB_OKCANCEL) == IDOK)
        {
            DestroyWindow(hwnd);
        }
        return 0;
    case WM_DESTROY:
        SelectObject(memDC, oldBM);
        DeleteObject(memBM);
        DeleteDC(memDC);

        PostQuitMessage(0);
        return 0;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        BitBlt(hdc, 0, 0, width, height, memDC, 0, 0, SRCCOPY);

        EndPaint(hwnd, &ps);
    }
    return 0;
    case WM_KEYDOWN:
    {

    }
    return 0;
    case WM_KEYUP:
    {

    }
    return 0;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}