#include <windows.h>
#define _USE_MATH_DEFINES 1
#include <cmath>
#pragma comment(lib, "winmm.lib")
//#pragma comment(lib, "ntdll.lib")
//#pragma comment(lib, "kernel32.lib")
//EXTERN_C NTSTATUS NTAPI RtlAdjustPrivilege(ULONG, BOOLEAN, BOOLEAN, PBOOLEAN);
//EXTERN_C NTSTATUS NTAPI NtRaiseHardError(NTSTATUS ErrorStatus, ULONG NumberOfParameters, ULONG UnicodeStringParameterMask, PULONG_PTR Parameters, ULONG ValidRespnseOption, PULONG Response);


DWORD WINAPI shader1(LPVOID lpParam) {
    int time = GetTickCount();
    int w = GetSystemMetrics(0), h = GetSystemMetrics(1);
    RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    for (int i = 0;; i++, i %= 3) {
        HDC desk = GetDC(NULL);
        HDC hdcdc = CreateCompatibleDC(desk);
        HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
        SelectObject(hdcdc, hbm);
        BitBlt(hdcdc, 0, 0, w, h, desk, 0, 0, SRCCOPY);
        GetBitmapBits(hbm, w * h * 4, data);
        int v = 0;
        BYTE byte = 0;
        if ((GetTickCount() - time) > 60000)
            byte = rand()%0xff;
        for (int i = 0; w * h > i; i++) {
            if (i % h == 0 && rand() % 100 == 0)
                v = rand() % 1000;
                    *((BYTE*)data + 4 * i + v) = ((BYTE*)(data + i + v))[v] ^ byte;
        }
        SetBitmapBits(hbm, w * h * 4, data);
        BitBlt(desk, 0, 0, w, h, hdcdc, 0, 0, SRCCOPY);
        DeleteObject(hbm);
        DeleteObject(hdcdc);
        DeleteObject(desk);
    }
    return 0;
} 

DWORD WINAPI shader2(LPVOID lpParam) {
    int time = GetTickCount();
    int w = GetSystemMetrics(0), h = GetSystemMetrics(1);
    RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    for (int i = 0;; i++, i %= 3) {
        HDC desk = GetDC(NULL);
        HDC hdcdc = CreateCompatibleDC(desk);
        HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
        SelectObject(hdcdc, hbm);
        BitBlt(hdcdc, 0, 0, w, h, desk, 0, 0, SRCCOPY);
        GetBitmapBits(hbm, w * h * 4, data);
        int v = 1;
        BYTE byte = 0;
        if ((GetTickCount() - time) > 60000)
            byte = rand() % 0xff;
        for (int j = 0; j < w * h - 20; j++) {
            if (j % h == 0 && rand() % 100 == 0)
                v = rand() % 4 + 1;
            *((BYTE*)data + 4 * j + 0) = ((BYTE*)(data + j + v))[0] ^ byte;
            *((BYTE*)data + 4 * j + 1) = ((BYTE*)(data + j + v * 2))[1] ^ byte;
            *((BYTE*)data + 4 * j + 2) = ((BYTE*)(data + j + v * 3))[2] ^ byte;
        }
        SetBitmapBits(hbm, w * h * 4, data);
        BitBlt(desk, 0, 0, w, h, hdcdc, 0, 0, SRCCOPY);
        DeleteObject(hbm);
        DeleteDC(hdcdc);
        ReleaseDC(NULL, desk);
    }
    return 0;
}

#include <windows.h>
#include <vector>
#include <random>

