#include "windows.h"

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\User32.Lib")

// https://www.intel.com/content/www/us/en/developer/articles/technical/create-dynamic-linking-library-dpc-compiler.html


#ifdef DLL1_EXPORTS

#define DLL1_API __declspec(dllexport)

#else

#define DLL1_API __declspec(dllimport)

#endif

#define MAX_TEST 3

__declspec(dllexport) void printHW(HWND hwnd);