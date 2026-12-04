#include "windows.h"

#include "paintf.h"

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\User32.Lib")

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\Gdi32.Lib")

#pragma comment(lib, "C:\\Program Files (x86)\\Windows Kits\\10\\Lib\\10.0.26100.0\\um\\x64\\MSImg32.Lib")

// https://www.intel.com/content/www/us/en/developer/articles/technical/create-dynamic-linking-library-dpc-compiler.html

#define MAX_TEST 3

// with my paintBMP function and a set of specifications for bitmapv5header header info, google was able to produce the loadBMPv5 function.

HBITMAP loadBMPv5(LPCWSTR hBit)
{
	HANDLE hFile = CreateFileW(
        hBit,
        GENERIC_READ,
        FILE_SHARE_READ,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (hFile == INVALID_HANDLE_VALUE)
        return NULL;

    BYTE hdr[34];
    DWORD bytesRead = 0;
    if (!ReadFile(hFile, hdr, sizeof(hdr), &bytesRead, NULL) ||
        bytesRead < sizeof(hdr) ||
        hdr[0] != 'B' || hdr[1] != 'M')
    {
        CloseHandle(hFile);
        return NULL;
    }

    DWORD pixelOffset = *(DWORD*)(hdr + 10);
    LONG  width       = *(LONG*)(hdr + 18);
    LONG  height      = *(LONG*)(hdr + 22);
    WORD  bpp         = *(WORD*)(hdr + 28);

    if ((bpp != 24 && bpp != 32) || width <= 0 || height == 0)
    {
        CloseHandle(hFile);
        return NULL;
    }

    BITMAPINFO bmi = {0};
    bmi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth       = width;
    bmi.bmiHeader.biHeight      = height;
    bmi.bmiHeader.biPlanes      = 1;
    bmi.bmiHeader.biBitCount    = bpp;
    bmi.bmiHeader.biCompression = BI_RGB;

    BYTE* pixels = NULL;
    HBITMAP hBitmap = CreateDIBSection(NULL, &bmi, DIB_RGB_COLORS, (void**)&pixels, NULL, 0);
    if (hBitmap == NULL || pixels == NULL)
    {
        CloseHandle(hFile);
        return NULL;
    }

    DWORD rowStride  = ((width * bpp + 31) / 32) * 4;
    DWORD imageBytes = rowStride * (DWORD)abs(height);

    SetFilePointer(hFile, (LONG)pixelOffset, NULL, FILE_BEGIN);
    if (!ReadFile(hFile, pixels, imageBytes, &bytesRead, NULL) || bytesRead < imageBytes)
    {
        DeleteObject(hBitmap);
        CloseHandle(hFile);
        return NULL;
    }

    if (bpp == 32)
    {
        int totalPixels = width * abs(height);
        for (int i = 0; i < totalPixels; i++)
        {
            BYTE* p = pixels + (i * 4); 
            BYTE a = p[3];
            p[0] = (BYTE)((p[0] * a) / 255);
            p[1] = (BYTE)((p[1] * a) / 255);
            p[2] = (BYTE)((p[2] * a) / 255);
        }
    }

    CloseHandle(hFile);
    return hBitmap;	
}

HBITMAP loadBMP(LPCWSTR hBit)
{
	HBITMAP hBitmap = (HBITMAP)LoadImageW(
		NULL,
		hBit,
		IMAGE_BITMAP,
		0,
		0,
		LR_LOADFROMFILE | LR_CREATEDIBSECTION
	);
	
	DIBSECTION ds;
	
	if (GetObject(hBitmap, sizeof(DIBSECTION), &ds) == sizeof(DIBSECTION))
    {
        if (ds.dsBm.bmBitsPixel == 32 && ds.dsBm.bmBits != NULL)
        {
            BYTE* pixels = (BYTE*)ds.dsBm.bmBits;
            int totalPixels = ds.dsBm.bmWidth * abs(ds.dsBm.bmHeight);

            for (int i = 0; i < totalPixels; i++)
            {
                BYTE* p = pixels + (i * 4);
                BYTE a = p[3];
                p[0] = (BYTE)((p[0] * a) / 255);
                p[1] = (BYTE)((p[1] * a) / 255);
                p[2] = (BYTE)((p[2] * a) / 255);
            }
        }
    }
	
	return hBitmap;
}

__declspec(dllexport) DWORD paintBMP(HDC hdc, HBITMAP hBitmap, int xSource, int ySource, int width, int height, int xDest, int yDest)
{
	
	HDC hdcMem = CreateCompatibleDC(hdc);
	
	HGDIOBJ oldBitmap = SelectObject(
		hdcMem,
		hBitmap
	);
	
	BITMAP bm;
	
	GetObject(
		hBitmap,
		sizeof(BITMAP),
		&bm
	);
	
	if (xSource + width > bm.bmWidth)
	{
		width = bm.bmWidth - xSource;
	}
	
	if (ySource + height > bm.bmHeight)
	{
		height = bm.bmHeight - ySource;
	}
	
	BLENDFUNCTION blend = {0};
	
	blend.BlendOp = AC_SRC_OVER;
	
	blend.BlendFlags = 0;
	
	blend.SourceConstantAlpha = 255;
	
	blend.AlphaFormat = (bm.bmBitsPixel == 32) ? AC_SRC_ALPHA : 0;
	
	BOOL alphaBlendErr = AlphaBlend(
		hdc,
		xDest,
		yDest,
		width,
		height,
		hdcMem,
		xSource,
		ySource,
		width,
		height,
		blend
	);
	
	if (alphaBlendErr == FALSE)
	{
		return -1;
	}
	
	DWORD err = GetLastError();
			
	if (err != 0)
	{		
		return err;
	}
	
	SelectObject(
		hdcMem,
		oldBitmap
	);
	
	SelectObject(
		hdcMem,
		oldBitmap
	);
	
	DeleteDC(hdcMem);
	
	return 0;
}