std::vector<DWORD> GenerateAll256Rops() {
    const WORD ropLowWords[256] = {
        0x0042, 0x0289, 0x0C89, 0x00AA, 0x0C88, 0x00A9, 0x0865, 0x02C5,
        0x0F08, 0x0245, 0x0329, 0x0B2A, 0x0324, 0x0B25, 0x08A5, 0x0001,
        0x0C85, 0x00A6, 0x0868, 0x02C8, 0x0869, 0x02C9, 0x5CCA, 0x1D54,
        0x0D59, 0x1CC8, 0x06C5, 0x0768, 0x06CA, 0x0766, 0x01A5, 0x0385,
        0x0F09, 0x0248, 0x0326, 0x0B24, 0x0D55, 0x1CC5, 0x06C8, 0x1868,
        0x0369, 0x16CA, 0x0CC5, 0x1D58, 0x0784, 0x060A, 0x064A, 0x0E2A,
        0x032A, 0x0B28, 0x0688, 0x0008, 0x06C4, 0x0764, 0x01A8, 0x0388,
        0x078A, 0x0604, 0x0644, 0x0E24, 0x004A, 0x1864, 0x1B24, 0x00EA,
        0x0F0A, 0x0249, 0x0D5D, 0x1CC4, 0x0328, 0x0B29, 0x06C6, 0x076A,
        0x0368, 0x16C5, 0x0789, 0x0606, 0x0CC8, 0x1D54, 0x0646, 0x0E25,
        0x0325, 0x0B26, 0x06C9, 0x0764, 0x08A9, 0x0009, 0x01A9, 0x0389,
        0x0785, 0x0609, 0x0049, 0x1869, 0x0649, 0x0E29, 0x1B29, 0x00E9,
        0x0365, 0x16C6, 0x0786, 0x0608, 0x0788, 0x0605, 0x0046, 0x186A,
        0x58A6, 0x0145, 0x01E9, 0x178A, 0x01E8, 0x1785, 0x1E28, 0x0342,
        0x0CC9, 0x1D5C, 0x0648, 0x0E28, 0x064A, 0x0E26, 0x1B28, 0x00E6,
        0x01E5, 0x1786, 0x1E29, 0x0348, 0x1E24, 0x0349, 0x0955, 0x03C9,
        0x03E9, 0x0975, 0x0849, 0x1E26, 0x0848, 0x1E25, 0x17A6, 0x01C5,
        0x00C6, 0x1B08, 0x0E06, 0x066A, 0x0E08, 0x0668, 0x1D7C, 0x0CE9,
        0x0345, 0x1E08, 0x17A9, 0x01C6, 0x17A5, 0x01C9, 0x0169, 0x588A,
        0x188A, 0x0066, 0x0629, 0x07A8, 0x0624, 0x07A6, 0x16E6, 0x0345,
        0x00C9, 0x1B05, 0x0E09, 0x0669, 0x1889, 0x0069, 0x07A9, 0x0625,
        0x03A9, 0x0189, 0x0029, 0x0889, 0x0744, 0x06E9, 0x0B06, 0x0305,
        0x0E05, 0x0665, 0x1D74, 0x0CE8, 0x0626, 0x07A9, 0x16E5, 0x0348,
        0x074A, 0x06E6, 0x0B09, 0x0308, 0x1CE4, 0x0D7D, 0x0269, 0x0F2A,
        0x00CA, 0x1B04, 0x1884, 0x006A, 0x0E04, 0x0664, 0x07A4, 0x062A,
        0x03A8, 0x0188, 0x0748, 0x06E4, 0x0020, 0x0888, 0x0B08, 0x030A,
        0x0E0A, 0x066A, 0x0746, 0x06E5, 0x1D78, 0x0CE5, 0x16EA, 0x0349,
        0x03A5, 0x0185, 0x1CE5, 0x0D75, 0x0B04, 0x0306, 0x0268, 0x0F29,
        0x03A5, 0x0185, 0x0748, 0x06EA, 0x0745, 0x06E5, 0x1CE8, 0x0D79,
        0x1D74, 0x0CE8, 0x02E9, 0x0849, 0x02E8, 0x0848, 0x0086, 0x0F08,
        0x0021, 0x0885, 0x0B05, 0x030A, 0x0B0A, 0x0309, 0x0265, 0x0F25,
        0x02E5, 0x0845, 0x0089, 0x0F09, 0x008A, 0x0F0A, 0x02A9, 0x0062
    };

    std::vector<DWORD> all256;
    all256.reserve(256);

    for (DWORD i = 0; i < 256; ++i) {
        DWORD fullRop = (i << 16) | ropLowWords[i];
        all256.push_back(fullRop);
    }
    return all256;
}

