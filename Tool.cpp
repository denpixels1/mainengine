#define UNICODE
#define _UNICODE
#include <windows.h>
#ifndef MAIN_TOOL_TITLE
#define MAIN_TOOL_TITLE L"Main Engine Tool"
#endif
#ifndef MAIN_TOOL_SUBTITLE
#define MAIN_TOOL_SUBTITLE L"Tool window"
#endif
static LRESULT CALLBACK proc(HWND h,UINT m,WPARAM w,LPARAM l) {
    switch(m) {
    case WM_CREATE:
        CreateWindowW(L"STATIC",MAIN_TOOL_TITLE,WS_CHILD|WS_VISIBLE,24,20,650,42,h,nullptr,nullptr,nullptr);
        CreateWindowW(L"STATIC",MAIN_TOOL_SUBTITLE,WS_CHILD|WS_VISIBLE,26,68,650,28,h,nullptr,nullptr,nullptr);
        CreateWindowW(L"STATIC",L"This is a separate Main Engine tool window. Its real editor features will be implemented in later stages.",WS_CHILD|WS_VISIBLE,26,125,760,50,h,nullptr,nullptr,nullptr);
        return 0;
    case WM_DESTROY: return 0;
    }
    return DefWindowProcW(h,m,w,l);
}
int WINAPI wWinMain(HINSTANCE inst,HINSTANCE,PWSTR,int show) {
    WNDCLASSW wc{}; wc.lpfnWndProc=proc; wc.hInstance=inst; wc.lpszClassName=L"MainEngineToolWindow"; wc.hCursor=LoadCursorW(nullptr,IDC_ARROW); wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1); RegisterClassW(&wc);
    HWND h=CreateWindowW(wc.lpszClassName,MAIN_TOOL_TITLE,WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,920,640,nullptr,nullptr,inst,nullptr);
    if(!h)return 1; ShowWindow(h,show); UpdateWindow(h); MSG msg{}; while(GetMessageW(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);} return (int)msg.wParam;
}
