#include "windows.h"

#include "stdio.h"
#include "stdlib.h"

#include "strings.h"

#include "brunprint.h"

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\User32.Lib")

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\ntstc_msvcrt.lib")

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\ntstc_libcmt.lib")

#pragma comment(lib, "./brunprint.lib")


static LRESULT CALLBACK WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
    {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    
	return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}


int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevious, PWSTR comLine, int nShow)
{
	
	str className = "hello window class";
	
	int classNameL = strLength(className);
	
	const PCWSTR wClassName = (PCWSTR)calloc(
		classNameL,
		sizeof(PCWSTR)
	);
	
	mbstowcs_s(
		NULL,
		wClassName,
		classNameL,
		className,
		_TRUNCATE
	);
	
	//LPSTR comLine = GetCommandLineA();
	
	WNDCLASS wc = {0};
	
	wc.lpfnWndProc   = &WndProc;
	wc.hInstance     = hInstance = GetModuleHandle(NULL);
	wc.lpszClassName = wClassName;
	
	RegisterClassW(&wc);
	
	HWND hwnd = CreateWindowExW(
		0,
		wClassName,
		L"this is a window.",
		WS_OVERLAPPEDWINDOW,

	
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		800,		// width
		300,		// height

		NULL,       // Parent window    
		NULL,       // Menu
		hInstance,  // Instance handle
		NULL        // Additional application data
    );
	
	if (hwnd == NULL)
	{
		return -1;
	}
	
	ShowWindow(
		hwnd,
		nShow
	);
	
	MSG msg = {};
	
	while (GetMessageW(&msg,NULL,0,0) > 0)
	{
		printHW(hwnd);
		
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}
	
	DestroyWindow(hwnd);
	
	hwnd = NULL;
	
	return (int)(msg.wParam);
}