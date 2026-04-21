#include "UIHelper.h"
#include <windows.h>
#include <ctime>

using namespace std;

void UIHelper::clearScreen() {
    system("cls");
}

void UIHelper::printHeader(const string& title) {
    cout << string(70, '=') << endl;
    cout << "  SPACE FLIGHT CONTROL SYSTEM" << endl;
    cout << "  Moscow Time (MSK, UTC+3)" << endl;
    cout << string(70, '=') << endl;
    if (!title.empty()) {
        cout << "\n  " << title << endl;
        cout << string(70, '-') << endl;
    }
}

void UIHelper::waitForEnter() {
    cout << "\n  Press Enter to continue...";
    cin.ignore(10000, '\n');
    cin.get();
}

string UIHelper::getCurrentTimeMSK() {
    time_t now = time(nullptr);
    struct tm timeinfo;
    localtime_s(&timeinfo, &now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
    return string(buffer);
}

void UIHelper::printSeparator(char ch, int length) {
    cout << string(length, ch) << endl;
}