#define UNICODE
#define _UNICODE
#include <windows.h>
#include <string>

struct Tool { const wchar_t* name; const wchar_t* description; const wchar_t* exe; };
static const Tool tools[] = {
    {L"Main Hammer", L"Level editor and map tools", L"MainHammer.exe"},
    {L"Main Code", L"Game code editor", L"MainCode.exe"},
    {L"Main Events", L"Visual events, conditions and actions", L"MainEvents.exe"},
    {L"Main Material Editor", L"Materials and shaders", L"MainMaterialEditor.exe"},
    {L"Main Game", L"Run and test your project", L"MainGame.exe"}
};
static std::wstring appDir() {
    wchar_t path[MAX_PATH]{}; GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring s(path); auto p=s.find_last_of(L"\\/"); if(p!=std::wstring::npos)s.resize(p+1); return s;
}
static void launch(int i) {
    std::wstring path=appDir()+tools[i].exe, cmd=L"\""+path+L"\"";
    STARTUPINFOW si{}; si.cb=sizeof(si); PROCESS_INFORMATION pi{};
    if(CreateProcessW(path.c_str(),cmd.data(),nullptr,nullptr,FALSE,0,nullptr,appDir().c_str(),&si,&pi)) {
        CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    } else {
        wchar_t msg[512]{}; swprintf_s(msg,L"Could not start %s.\nMake sure %s is next to MainEngine.exe.\nWindows error: %lu",tools[i].name,tools[i].exe,GetLastError());
        MessageBoxW(nullptr,msg,L"Main Engine",MB_OK|MB_ICONWARNING);
    }
}
static LRESULT CALLBACK proc(HWND h,UINT m,WPARAM w,LPARAM l) {
    switch(m) {
    case WM_CREATE:
        CreateWindowW(L"STATIC",L"MAIN ENGINE",WS_CHILD|WS_VISIBLE,24,18,420,38,h,nullptr,nullptr,nullptr);
        CreateWindowW(L"STATIC",L"Development Tools",WS_CHILD|WS_VISIBLE,26,54,300,22,h,nullptr,nullptr,nullptr);
        for(int i=0;i<5;i++) {
            int y=96+i*64;
            CreateWindowW(L"BUTTON",tools[i].name,WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_PUSHBUTTON,24,y,225,44,h,(HMENU)(INT_PTR)(100+i),GetModuleHandleW(nullptr),nullptr);
            CreateWindowW(L"STATIC",tools[i].description,WS_CHILD|WS_VISIBLE,266,y+12,280,24,h,nullptr,nullptr,nullptr);
        }
        CreateWindowW(L"STATIC",L"Select a tool. Each tool opens as a separate Windows application.",WS_CHILD|WS_VISIBLE,24,424,520,24,h,nullptr,nullptr,nullptr);
        return 0;
    case WM_COMMAND: { int id=LOWORD(w); if(id>=100&&id<105){launch(id-100);return 0;} break; }
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(h,m,w,l);
}
int WINAPI wWinMain(HINSTANCE inst,HINSTANCE,PWSTR,int show) {
    WNDCLASSW wc{}; wc.lpfnWndProc=proc; wc.hInstance=inst; wc.lpszClassName=L"MainEngineLauncher"; wc.hCursor=LoadCursorW(nullptr,IDC_ARROW); wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1); RegisterClassW(&wc);
    HWND h=CreateWindowW(wc.lpszClassName,L"Main Engine",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,590,510,nullptr,nullptr,inst,nullptr);
    if(!h)return 1; ShowWindow(h,show); UpdateWindow(h); MSG msg{}; while(GetMessageW(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);} return (int)msg.wParam;
}