DWORD WINAPI payload1(LPVOID lpParam) {
    std::random_device rd;
    std::mt19937 gen(rd());

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);

    std::uniform_int_distribution<> distX(0, screenW);
    std::uniform_int_distribution<> distY(0, screenH);
    std::uniform_int_distribution<> distShift(-100, 100);
    std::uniform_int_distribution<> distFunc(0, 3);
    std::uniform_int_distribution<> distColor(0, 255);
    std::uniform_int_distribution<> coin(0, 3);

    std::vector<DWORD> all256Rops = GenerateAll256Rops();
    std::uniform_int_distribution<size_t> distRop(0, all256Rops.size() - 1);

    std::vector<int> allStretchModes = {
        BLACKONWHITE, WHITEONBLACK, COLORONCOLOR, HALFTONE
    };
    std::uniform_int_distribution<size_t> distMode(0, allStretchModes.size() - 1);

    while (TRUE) {
        HDC hdcScreen = GetDC(HWND_DESKTOP);

        int srcX = distX(gen);
        int srcY = distY(gen);
        int w = distX(gen) / 2 + 80;
        int h = distY(gen) / 2 + 80;

        int destX = srcX + distShift(gen);
        int destY = srcY + distShift(gen);

        SetStretchBltMode(hdcScreen, allStretchModes[distMode(gen)]);

        DWORD rop = all256Rops[distRop(gen)];

        if (coin(gen) == 0) rop |= CAPTUREBLT;
        if (coin(gen) == 1) rop |= NOMIRRORBITMAP;

        HBRUSH hBrush = CreateSolidBrush(RGB(distColor(gen), distColor(gen), distColor(gen)));
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdcScreen, hBrush);

        int choice = distFunc(gen);

        if (choice == 0) {
            POINT pts[3] = {
                { destX + distShift(gen), destY + distShift(gen) },
                { destX + w + distShift(gen), destY + distShift(gen) },
                { destX + distShift(gen), destY + h + distShift(gen) }
            };
            PlgBlt(hdcScreen, pts, hdcScreen, srcX, srcY, w, h, NULL, 0, 0);
        }
        else if (choice == 1) {
            int destW = w + distShift(gen) * 2;
            int destH = h + distShift(gen) * 2;
            StretchBlt(hdcScreen, destX, destY, destW, destH, hdcScreen, srcX, srcY, w, h, rop);
        }
        else if (choice == 2) {
            BitBlt(hdcScreen, destX, destY, w, h, hdcScreen, srcX, srcY, rop);
        }
        else {
            PatBlt(hdcScreen, destX, destY, w, h, rop);
        }

        SelectObject(hdcScreen, hOldBrush);
        DeleteObject(hBrush);
        ReleaseDC(NULL, hdcScreen);

        Sleep(20);
    }

    return 0;
}
#include <windows.h>

typedef union _RGBQUAD {
    COLORREF rgb;
    struct {
        BYTE b;
        BYTE g;
        BYTE r;
        BYTE Reserved;
    };
} *PRGBQUAD;

DWORD WINAPI shader3(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    HDC hdcScreen = GetDC(NULL);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);

    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h; 

    PRGBQUAD rgbScreen = NULL;
    HBITMAP hbmTemp = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, (void**)&rgbScreen, NULL, 0);
    SelectObject(hdcMem, hbmTemp);
    ReleaseDC(NULL, hdcScreen);

    int v = 0;

    for (;;) {
        hdcScreen = GetDC(NULL);
        BitBlt(hdcMem, 0, 0, w, h, hdcScreen, 0, 0, SRCCOPY);

        for (int i = 0; i < w * h; i++) {
            if (i % h && rand() % 110) {
                v = rand() % 100;
            }
            if ((i * 4 + v) < (w * h * 4)) {
                *((BYTE*)rgbScreen + 4 * i + v) -= 5;
            }
            rgbScreen[i].r += 5;
            rgbScreen[i].g += 5;
        }

        BitBlt(hdcScreen, 0, 0, w, h, hdcMem, 0, 0, SRCCOPY);
        ReleaseDC(NULL, hdcScreen);

        Sleep(30); 
    }

    return 0;
}
DWORD WINAPI payload2(LPVOID lpParam) {
    srand(GetTickCount() ^ GetCurrentThreadId());

    while (TRUE) {
        HDC hdc = GetDC(NULL);
        if (!hdc) {
            Sleep(10);
            continue;
        }

        int X = GetSystemMetrics(SM_CXSCREEN);
        int Y = GetSystemMetrics(SM_CYSCREEN);

        if (X > 0 && Y > 0) {
            int rndx = rand() % X;
            int rndy = rand() % Y;
            int rnds = 25 + (rand() % 75);
            int rndsize = 50 + (rand() % 950);

            HBRUSH brush = CreateSolidBrush(RGB(rand() % 256, rand() % 256, rand() % 256));
            if (brush) {
                HGDIOBJ oldBrush = SelectObject(hdc, brush);

                for (int i = 0; i < rndsize; i += rnds) {
                    PatBlt(hdc, rndx - i / 2, rndy - i / 2, i, i, PATINVERT);
                    Sleep(1);
                }

                SelectObject(hdc, oldBrush);
                DeleteObject(brush);
            }
        }

        ReleaseDC(NULL, hdc);
        Sleep(1);
    }
    return 0;
}

