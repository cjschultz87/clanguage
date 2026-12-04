#include "windows.h"

#include "stdio.h"
#include "stdlib.h"

#include "strings.h"

#include "paintf.h"

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\User32.Lib")

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\ntstc_msvcrt.lib")

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\ntstc_libcmt.lib")

#pragma comment(lib, "./paintf.lib")

void errorBox(HWND hwnd, DWORD err)
{
	if (err != 0)
	{
		WCHAR msg[512];
	
		wsprintfW(
			msg,
			L"error %lu",
			err
		);
	
		MessageBoxW(
			hwnd,
			msg,
			L"BMP load error",
			MB_ICONERROR
		);
				
	}
}


static LRESULT CALLBACK WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HBITMAP hBG = NULL;
	
	static HBITMAP hSprite = NULL;
	
	switch (uMsg)
    {
		case WM_CREATE:
			hBG = loadBMPv5(L"./bitmap/background.bmp");
			
			if (hBG == NULL)
			{
				errorBox(
					hwnd,
					-1
				);
			}
			
			DWORD err = GetLastError();
			
			errorBox(
				hwnd,
				err
			);
			
			hSprite = loadBMPv5(L"./bitmap/rotoportrait.20261202.2.bmp");
			
			err = GetLastError();
			
			errorBox(
				hwnd,
				err
			);
			
		case WM_PAINT:
			
			PAINTSTRUCT ps;
			
			HDC hdc = BeginPaint(
				hwnd,
				&ps);
		
			DWORD paintEr = paintBMP(
				hdc,
				hBG,
				0,
				0,
				1500,
				700,
				0,
				0
			);
			
			//err = GetLastError();
			
			errorBox(
				hwnd,
				paintEr
			);
			
			paintEr = paintBMP(
				hdc,
				hSprite,
				0,
				0,
				338,
				450,
				0,
				0
			);
			
			//err = GetLastError();
			
			errorBox(
				hwnd,
				paintEr
			);
			
			if (paintEr != 0)
			{
				errorBox(
					hwnd,
					-1
				);
			}
			
			EndPaint(
				hwnd,
				&ps
			);
			
			return 0;
			
        case WM_DESTROY:
            PostQuitMessage(0);
            
			return 0;
    }
    
	return DefWindowProcW(
		hwnd,
		uMsg,
		wParam,
		lParam
	);
}


int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevious, PWSTR comLine, int nShow)
{
	
	
	PCWSTR wClassName = L"brun window";
	
	WNDCLASS wc = {0};
	
	wc.lpfnWndProc   = WndProc;
	
	wc.hInstance     = hInstance;
	
	wc.lpszClassName = wClassName;
	
	wc.hCursor = LoadCursorW(
		NULL,
		IDC_ARROW
	);
	
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	
	if (!RegisterClassW(&wc))
	{
		return -1;
	}
	
	HWND hwnd = CreateWindowExW(
		0,
		wClassName,
		L"brun",
		WS_OVERLAPPEDWINDOW,
		
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		1500,		// width
		700,		// height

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
	
	UpdateWindow(hwnd);
	
	MSG msg = {0};
	
	while (GetMessageW(&msg,NULL,0,0) > 0)
	{	
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}
	
	//DestroyWindow(hwnd);
	
	//hwnd = NULL;
	
	return (int)(msg.wParam);
}