#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <string>
#include <cwchar>
#include <wchar.h>
#include <string.h>

#pragma comment(lib, "Comctl32.lib")
#pragma comment(lib, "Shell32.lib")

static const int IDC_TOOL_LIST = 1001;
static const int IDC_OPEN_TOOL = 1002;
static const int IDC_DOCK_STUDIO = 1003;
static const int IDC_BACKEND = 1004;
static const int IDC_OUTPUT = 1005;
static const int IDC_TITLE = 1006;
static const int IDC_SUBTITLE = 1007;
static const int IDC_CONTENT = 1008;
static const int IDC_STATUS = 1009;

struct ToolEntry
{
    const wchar_t* exe;
    const wchar_t* title;
    const wchar_t* description;
};

static const ToolEntry g_tools[] =
{
    {L"RelayMapEditor.exe", L"Map Editor", L"Hammer-inspired map workspace and entity editing UI."},
    {L"RelayModelViewer.exe", L"Model Viewer", L"Inspect model, skeleton, animation, and collision data."},
    {L"RelayMaterialEditor.exe", L"Material Editor", L"Review material settings and shader parameters."},
    {L"RelayTextureTools.exe", L"Texture Tools", L"Preview textures, image dimensions, and formats."},
    {L"RelaySoundEditor.exe", L"Sound Editor", L"Preview sound assets and soundscape settings."},
    {L"RelayUIDesigner.exe", L"UI Designer", L"Arrange game menus, HUD controls, and UI layouts."},
    {L"RelayCompiler.exe", L"Compiler", L"Review map, asset, and project build steps."},
    {L"RelaySDKManager.exe", L"SDK Manager", L"Manage SDK versions, tools, and modules."},
    {L"RelaySourceMigration.exe", L"Source Migration", L"Analyze Source project compatibility and migration."},
    {L"RelayDecompiler.exe", L"Relay Decompiler", L"Official inspection UI; intended to respect Allow Decomp."},
    {L"RelayModuleManager.exe", L"Module Manager", L"Review installed engine modules and dependencies."},
    {L"RelayAssetBrowser.exe", L"Asset Browser", L"Browse project assets and dependencies."},
    {L"RelayGamePreview.exe", L"Game Preview", L"Preview a game project."},
    {L"RelayProjectManager.exe", L"Project Manager", L"Create and configure Relay projects."},
    {L"RelayProfiler.exe", L"Profiler", L"Inspect performance and frame budget information."},
    {L"RelayAIDebugger.exe", L"AI Debugger", L"Inspect NPC tasks, state, and perception."},
    {L"RelayNavigationDebugger.exe", L"Navigation Debugger", L"Inspect paths, navigation regions, and obstacles."},
    {L"RelayAnimationEditor.exe", L"Animation Editor", L"Inspect animation clips and transitions."},
    {L"RelaySurfaceEditor.exe", L"Surface Editor", L"Configure surface behavior and interaction properties."}
};

struct AppState
{
    HWND window;
    HWND title;
    HWND subtitle;
    HWND list;
    HWND content;
    HWND output;
    HWND status;
    HWND openButton;
    HWND dockButton;
    HWND backend;
    std::wstring currentTool;
    std::wstring exePath;
    std::wstring rootDirectory;
    bool standalone;
};

static AppState g_state = {};

static std::wstring BaseName(const std::wstring& path)
{
    const size_t pos = path.find_last_of(L"\\/");
    return pos == std::wstring::npos ? path : path.substr(pos + 1);
}

static std::wstring DirectoryName(const std::wstring& path)
{
    const size_t pos = path.find_last_of(L"\\/");
    return pos == std::wstring::npos ? L"." : path.substr(0, pos);
}

static std::wstring GetToolId(const std::wstring& exe)
{
    for (size_t i = 0; i < sizeof(g_tools) / sizeof(g_tools[0]); ++i)
        if (_wcsicmp(BaseName(exe).c_str(), g_tools[i].exe) == 0)
            return g_tools[i].exe;
    return L"";
}

