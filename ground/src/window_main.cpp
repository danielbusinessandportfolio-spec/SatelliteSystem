#include <windows.h>

#include "satellite/flight_computer.hpp"

#include <cwchar>
#include <cstdint>

namespace {

constexpr int kToggleModeButton = 1001;
constexpr UINT_PTR kTelemetryTimer = 1;

struct AppState {
    satellite::FlightComputer flightComputer;
    bool standby = true;
    std::uint32_t tick = 0;
    HWND toggleButton = nullptr;
};

void DrawTextBlock(
    HDC dc,
    int x,
    int y,
    int width,
    int height,
    const wchar_t* text,
    int fontSize,
    COLORREF color,
    bool bold = false
) {
    HFONT font = CreateFontW(
        -fontSize, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL,
        FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI"
    );
    HGDIOBJ oldFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);

    RECT bounds{x, y, x + width, y + height};
    DrawTextW(dc, text, -1, &bounds, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    SelectObject(dc, oldFont);
    DeleteObject(font);
}

void DrawCard(HDC dc, int x, int y, int width, int height) {
    HBRUSH brush = CreateSolidBrush(RGB(23, 32, 51));
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(38, 51, 74));
    HGDIOBJ oldBrush = SelectObject(dc, brush);
    HGDIOBJ oldPen = SelectObject(dc, pen);

    RoundRect(dc, x, y, x + width, y + height, 14, 14);

    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

void PaintDashboard(HWND hwnd, AppState& state) {
    PAINTSTRUCT paint{};
    HDC dc = BeginPaint(hwnd, &paint);

    RECT client{};
    GetClientRect(hwnd, &client);
    HBRUSH background = CreateSolidBrush(RGB(11, 18, 32));
    FillRect(dc, &client, background);
    DeleteObject(background);

    const int width = client.right - client.left;
    DrawTextBlock(dc, 32, 22, width - 64, 44, L"SatelliteSystem", 30,
                  RGB(239, 244, 255), true);
    DrawTextBlock(dc, 34, 67, width - 68, 30,
                  L"Ground station  |  simulated telemetry", 15,
                  RGB(145, 160, 183));

    const COLORREF modeColor = state.standby
        ? RGB(46, 204, 140)
        : RGB(241, 184, 76);
    HBRUSH modeBrush = CreateSolidBrush(state.standby
        ? RGB(20, 67, 57)
        : RGB(79, 57, 25));
    RECT modeBounds{width - 166, 30, width - 32, 68};
    FillRect(dc, &modeBounds, modeBrush);
    DeleteObject(modeBrush);
    DrawTextBlock(dc, width - 158, 31, 118, 36,
                  state.standby ? L"STANDBY" : L"SAFE",
                  14, modeColor, true);

    const int margin = 32;
    const int gap = 14;
    const int cardY = 132;
    const int cardHeight = 132;
    const int cardWidth = (width - 2 * margin - 3 * gap) / 4;
    const auto& telemetry = state.flightComputer.telemetry();

    wchar_t uptimeText[64]{};
    wchar_t sequenceText[64]{};
    wchar_t voltageText[64]{};
    wchar_t temperatureText[64]{};
    std::swprintf(uptimeText, 64, L"%u s",
                  static_cast<unsigned>(telemetry.uptimeMs / 1000));
    std::swprintf(sequenceText, 64, L"%u",
                  static_cast<unsigned>(telemetry.sequence));
    std::swprintf(voltageText, 64, L"%.2f V",
                  static_cast<double>(telemetry.sensors.busVoltageV));
    std::swprintf(temperatureText, 64, L"%.1f C",
                  static_cast<double>(telemetry.sensors.temperatureC));

    const wchar_t* labels[] = {
        L"UPTIME", L"PACKETS", L"BUS VOLTAGE", L"TEMPERATURE"
    };
    const wchar_t* values[] = {
        uptimeText, sequenceText, voltageText, temperatureText
    };

    for (int index = 0; index < 4; ++index) {
        const int x = margin + index * (cardWidth + gap);
        DrawCard(dc, x, cardY, cardWidth, cardHeight);
        DrawTextBlock(dc, x + 17, cardY + 17, cardWidth - 34, 28,
                      labels[index], 11, RGB(145, 160, 183), true);
        DrawTextBlock(dc, x + 17, cardY + 55, cardWidth - 34, 48,
                      values[index], 23, RGB(239, 244, 255), true);
    }

    DrawTextBlock(dc, 34, 295, width - 68, 30,
                  L"Flight computer status", 16, RGB(239, 244, 255), true);
    DrawTextBlock(dc, 34, 328, width - 68, 28,
                  L"Telemetry is generated locally by the desktop simulator.",
                  13, RGB(145, 160, 183));
    EndPaint(hwnd, &paint);
}

LRESULT CALLBACK WindowProcedure(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
) {
    auto* state = reinterpret_cast<AppState*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA)
    );

    switch (message) {
    case WM_NCCREATE: {
        const auto* createInfo =
            reinterpret_cast<const CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(
            hwnd,
            GWLP_USERDATA,
            reinterpret_cast<LONG_PTR>(createInfo->lpCreateParams)
        );
        return TRUE;
    }
    case WM_CREATE:
        state = reinterpret_cast<AppState*>(
            GetWindowLongPtrW(hwnd, GWLP_USERDATA)
        );
        state->flightComputer.setMode(satellite::protocol::FlightMode::Standby);
        state->toggleButton = CreateWindowW(
            L"BUTTON",
            L"Toggle SAFE / STANDBY",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            32, 382, 230, 44,
            hwnd,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(kToggleModeButton)),
            GetModuleHandleW(nullptr),
            nullptr
        );
        SetTimer(hwnd, kTelemetryTimer, 1000, nullptr);
        return 0;
    case WM_SIZE:
        if (state && state->toggleButton) {
            const int height = HIWORD(lParam);
            MoveWindow(state->toggleButton, 32, height - 64, 230, 40, TRUE);
        }
        return 0;
    case WM_COMMAND:
        if (LOWORD(wParam) == kToggleModeButton && state) {
            state->standby = !state->standby;
            state->flightComputer.setMode(
                state->standby
                    ? satellite::protocol::FlightMode::Standby
                    : satellite::protocol::FlightMode::Safe
            );
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    case WM_TIMER:
        if (wParam == kTelemetryTimer && state) {
            ++state->tick;
            const float voltage =
                7.4F - 0.01F * static_cast<float>(state->tick % 10);
            const float temperature =
                21.0F + 0.3F * static_cast<float>(state->tick % 8);
            state->flightComputer.update(
                1000,
                satellite::protocol::SensorSnapshot{voltage, temperature}
            );
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    case WM_PAINT:
        if (state) {
            PaintDashboard(hwnd, *state);
            return 0;
        }
        break;
    case WM_DESTROY:
        KillTimer(hwnd, kTelemetryTimer);
        PostQuitMessage(0);
        return 0;
    default:
        break;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand) {
    AppState state{};

    const wchar_t* className = L"SatelliteSystemDashboardWindow";
    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = WindowProcedure;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    windowClass.lpszClassName = className;

    if (!RegisterClassExW(&windowClass)) {
        return 1;
    }

    HWND hwnd = CreateWindowExW(
        0,
        className,
        L"SatelliteSystem - Ground Station",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        900, 540,
        nullptr, nullptr, instance, &state
    );
    if (!hwnd) {
        return 1;
    }

    ShowWindow(hwnd, showCommand);
    UpdateWindow(hwnd);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}