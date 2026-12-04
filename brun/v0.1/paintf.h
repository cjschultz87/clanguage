#include "windows.h"

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\User32.Lib")

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\Gdi32.Lib")

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\MSImg32.Lib")

// https://www.intel.com/content/www/us/en/developer/articles/technical/create-dynamic-linking-library-dpc-compiler.html

#ifdef DLL1_EXPORTS

#define DLL1_API __declspec(dllexport)

#else

#define DLL1_API __declspec(dllimport)

#endif

#define MAX_TEST 3

__declspec(dllexport) HBITMAP loadBMPv5(LPCWSTR hBit);

__declspec(dllexport) HBITMAP loadBMP(LPCWSTR path);

__declspec(dllexport) DWORD paintBMP(HDC hdc, HBITMAP hBitmap, int xSource, int ySource, int width, int height, int xDest, int yDest);