static const ToolEntry* FindTool(const std::wstring& idOrExe)
{
    for (size_t i = 0; i < sizeof(g_tools) / sizeof(g_tools[0]); ++i)
    {
        if (_wcsicmp(idOrExe.c_str(), g_tools[i].exe) == 0)
            return &g_tools[i];
        std::wstring title = g_tools[i].title;
        if (_wcsicmp(idOrExe.c_str(), title.c_str()) == 0)
            return &g_tools[i];
    }
    return NULL;
}

static std::wstring RootFromExecutable(const std::wstring& path)
{
    std::wstring dir = DirectoryName(path);
    if (_wcsicmp(BaseName(dir).c_str(), L"Tools") == 0)
        dir = DirectoryName(dir);
    return dir;
}

static void SetStatus(const wchar_t* text)
{
    if (g_state.status) SetWindowTextW(g_state.status, text);
}

static void SetToolContent(const ToolEntry* tool)
{
    if (!tool || !g_state.content) return;

    std::wstring body = tool->description;
    body += L"\r\n\r\nThis is a visual UI demonstration only. Engine, editor, compiler, SDK, import, and runtime functionality is not connected.";
    if (_wcsicmp(tool->exe, L"RelayDecompiler.exe") == 0)
        body += L"\r\n\r\nPROJECT PROTECTION: Official decompilation is intended to respect the game's Allow Decomp permission. No decompilation code is implemented in this demo.";

    SetWindowTextW(g_state.title, tool->title);
    SetWindowTextW(g_state.subtitle, L"RELAY ENGINE  |  LEGACY WINDOWS INTERFACE PREVIEW");
    SetWindowTextW(g_state.content, body.c_str());
    SetStatus(L"Standalone tool preview — no engine project is loaded.");
}

static void LaunchTool(const ToolEntry* tool)
{
    if (!tool) return;
    const std::wstring toolsDirectory = g_state.rootDirectory + L"\\Tools";
    const std::wstring fullPath = toolsDirectory + L"\\" + tool->exe;
    const INT_PTR result = (INT_PTR)ShellExecuteW(g_state.window, L"open", fullPath.c_str(), NULL, toolsDirectory.c_str(), SW_SHOWNORMAL);
    if (result <= 32)
        SetStatus(L"Could not launch the selected tool. Build the Legacy XP configuration first.");
    else
        SetStatus(L"Opened standalone tool preview.");
}

static void DockToolInStudio(const ToolEntry* tool)
{
    if (!tool) return;
    const std::wstring studio = g_state.rootDirectory + L"\\RelayStudio.exe";
    std::wstring args = L"--open-tool=\"";
    args += tool->exe;
    args += L"\"";
    ShellExecuteW(g_state.window, L"open", studio.c_str(), args.c_str(), g_state.rootDirectory.c_str(), SW_SHOWNORMAL);
}

static void LayoutControls(HWND hwnd)
{
    RECT rc;
    GetClientRect(hwnd, &rc);
    const int width = rc.right - rc.left;
    const int height = rc.bottom - rc.top;
    const int margin = 12;
    const int header = 84;
    const int sidebar = 230;
    const int outputHeight = 126;

    MoveWindow(g_state.title, margin, 10, width - margin * 2, 30, TRUE);
    MoveWindow(g_state.subtitle, margin, 42, width - margin * 2, 24, TRUE);
    MoveWindow(g_state.list, margin, header, sidebar - margin, height - header - outputHeight - 68, TRUE);
    MoveWindow(g_state.openButton, margin, height - outputHeight - 52, 96, 30, TRUE);
    MoveWindow(g_state.dockButton, margin + 103, height - outputHeight - 52, sidebar - 103 - margin, 30, TRUE);
    MoveWindow(g_state.content, sidebar, header, width - sidebar - margin, height - header - outputHeight - 18, TRUE);
    MoveWindow(g_state.output, margin, height - outputHeight + 2, width - margin * 2, outputHeight - 24, TRUE);
    MoveWindow(g_state.status, margin, height - 22, width - margin * 2, 20, TRUE);
    if (g_state.backend) MoveWindow(g_state.backend, width - 250, 10, 236, 26, TRUE);
}

