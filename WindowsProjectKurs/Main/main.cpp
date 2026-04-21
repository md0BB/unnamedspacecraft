#include "rus.h"
#include "Database.h"
#include "MainMenu.h"
#include "UIHelper.h"
#include <windows.h>
#include <string>

// Глобальные объекты
Database g_db;
MainMenu* g_menu = nullptr;
HWND g_hwnd = nullptr;

// Оконная процедура
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        g_hwnd = hwnd;

        CreateWindowW(L"BUTTON", L"Spacecraft Management",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            10, 10, 220, 40, hwnd, (HMENU)1, GetModuleHandle(nullptr), nullptr);

        CreateWindowW(L"BUTTON", L"Telemetry Monitoring",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            10, 60, 220, 40, hwnd, (HMENU)2, GetModuleHandle(nullptr), nullptr);

        CreateWindowW(L"BUTTON", L"Send Commands",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            10, 110, 220, 40, hwnd, (HMENU)3, GetModuleHandle(nullptr), nullptr);

        CreateWindowW(L"BUTTON", L"Update Telemetry",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            10, 160, 220, 40, hwnd, (HMENU)4, GetModuleHandle(nullptr), nullptr);

        CreateWindowW(L"BUTTON", L"Reports",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            10, 210, 220, 40, hwnd, (HMENU)5, GetModuleHandle(nullptr), nullptr);

        CreateWindowW(L"BUTTON", L"Exit",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            10, 260, 220, 40, hwnd, (HMENU)0, GetModuleHandle(nullptr), nullptr);

        CreateWindowW(L"LISTBOX", nullptr,
            WS_CHILD | WS_VISIBLE | WS_BORDER | LBS_NOTIFY | WS_VSCROLL,
            250, 10, 320, 300, hwnd, (HMENU)100, GetModuleHandle(nullptr), nullptr);

        CreateWindowW(L"EDIT", L"Select a spacecraft to view telemetry",
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE | ES_READONLY | WS_VSCROLL,
            250, 320, 320, 150, hwnd, (HMENU)101, GetModuleHandle(nullptr), nullptr);

        PostMessage(hwnd, WM_USER + 1, 0, 0);
        break;
    }

    case WM_USER + 1: {
        HWND hList = GetDlgItem(hwnd, 100);
        SendMessage(hList, LB_RESETCONTENT, 0, 0);

        auto spacecraft = g_db.getAllSpacecraft();
        for (const auto& sc : spacecraft) {
            std::string item = "[" + std::to_string(sc.id) + "] " + sc.name + " (" + sc.type + ")";
            std::wstring witem(item.begin(), item.end());
            SendMessageW(hList, LB_ADDSTRING, 0, (LPARAM)witem.c_str());
        }
        break;
    }

    case WM_COMMAND: {
        int btnId = LOWORD(wParam);

        if (btnId == 100) {
            if (HIWORD(wParam) == LBN_SELCHANGE) {
                HWND hList = GetDlgItem(hwnd, 100);
                int index = (int)SendMessage(hList, LB_GETCURSEL, 0, 0);
                if (index != LB_ERR) {
                    auto spacecraft = g_db.getAllSpacecraft();
                    if (index < (int)spacecraft.size()) {
                        int id = spacecraft[index].id;
                        Spacecraft sc = g_db.getSpacecraft(id);
                        TelemetryData tel = g_db.getLatestTelemetry(id);

                        std::string info = "=== SPACECRAFT INFO ===\r\n";
                        info += "Name: " + sc.name + "\r\n";
                        info += "Type: " + sc.type + "\r\n";
                        info += "Altitude: " + std::to_string((int)sc.altitude) + " km\r\n";
                        info += "Velocity: " + std::to_string(sc.velocity) + " km/s\r\n";
                        info += "Status: " + sc.status + "\r\n\r\n";

                        if (tel.id != -1) {
                            info += "=== TELEMETRY ===\r\n";
                            info += "Temperature: " + std::to_string((int)tel.temperature) + " C\r\n";
                            info += "Battery: " + std::to_string((int)tel.battery) + "%\r\n";
                            info += "Fuel: " + std::to_string((int)tel.fuel) + "%\r\n";
                        }
                        else {
                            info += "No telemetry data available.\r\n";
                        }

                        std::wstring winfo(info.begin(), info.end());
                        SetWindowTextW(GetDlgItem(hwnd, 101), winfo.c_str());
                    }
                }
            }
        }
        else if (btnId >= 0 && btnId <= 5) {
            if (g_menu) {
                g_menu->processMainChoice(btnId);
                PostMessage(hwnd, WM_USER + 1, 0, 0);
            }
        }
        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

// Точка входа с правильными аннотациями
int WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPSTR lpCmdLine,
    _In_ int nCmdShow
) {
    // Подавляем предупреждение о неиспользуемых параметрах
    (void)hPrevInstance;
    (void)lpCmdLine;

    Rus::setup();

    if (!g_db.connect()) {
        MessageBoxA(nullptr, "Failed to connect to database!", "Error", MB_OK);
        return 1;
    }

    g_db.createTables();

    MainMenu menu(g_db);
    g_menu = &menu;

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"UAVControlSystem";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);

    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(0, L"UAVControlSystem", L"UAV Flight Control System",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 600, 550,
        nullptr, nullptr, hInstance, nullptr);

    if (!hwnd) return 1;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    g_db.close();
    return 0;
}