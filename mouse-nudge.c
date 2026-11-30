#include <windows.h>

#include "resource.h"

#define NUDGE_TIMER 1
#define NUDGE_INTERVAL_MS 2000
#define NUDGE_DISTANCE 5
#define CLIENT_WIDTH 300
#define CLIENT_HEIGHT 88

static const WCHAR app_name[] = L"Mouse Nudge";
static HWND toggle_button;
static BOOL running;
static BOOL have_pointer_position;
static POINT pointer_position;
static LONG next_delta;

static BOOL request_awake(void)
{
    return SetThreadExecutionState(
        ES_CONTINUOUS | ES_DISPLAY_REQUIRED | ES_SYSTEM_REQUIRED) != 0;
}

static void start_nudging(HWND window)
{
    if (!SetTimer(window, NUDGE_TIMER, NUDGE_INTERVAL_MS, NULL)) {
        SetWindowTextW(window, L"Mouse Nudge - timer unavailable");
        return;
    }

    running = TRUE;
    have_pointer_position = GetCursorPos(&pointer_position);
    next_delta = NUDGE_DISTANCE;
    SetWindowTextW(toggle_button, L"Stop");
    SetWindowTextW(window, request_awake() ? app_name :
                   L"Mouse Nudge - power request failed");
}

static void stop_nudging(HWND window)
{
    if (!running)
        return;

    running = FALSE;
    KillTimer(window, NUDGE_TIMER);
    SetWindowTextW(toggle_button, L"Start");
    SetWindowTextW(window, SetThreadExecutionState(ES_CONTINUOUS) ? app_name :
                   L"Mouse Nudge - close to release power request");
}

static void nudge_if_idle(HWND window)
{
    BOOL awake = request_awake();
    BOOL input_ok = TRUE;
    POINT current;

    if (!GetCursorPos(&current)) {
        have_pointer_position = FALSE;
        input_ok = FALSE;
    } else {
        if (have_pointer_position && current.x == pointer_position.x &&
            current.y == pointer_position.y) {
            INPUT input = {0};
            input.type = INPUT_MOUSE;
            input.mi.dx = next_delta;
            input.mi.dy = next_delta;
            input.mi.dwFlags = MOUSEEVENTF_MOVE;

            if (SendInput(1, &input, (int)sizeof input) == 1) {
                next_delta = -next_delta;
                have_pointer_position = GetCursorPos(&current);
            } else {
                input_ok = FALSE;
            }
        } else {
            have_pointer_position = TRUE;
        }

        if (have_pointer_position)
            pointer_position = current;
    }

    SetWindowTextW(window, !awake ? L"Mouse Nudge - power request failed" :
                   !input_ok ? L"Mouse Nudge - mouse input unavailable" : app_name);
}

static LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    switch (message) {
    case WM_CREATE:
        toggle_button = CreateWindowW(L"BUTTON", L"Start",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            (CLIENT_WIDTH - 100) / 2, (CLIENT_HEIGHT - 32) / 2, 100, 32,
            window, NULL, ((const CREATESTRUCTW *)lparam)->hInstance, NULL);
        if (!toggle_button)
            return -1;
        SendMessageW(toggle_button, WM_SETFONT,
                     (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);
        return 0;
    case WM_SETFOCUS:
        SetFocus(toggle_button);
        return 0;
    case WM_COMMAND:
        if ((HWND)lparam == toggle_button && HIWORD(wparam) == BN_CLICKED) {
            if (running)
                stop_nudging(window);
            else
                start_nudging(window);
            return 0;
        }
        break;
    case WM_TIMER:
        if (wparam == NUDGE_TIMER && running) {
            nudge_if_idle(window);
            return 0;
        }
        break;
    case WM_DESTROY:
        stop_nudging(window);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(window, message, wparam, lparam);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous, PWSTR command_line, int show)
{
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT bounds = {0, 0, CLIENT_WIDTH, CLIENT_HEIGHT};
    WNDCLASSEXW window_class = {0};
    HWND window;
    MSG message;
    BOOL result;

    (void)previous;
    (void)command_line;
    window_class.cbSize = sizeof window_class;
    window_class.lpfnWndProc = window_proc;
    window_class.hInstance = instance;
    window_class.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(IDI_MOUSE_NUDGE));
    window_class.hCursor = LoadCursor(NULL, IDC_ARROW);
    window_class.hbrBackground = (HBRUSH)(INT_PTR)(COLOR_BTNFACE + 1);
    window_class.lpszClassName = L"MouseNudgeWindow";

    if (!RegisterClassExW(&window_class) || !AdjustWindowRect(&bounds, style, FALSE)) {
        MessageBoxW(NULL, L"Could not initialize the application window.",
                    app_name, MB_OK | MB_ICONERROR);
        return 1;
    }

    window = CreateWindowW(window_class.lpszClassName, app_name, style,
        CW_USEDEFAULT, CW_USEDEFAULT, bounds.right - bounds.left, bounds.bottom - bounds.top,
        NULL, NULL, instance, NULL);
    if (!window) {
        MessageBoxW(NULL, L"Could not create the application window.",
                    app_name, MB_OK | MB_ICONERROR);
        return 1;
    }

    ShowWindow(window, show);
    while ((result = GetMessageW(&message, NULL, 0, 0)) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return result == -1 ? 1 : (int)message.wParam;
}
