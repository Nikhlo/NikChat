#include <Windows.h>
#include <jdbc/cppconn/driver.h>
#include <jdbc/cppconn/resultset.h>
#include <jdbc/cppconn/exception.h>
#include "resource.h"
#include "NikChatDefinition.h"

using namespace sql;

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR args, int ncmdshow) {
	WNDCLASS SoftwareMainClass = NewWindowClass((HBRUSH)COLOR_WINDOW, LoadCursor(NULL, IDC_ARROW), hInst, LoadIcon(hInst, MAKEINTRESOURCE(IDI_ICON1)), L"MainWindowClass", SoftwareMainProcedure);
	if (!RegisterClassW(&SoftwareMainClass)) {
		return -1;
	}
	MSG SoftwareMainMessage = { 0 };

	CreateWindow(L"MainWindowClass", L"NikChat", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 0, 0, 1920, 1080, NULL, NULL, NULL, NULL);

	while (GetMessage(&SoftwareMainMessage, NULL, NULL, NULL)) {
		TranslateMessage(&SoftwareMainMessage);
		DispatchMessage(&SoftwareMainMessage);
	}
	return 0;
}

WNDCLASS NewWindowClass(HBRUSH BGColor, HCURSOR Cursor, HINSTANCE hInst, HICON Icon, LPCWSTR Name, WNDPROC Procedure) {
	WNDCLASS w = { 0 };
	w.hCursor = Cursor;
	w.hIcon = Icon;
	w.hInstance = hInst;
	w.lpszClassName = Name;
	w.hbrBackground = BGColor;
	w.lpfnWndProc = Procedure;

	return w;
}

LRESULT CALLBACK SoftwareMainProcedure(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp) {
	switch (msg)
	{
	case WM_COMMAND:
		switch (wp)
		{
		case MenuClicked:
			MessageBoxA(hWnd, "clicked", "menu", MB_OK);
		case ButtonClicked:
			/*GetWindowTextA(hEdit, text, 100);
			SetWindowTextA(hStstic, text);
			MessageBoxA(hWnd, "clicked", "button", MB_OK);*/
			Driver* driver;
			Connection* conn;
			Statement* stmt;
			ResultSet* res;

			driver = get_driver_instance();
			conn = driver->connect("tcp://localhost:8888", "root", "root");
			conn->setSchema("NikChat");
			stmt = conn->createStatement();
			res = stmt->executeQuery("SELECT * FROM `users`");
		default: break;
		}
		break;
	case WM_CREATE:
		MainWindAddWidgets(hWnd);
		MainWindAddMenu(hWnd);
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	default:
		return DefWindowProc(hWnd, msg, wp, lp);
	}
}

void MainWindAddWidgets(HWND hWnd) {
	hStstic = CreateWindowA("static", "Text", WS_VISIBLE | WS_CHILD, 0, 0, 200, 15, hWnd, NULL, NULL, NULL);
	hEdit = CreateWindowA("edit", "Text", WS_VISIBLE | WS_CHILD, 0, 16, 200, 15, hWnd, NULL, NULL, NULL);
	CreateWindowA("button", "Text", WS_VISIBLE | WS_CHILD, 0, 32, 100, 30, hWnd, (HMENU)ButtonClicked, NULL, NULL);
}

void MainWindAddMenu(HWND hWnd) {
	HMENU RootMenu = CreateMenu();
	HMENU SubMenu = CreateMenu();

	AppendMenu(RootMenu, MF_POPUP, (UINT_PTR)SubMenu, L"Контакты");
	AppendMenu(SubMenu, MF_STRING, MenuClicked, L"Добавить контакт");

	SetMenu(hWnd, RootMenu);
	SetMenu(hWnd, SubMenu);
}