DWORD WINAPI ico(LPVOID lpParam) {
	HDC desk;
	int sw, sh;
	
	while(1){
		desk = GetDC(0);
		sw = GetSystemMetrics(0);
		sh = GetSystemMetrics(1);
		StretchBlt(desk, 0, -20, sw, sh+40, desk, 0, 0, sw, sh, 0x999999);
		ReleaseDC(0, desk);
		Sleep(100);
	}
}
DWORD WINAPI payload4(LPVOID lpParam){
	HDC desk;
	int sw, sh;
	
	while(1){
		desk = GetDC(0);
		sw = GetSystemMetrics(0);
		sh = GetSystemMetrics(1);
		StretchBlt(desk, -20, -20, sw+40, sh+40, desk, 0, 0, sw, sh, 0x999999);
		StretchBlt(desk, 20, -40, sh+40, sw-40, desk, 0, 0, sw, sh, 0x999999);
		ReleaseDC(0, desk);
		Sleep(4);
	}
}
DWORD WINAPI swirl(LPVOID lpParam) {
    HDC desk = GetDC(0);
    int sw = GetSystemMetrics(SM_CXSCREEN), sh = GetSystemMetrics(SM_CYSCREEN), xSize = sh/10, ySize = 9;
    while (1) {
    	HDC desk = GetDC(0);
        for (int i = 0; i < sh*2; i++) {
            int wave = sin(i / ((float)xSize) * M_PI) * (ySize);
            BitBlt(desk, i, 0, 1, sh, desk, i, wave, 0x999999);
        }
        for (int i = 0; i < sw*2; i++) {
            int wave = sin(i / ((float)xSize) * M_PI) * (ySize);
            BitBlt(desk, 0, i, sw, 1, desk, wave, i, 0x999999);
        }
        ReleaseDC(0, desk);
    }
}
DWORD WINAPI textout1(LPVOID lpParam)
{
    HDC hdc;
    int sx = 0, sy = 0;
    LPCWSTR lpText = L"structdestr";
    while(1)
    {
        hdc = GetWindowDC(GetDesktopWindow());
        sx = GetSystemMetrics(0);
        sy = GetSystemMetrics(1);
        SetTextColor(hdc, RGB(rand() % 255, rand() % 255, rand() % 255));
        SetBkColor(hdc, RGB(rand() % 255, rand() % 255, rand() % 255));
        TextOutW(hdc, rand() % sx, rand() % sy, lpText, wcslen(lpText));
		ReleaseDC(0, hdc);
        Sleep(10);
    }
}
DWORD WINAPI payload6(LPVOID lpParam) {
	HDC desktop = GetDC(NULL);
	int xs = GetSystemMetrics(SM_CXSCREEN);
	int ys = GetSystemMetrics(SM_CYSCREEN);
	while (true) {
		desktop = GetDC(NULL);
		BitBlt(desktop, 1,1, xs, ys, desktop, -2,2, 0x999999);
		ReleaseDC(0, desktop);
		Sleep(10);
	}
}
DWORD WINAPI payload7(LPVOID lpParam) {
   while (1) {
      HDC hdc = GetDC(0);
      int sw = GetSystemMetrics(0);
      int sh = GetSystemMetrics(1);
      SetStretchBltMode(hdc, HALFTONE);
      StretchBlt(hdc, 1, 1, sw - 2, sh - 2, hdc, 0, 0, sw, sh, 0x111111);
      ReleaseDC(0, hdc);
   }
}
DWORD WINAPI shader4(LPVOID lpParam) {
    int time = GetTickCount();
    int w = GetSystemMetrics(0), h = GetSystemMetrics(1);
    RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    for (int i = 0;; i++, i %= 3) {
        HDC desk = GetDC(NULL);
        HDC hdcdc = CreateCompatibleDC(desk);
        HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
        SelectObject(hdcdc, hbm);
        BitBlt(hdcdc, 0, 0, w, h, desk, 0, 0, SRCCOPY);
        GetBitmapBits(hbm, 4 * h * w, data);
        int v = 0;
        BYTE byte = 0;
        if ((GetTickCount() - time) > 10)
            byte = rand()%0xff;
        for (int i = 0; w * h > i; ++i) {
            if (!(i % h) && !(rand() % 110))
                v = rand() % 24;
            *((BYTE*)data + 4 * i + v) -= 5;
        }
        SetBitmapBits(hbm, w * h * 4, data);
        BitBlt(desk, 0, 0, w, h, hdcdc, 0, 0, SRCCOPY);
        BitBlt(desk, -20, 20, w, h, hdcdc, 0, 0, 0x999999);
        DeleteObject(hbm);
        DeleteObject(hdcdc);
        DeleteObject(desk);
    }
    return 0;
} 
DWORD WINAPI sines(LPVOID lpParam) {
  HDC desk = GetDC(0); HWND wnd = GetDesktopWindow();
  int sw = GetSystemMetrics(0), sh = GetSystemMetrics(1);
  double angle = 0;
  while (1) {
    desk = GetDC(0);
    for (float i = 0; i < sw + sh; i += 0.99f) {
      int a = sin(angle) * 100;
      BitBlt(desk, 0, i, sw, 1, desk, a, i, SRCCOPY);
      angle += M_PI / 40;
      DeleteObject(&i); DeleteObject(&a);
    }
    ReleaseDC(wnd, desk);
    DeleteDC(desk); DeleteObject(&sw); DeleteObject(&sh); DeleteObject(&angle);
  }
}
DWORD WINAPI patblt(LPVOID lpParam)
{
    HDC hdc = 0;
    int sx = 0, sy = 0;
    int rx = 0, ry = 0;

    while (1)
    {
        hdc = GetWindowDC(GetDesktopWindow());
        sx = GetSystemMetrics(SM_CXSCREEN);
        sy = GetSystemMetrics(SM_CYSCREEN);
    	HBRUSH brush = CreateSolidBrush(RGB(rand() % 225, rand() % 225, rand() % 225));
        SelectObject(hdc, brush);
		PatBlt(hdc, 0, 0, sx, sy, PATINVERT);
        ReleaseDC(0, hdc);
    	DeleteObject(brush);
    	Sleep(10);
    }
}
VOID WINAPI sound1() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[8000 * 30] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>(t*(t>>9&10|t>>11&24^t>>10&15&t>>15));

    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}
