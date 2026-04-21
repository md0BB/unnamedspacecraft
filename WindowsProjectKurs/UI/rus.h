#pragma once
#include <windows.h>
#include <clocale>
#include <iostream>

class Rus {
public:
    static void setup() {
        SetConsoleOutputCP(1251);
        SetConsoleCP(1251);
        setlocale(LC_ALL, "Russian");
        setlocale(LC_NUMERIC, "C");
        std::locale::global(std::locale("Russian"));
    }
};