#pragma once
#include <stdint.h>
#include <stddef.h>
#include <wchar.h>
typedef uint32_t DWORD,COLORREF,UINT;typedef int BOOL,LONG;typedef uint16_t WORD;typedef uint8_t BYTE;
typedef intptr_t LPARAM,LRESULT;typedef uintptr_t WPARAM;typedef char*LPSTR;
typedef struct Obj{int type,w,h,style,width,weight,quality,stock;uint32_t color;uint32_t*px;}Obj;
typedef Obj*HGDIOBJ,*HBITMAP,*HFONT,*HPEN,*HBRUSH;
typedef struct DC{Obj*bm,*brush,*pen,*font;uint32_t dcbrush,text,bk;int align,ox,oy,screen;}DC;
typedef DC*HDC;typedef void*HWND,*HINSTANCE,*HCURSOR;
typedef LRESULT(*WNDPROC)(HWND,UINT,WPARAM,LPARAM);
typedef struct{LONG left,top,right,bottom;}RECT;typedef struct{LONG x,y;}POINT;typedef struct{LONG cx,cy;}SIZE;
typedef struct{BYTE BlendOp,BlendFlags,SourceConstantAlpha,AlphaFormat;}BLENDFUNCTION;
typedef struct{struct{DWORD biSize;LONG biWidth,biHeight;WORD biPlanes,biBitCount;DWORD biCompression;}bmiHeader;}BITMAPINFO;
typedef struct{HDC hdc;}PAINTSTRUCT;typedef struct{HWND hwnd;UINT message;WPARAM wParam;LPARAM lParam;}MSG;
typedef struct{WNDPROC lpfnWndProc;HINSTANCE hInstance;const wchar_t*lpszClassName;HCURSOR hCursor;}WNDCLASSW;
typedef union{long long QuadPart;}LARGE_INTEGER;
#define WINAPI
typedef struct{DWORD d[10];}BITMAPINFOHEADER;
#define CALLBACK
#define RGB(r,g,b) ((COLORREF)((BYTE)(r)|((BYTE)(g)<<8)|((uint32_t)(BYTE)(b)<<16)))
#define GetRValue(c) ((BYTE)(c))
#define GetGValue(c) ((BYTE)((c)>>8))
#define GetBValue(c) ((BYTE)((c)>>16))
#define LOWORD(l) ((WORD)(l))
#define HIWORD(l) ((WORD)((uint32_t)(l)>>16))
enum{WM_DESTROY=2,WM_PAINT=15,WM_CLOSE=16,WM_QUIT=18,WM_ERASEBKGND=20,WM_CHAR=258,WM_MOUSEMOVE=512,WM_LBUTTONDOWN=513,WM_LBUTTONUP=514};
enum{VK_BACK=8,VK_TAB=9,VK_RETURN=13,VK_ESCAPE=27,VK_SPACE=32,VK_LEFT=37,VK_UP,VK_RIGHT,VK_DOWN,VK_ADD=107,VK_SUBTRACT=109,VK_F11=122,VK_OEM_PLUS=187,VK_OEM_MINUS=189};
enum{DC_BRUSH=18,NULL_PEN=8,NULL_BRUSH=5,PS_SOLID=0,TRANSPARENT=1,TA_LEFT=0,TA_CENTER=6,TA_RIGHT=2,ETO_OPAQUE=2,SRCCOPY=1,BLACKNESS=2,COLORONCOLOR=3,AC_SRC_OVER=0,AC_SRC_ALPHA=1,DIB_RGB_COLORS=0,BI_RGB=0};
enum{FW_SEMIBOLD=600,FW_BOLD=700,FW_HEAVY=900,DEFAULT_CHARSET=1,ANTIALIASED_QUALITY=4,NONANTIALIASED_QUALITY=3};
enum{WS_OVERLAPPED=0,WS_CAPTION=1,WS_SYSMENU=2,WS_MINIMIZEBOX=4,WS_POPUP=8,WS_VISIBLE=16,GWL_STYLE=-16,SWP_FRAMECHANGED=32,SWP_SHOWWINDOW=64,SM_CXSCREEN=0,SM_CYSCREEN=1,PM_REMOVE=1,CW_USEDEFAULT=0};
#define HWND_TOP ((HWND)0)
#define IDC_ARROW 0
typedef struct{WORD wFormatTag,nChannels;DWORD nSamplesPerSec,nAvgBytesPerSec;WORD nBlockAlign,wBitsPerSample,cbSize;}WAVEFORMATEX;
typedef struct{LPSTR lpData;DWORD dwBufferLength,dwFlags,dwLoops;}WAVEHDR;
typedef struct Wave*HWAVEOUT;
enum{WHDR_PREPARED=2,WHDR_BEGINLOOP=4,WHDR_ENDLOOP=8,WHDR_INQUEUE=16,WAVE_FORMAT_PCM=1,WAVE_MAPPER=-1,CALLBACK_NULL=0,MMSYSERR_NOERROR=0};
HDC GetDC(HWND),CreateCompatibleDC(HDC),BeginPaint(HWND,PAINTSTRUCT*);
HBITMAP CreateCompatibleBitmap(HDC,int,int),CreateBitmap(int,int,int,int,const void*),CreateDIBSection(HDC,const BITMAPINFO*,int,void**,void*,int);
HFONT CreateFontW(int,int,int,int,int,int,int,int,int,int,int,int,int,const wchar_t*);
HPEN CreatePen(int,int,COLORREF);HGDIOBJ GetStockObject(int),SelectObject(HDC,HGDIOBJ);
void DeleteObject(HGDIOBJ),DeleteDC(HDC),GdiFlush(void),SetBkColor(HDC,COLORREF),SetDCBrushColor(HDC,COLORREF),SetTextColor(HDC,COLORREF),SetBkMode(HDC,int),SetTextAlign(HDC,int),SetStretchBltMode(HDC,int),SetViewportOrgEx(HDC,int,int,POINT*);
void ExtTextOut(HDC,int,int,int,const RECT*,const void*,int,const void*),PatBlt(HDC,int,int,int,int,int),Ellipse(HDC,int,int,int,int),Polygon(HDC,const POINT*,int),TextOutW(HDC,int,int,const wchar_t*,int),GetTextExtentPoint32W(HDC,const wchar_t*,int,SIZE*);
void BitBlt(HDC,int,int,int,int,HDC,int,int,int),StretchBlt(HDC,int,int,int,int,HDC,int,int,int,int,int),TransparentBlt(HDC,int,int,int,int,HDC,int,int,int,int,COLORREF),AlphaBlend(HDC,int,int,int,int,HDC,int,int,int,int,BLENDFUNCTION);
void GetClientRect(HWND,RECT*),SetWindowLongW(HWND,int,long),SetWindowPos(HWND,HWND,int,int,int,int,int),AdjustWindowRect(RECT*,int,int),EndPaint(HWND,PAINTSTRUCT*),PostQuitMessage(int),TranslateMessage(MSG*),DispatchMessage(MSG*),RegisterClassW(WNDCLASSW*),SetProcessDPIAware(void),Sleep(int),timeBeginPeriod(int),timeEndPeriod(int),QueryPerformanceCounter(LARGE_INTEGER*),QueryPerformanceFrequency(LARGE_INTEGER*);
int GetSystemMetrics(int),PeekMessage(MSG*,HWND,int,int,int),GetAsyncKeyState(int),CopyFileA(const char*,const char*,int),GetEnvironmentVariableA(const char*,char*,int);
HWND CreateWindowW(const wchar_t*,const wchar_t*,int,int,int,int,int,HWND,void*,HINSTANCE,void*),GetForegroundWindow(void);
#define DefWindowProcW(h,m,w,l) 0
#define DestroyWindow(h) PostQuitMessage(0)
#define LoadCursor(a,b) 0
int waveOutOpen(HWAVEOUT*,int,const WAVEFORMATEX*,int,int,int),waveOutWrite(HWAVEOUT,WAVEHDR*,int),waveOutPrepareHeader(HWAVEOUT,WAVEHDR*,int),waveOutUnprepareHeader(HWAVEOUT,WAVEHDR*,int),waveOutPause(HWAVEOUT),waveOutRestart(HWAVEOUT),waveOutReset(HWAVEOUT),waveOutSetVolume(HWAVEOUT,DWORD);