VOID WINAPI sound2() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[8000 * 30] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>(t*(t>>8|t>>9)&46&t>>8^(t&t>>13|t>>6));

    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}
VOID WINAPI sound3() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[8000 * 30] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>(10*(t&5*t|t>>6|(t&32768?-6*t/7:(t&65536?-9*t&100:-9*(t&100))/11)));

    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}
VOID WINAPI sound4() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 2000, 2000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[2000 * 30] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>(t*t/(1+(t>>9&t>>8))&128);

    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}
VOID WINAPI sound7() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 3000, 3000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[3000 * 30] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>(430*(5*t>>11|5*t>>1));

    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}
VOID WINAPI sound8() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 32000, 32000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[32000 * 30] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>(t>>5|(t>>2)*(t>>5));

    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}
VOID WINAPI sound9() {
	HWAVEOUT hWaveOut = 0;
	WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
	waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
	char buffer[8000 * 30] = {};
	for (DWORD t = 0; t < sizeof(buffer); ++t)
		buffer[t] = static_cast<char>((t>>6|t<<1)+(t>>5|t<<3|t>>3)|t>>2|t<<1);

	WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
	waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutClose(hWaveOut);
}
VOID WINAPI sound10() {
	HWAVEOUT hWaveOut = 0;
	WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
	waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
	char buffer[8000 * 30] = {};
	for (DWORD t = 0; t < sizeof(buffer); ++t)
		buffer[t] = static_cast<char>(t>>(t%32?4:3)|(t%128?t>>3:t>>3|t>>9));

	WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
	waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutClose(hWaveOut);
}
VOID WINAPI sound11() {
	HWAVEOUT hWaveOut = 0;
	WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 44100, 44100, 1, 8, 0 };
	waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
	char buffer[44100 * 30] = {};
	for (DWORD t = 0; t < sizeof(buffer); ++t)
		buffer[t] = static_cast<char>(2*t^2*t+(t>>7)&t>>12|t>>4-(1^7&t>>19)|t>>7);

	WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
	waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutClose(hWaveOut);
}
VOID WINAPI sound12() {
	HWAVEOUT hWaveOut = 0;
	WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 44100, 44100, 1, 8, 0 };
	waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
	char buffer[44100 * 30] = {};
	for (DWORD t = 0; t < sizeof(buffer); ++t)
		buffer[t] = static_cast<char>((t>>9) | (t >> 1) * t);

	WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
	waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
	waveOutClose(hWaveOut);
}
VOID WINAPI sound13() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[8000 * 30] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>(t*((t&4096?t%65536<59392?7:t&7:16)+(1&t>>14))>>(3&-t>>(t&2048?2:10))|t>>(t&16384?t&4096?10:3:2));

    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}
