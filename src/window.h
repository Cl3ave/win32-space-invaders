#ifndef WINDOW_H
#define WINDOW_H

#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

extern unsigned int width;
extern unsigned int height;
extern HDC memDC;
extern HBITMAP memBM;
extern HBITMAP oldBM;

void InitializeRender(HWND hwnd, int w, int h);
void Render();
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

#endif