#pragma once
#include <string>
#include <iostream>

class UIHelper {
public:
    static void clearScreen();
    static void printHeader(const std::string& title);
    static void waitForEnter();
    static std::string getCurrentTimeMSK();
    static void printSeparator(char ch, int length);
};