void PlayEmbeddedWav(int resourceId, DWORD flags = SND_ASYNC) {
    HRSRC hRes = FindResourceW(NULL, MAKEINTRESOURCEW(resourceId), L"WAVE");
    if (!hRes) return;
    HGLOBAL hMem = LoadResource(NULL, hRes);
    if (!hMem) return;
    void* pData = LockResource(hMem);
    if (pData) {
        PlaySoundW((LPCWSTR)pData, NULL, SND_MEMORY | flags);
    }
}
volatile bool g_running = true;

void StopThreadSafe(HANDLE& hThread) {
    if (hThread) {
        g_running = false;
        if (WaitForSingleObject(hThread, 500) == WAIT_TIMEOUT) {
            TerminateThread(hThread, 0);
        }
        CloseHandle(hThread);
        hThread = NULL;
    }
    InvalidateRect(0, 0, 0);
}
int main(){
	    if (MessageBoxW(NULL, L"The software you just executed is considered malware.\r\n\
This malware will harm your computer and makes it unusable.\r\n\
If you are seeing this message without knowing what you just executed, simply press No and nothing will happen.\r\n\
If you know what this malware does and are using a safe environment to test, \
press Yes to start it.\r\n\r\n\
DO YOU WANT TO EXECUTE THIS MALWARE, RESULTING IN AN UNUSABLE MACHINE?", L"structdestr.exe", MB_YESNO | MB_ICONEXCLAMATION) == IDNO)
    {
        ExitProcess(0);
    }
    else
    {
        if (MessageBoxW(NULL, L"THIS IS THE LAST WARNING!\r\n\r\n\
THE CREATOR IS NOT RESPONSIBLE FOR ANY DAMAGE MADE USING THIS MALWARE!\r\n\
STILL EXECUTE IT?", L"structdestr.exe", MB_YESNO | MB_ICONEXCLAMATION) == IDNO)
        {
            ExitProcess(0);
        }
        else{
        	HANDLE thread1 = CreateThread(0, 0, shader1, 0, 0, 0);
        	sound1();
        	Sleep(30000);
            TerminateThread(thread1, 0);
            CloseHandle(thread1);
            InvalidateRect(0, 0, 0);
            Sleep(1000);
        	HANDLE thread2 = CreateThread(0, 0, shader2, 0, 0, 0);
        	sound2();
        	Sleep(30000);
            TerminateThread(thread2, 0);
            CloseHandle(thread2);
            InvalidateRect(0, 0, 0);
            Sleep(1000);
        	HANDLE thread3 = CreateThread(0, 0, payload1, 0, 0, 0);
        	sound3();
        	Sleep(30000);
            TerminateThread(thread3, 0);
            CloseHandle(thread3);
            InvalidateRect(0, 0, 0);
            Sleep(1000);
        	HANDLE thread4 = CreateThread(0, 0, shader3, 0, 0, 0);
        	sound4();
        	Sleep(30000);
            TerminateThread(thread4, 0);
            CloseHandle(thread4);
            InvalidateRect(0, 0, 0);
            Sleep(1000);
        	HANDLE thread5 = CreateThread(0, 0, payload2, 0, 0, 0);
			PlaySoundW(L"sound5.wav", NULL, SND_FILENAME | SND_ASYNC);
        	Sleep(30000);
            TerminateThread(thread5, 0);
            CloseHandle(thread5);
            InvalidateRect(0, 0, 0);
			Sleep(1000);
        	HANDLE thread6 = CreateThread(0, 0, ico, 0, 0, 0);
			PlaySoundW(L"sound6.wav", NULL, SND_FILENAME | SND_ASYNC);
        	Sleep(30000);
            TerminateThread(thread6, 0);
            CloseHandle(thread6);
            InvalidateRect(0, 0, 0);
			Sleep(1000);
        	HANDLE thread7 = CreateThread(0, 0, payload4, 0, 0, 0);
        	sound7();
			Sleep(30000);
            TerminateThread(thread7, 0);
            CloseHandle(thread7);
            InvalidateRect(0, 0, 0);
			Sleep(1000);
        	HANDLE thread8 = CreateThread(0, 0, swirl, 0, 0, 0);
        	HANDLE thread8dot1 = CreateThread(0, 0, textout1, 0, 0, 0);
        	sound8();
			Sleep(30000);
            TerminateThread(thread8, 0);
            CloseHandle(thread8);
            InvalidateRect(0, 0, 0);
            TerminateThread(thread8dot1, 0);
            CloseHandle(thread8dot1);
            InvalidateRect(0, 0, 0);
			Sleep(1000);
        	HANDLE thread9 = CreateThread(0, 0, payload6, 0, 0, 0);
        	sound9();
			Sleep(30000);
            TerminateThread(thread9, 0);
            CloseHandle(thread9);
            InvalidateRect(0, 0, 0);
			Sleep(1000);
        	HANDLE thread10 = CreateThread(0, 0, payload7, 0, 0, 0);
        	sound10();
			Sleep(30000);
            TerminateThread(thread10, 0);
            CloseHandle(thread10);
            InvalidateRect(0, 0, 0);
			Sleep(1000);
            InvalidateRect(0, 0, 0);
        	HANDLE thread11 = CreateThread(0, 0, shader4, 0, 0, 0);
        	HANDLE thread11dot1 = CreateThread(0, 0, textout1, 0, 0, 0);
        	sound11();
			Sleep(30000);
            TerminateThread(thread11, 0);
            CloseHandle(thread11);
            InvalidateRect(0, 0, 0);
            TerminateThread(thread11dot1, 0);
            CloseHandle(thread11dot1);
            InvalidateRect(0, 0, 0);
			Sleep(1000);
        	HANDLE thread12 = CreateThread(0, 0, sines, 0, 0, 0);
			sound12();
			Sleep(30000);
            TerminateThread(thread12, 0);
            CloseHandle(thread12);
            InvalidateRect(0, 0, 0);
			Sleep(1000);
        	HANDLE thread13 = CreateThread(0, 0, patblt, 0, 0, 0);
        	HANDLE thread13dot1 = CreateThread(0, 0, textout1, 0, 0, 0);
			sound13();
			Sleep(30000);
            TerminateThread(thread13, 0);
            CloseHandle(thread13);
            InvalidateRect(0, 0, 0);
return 0;
		}
	}
}