static void OpenSelectedTool()
{
    const LRESULT index = SendMessageW(g_state.list, LB_GETCURSEL, 0, 0);
    if (index == LB_ERR) { SetStatus(L"Select a tool first."); return; }
    LaunchTool(&g_tools[index]);
}

static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
        g_state.window = hwnd;
        HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
        g_state.title = CreateWindowExW(0, L"STATIC", L"Relay Studio", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, hwnd, (HMENU)IDC_TITLE, NULL, NULL);
        g_state.subtitle = CreateWindowExW(0, L"STATIC", L"SHAPELESS GOAT STUDIOS  |  LEGACY WINDOWS UI PREVIEW", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, hwnd, (HMENU)IDC_SUBTITLE, NULL, NULL);
        g_state.list = CreateWindowExW(WS_EX_CLIENTEDGE, L"LISTBOX", NULL, WS_CHILD | WS_VISIBLE | LBS_NOTIFY | WS_VSCROLL | LBS_NOINTEGRALHEIGHT, 0, 0, 0, 0, hwnd, (HMENU)IDC_TOOL_LIST, NULL, NULL);
        g_state.content = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"Welcome to Relay Studio.\r\n\r\nThis is the Windows XP-compatible UI preview. Select a tool on the left and choose Open Tool.\r\n\r\nThe modern Windows interface uses Qt 6. The legacy interface uses native Win32 controls.", WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | WS_VSCROLL, 0, 0, 0, 0, hwnd, (HMENU)IDC_CONTENT, NULL, NULL);
        g_state.output = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"Output\r\nRelay Engine is in pre-development. No engine functionality is connected.", WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | WS_VSCROLL, 0, 0, 0, 0, hwnd, (HMENU)IDC_OUTPUT, NULL, NULL);
        g_state.openButton = CreateWindowExW(0, L"BUTTON", L"Open Tool", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 0, 0, 0, 0, hwnd, (HMENU)IDC_OPEN_TOOL, NULL, NULL);
        g_state.dockButton = CreateWindowExW(0, L"BUTTON", L"Open in Studio", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 0, 0, 0, 0, hwnd, (HMENU)IDC_DOCK_STUDIO, NULL, NULL);
        g_state.status = CreateWindowExW(0, L"STATIC", L"Ready — UI demonstration only.", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, hwnd, (HMENU)IDC_STATUS, NULL, NULL);
        g_state.backend = CreateWindowExW(0, L"COMBOBOX", NULL, WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 0, 0, 180, hwnd, (HMENU)IDC_BACKEND, NULL, NULL);

        HWND controls[] = {g_state.title, g_state.subtitle, g_state.list, g_state.content, g_state.output, g_state.openButton, g_state.dockButton, g_state.status, g_state.backend};
        for (size_t i = 0; i < sizeof(controls) / sizeof(controls[0]); ++i)
            if (controls[i]) SendMessageW(controls[i], WM_SETFONT, (WPARAM)font, TRUE);

        for (size_t i = 0; i < sizeof(g_tools) / sizeof(g_tools[0]); ++i)
            SendMessageW(g_state.list, LB_ADDSTRING, 0, (LPARAM)g_tools[i].title);

        SendMessageW(g_state.backend, CB_ADDSTRING, 0, (LPARAM)L"Graphics API: UI Preview");
        SendMessageW(g_state.backend, CB_ADDSTRING, 0, (LPARAM)L"Direct3D 9 (planned)");
        SendMessageW(g_state.backend, CB_ADDSTRING, 0, (LPARAM)L"Direct3D 10 (planned)");
        SendMessageW(g_state.backend, CB_ADDSTRING, 0, (LPARAM)L"Direct3D 11 (planned)");
        SendMessageW(g_state.backend, CB_ADDSTRING, 0, (LPARAM)L"Direct3D 12 (planned)");
        SendMessageW(g_state.backend, CB_ADDSTRING, 0, (LPARAM)L"Vulkan (planned)");
        SendMessageW(g_state.backend, CB_ADDSTRING, 0, (LPARAM)L"OpenGL (planned)");
        SendMessageW(g_state.backend, CB_ADDSTRING, 0, (LPARAM)L"Software (planned)");
        SendMessageW(g_state.backend, CB_SETCURSEL, 0, 0);

        if (!g_state.currentTool.empty())
        {
            const ToolEntry* selectedTool = FindTool(g_state.currentTool);
            if (selectedTool)
            {
                SetToolContent(selectedTool);
                for (size_t i = 0; i < sizeof(g_tools) / sizeof(g_tools[0]); ++i)
                    if (&g_tools[i] == selectedTool) SendMessageW(g_state.list, LB_SETCURSEL, (WPARAM)i, 0);
            }
        }

        LayoutControls(hwnd);
        return 0;
    }
    case WM_SIZE:
        LayoutControls(hwnd);
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_OPEN_TOOL:
            OpenSelectedTool();
            return 0;
        case IDC_DOCK_STUDIO:
        {
            const LRESULT index = SendMessageW(g_state.list, LB_GETCURSEL, 0, 0);
            if (index != LB_ERR) DockToolInStudio(&g_tools[index]);
            else if (!g_state.currentTool.empty()) DockToolInStudio(FindTool(g_state.currentTool));
            else SetStatus(L"Select a tool first.");
            return 0;
        }
        case IDC_TOOL_LIST:
            if (HIWORD(wParam) == LBN_DBLCLK) OpenSelectedTool();
            return 0;
        }
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

