#pragma once
#include <Windows.h>

#define MenuClicked		1
#define ButtonClicked		2

char* text;

HWND hStstic;
HWND hEdit;

LRESULT CALLBACK SoftwareMainProcedure(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp);
WNDCLASS NewWindowClass(HBRUSH BGColor, HCURSOR Cursor, HINSTANCE hInst, HICON Icon, LPCWSTR Name, WNDPROC Procedure);

void MainWindAddWidgets(HWND hWnd);
void MainWindAddMenu(HWND hWnd);