#include "windows.h"

#include "brunprint.h"

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\User32.Lib")

// https://www.intel.com/content/www/us/en/developer/articles/technical/create-dynamic-linking-library-dpc-compiler.html

#define MAX_TEST 3

__declspec(dllexport) void printHW(HWND hwnd)
{
	PAINTSTRUCT ps;
	
	HDC hdc = BeginPaint(hwnd, &ps);
	
	RECT romeo = { 10, 10, 200, 75 };
	
	DrawTextW(hdc, L"bitmap run the text.", -1, &romeo, DT_LEFT);
	
	EndPaint(hwnd, &ps);
}