int APIENTRY wWinMain(HINSTANCE instance, HINSTANCE, LPWSTR commandLine, int showCommand)
{
    INITCOMMONCONTROLSEX controls;
    controls.dwSize = sizeof(controls);
    controls.dwICC = ICC_STANDARD_CLASSES | ICC_BAR_CLASSES;
    InitCommonControlsEx(&controls);

    wchar_t path[MAX_PATH] = {};
    GetModuleFileNameW(NULL, path, MAX_PATH);
    g_state.exePath = path;
    g_state.rootDirectory = RootFromExecutable(g_state.exePath);
    g_state.currentTool = GetToolId(g_state.exePath);

    if (commandLine && wcsstr(commandLine, L"--open-tool=") != NULL)
    {
        const wchar_t* start = wcsstr(commandLine, L"--open-tool=") + 12;
        std::wstring value(start);
        while (!value.empty() && (value[0] == L'"' || value[0] == L' ')) value.erase(0, 1);
        const size_t quote = value.find(L'"');
        if (quote != std::wstring::npos) value = value.substr(0, quote);
        g_state.currentTool = value;
    }

    WNDCLASSEXW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = L"RelayLegacyPreviewWindow";
    if (!RegisterClassExW(&wc)) return 1;

    std::wstring windowTitle = L"Relay Studio - Windows XP UI Preview";
    const ToolEntry* tool = FindTool(g_state.currentTool);
    if (tool) windowTitle = std::wstring(L"Relay ") + tool->title + L" - Legacy UI Preview";

    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, windowTitle.c_str(), WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1280, 820, NULL, NULL, instance, NULL);
    if (!hwnd) return 2;

    HMENU menu = CreateMenu();
    HMENU file = CreatePopupMenu();
    AppendMenuW(file, MF_STRING, 2001, L"Exit");
    AppendMenuW(menu, MF_POPUP, (UINT_PTR)file, L"&File");
    SetMenu(hwnd, menu);

    ShowWindow(hwnd, showCommand);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0)
    {
        if (msg.message == WM_COMMAND && LOWORD(msg.wParam) == 2001)
        {
            DestroyWindow(hwnd);
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
