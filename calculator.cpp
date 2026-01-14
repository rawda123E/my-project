#define UNICODE
#define _UNICODE

#include <windows.h>
#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <cmath>  // For M_PI

// Global variables
HWND hDisplay;
HWND hHistory;
std::string currentNumber = "0";
std::string previousNumber = "";
std::string operation = "";
double memory = 0.0;
bool newNumber = true;

// Button IDs
#define ID_DISPLAY 1000
#define ID_HISTORY 1001
#define BTN_0 100
#define BTN_1 101
#define BTN_2 102
#define BTN_3 103
#define BTN_4 104
#define BTN_5 105
#define BTN_6 106
#define BTN_7 107
#define BTN_8 108
#define BTN_9 109
#define BTN_DOT 110
#define BTN_ADD 120
#define BTN_SUB 121
#define BTN_MUL 122
#define BTN_DIV 123
#define BTN_EQUALS 124
#define BTN_CLEAR 125
#define BTN_BACKSPACE 126
#define BTN_SIGN 127
#define BTN_PERCENT 128
#define BTN_SQRT 130
#define BTN_SQUARE 131
#define BTN_INVERSE 132
#define BTN_SIN 140
#define BTN_COS 141
#define BTN_TAN 142
#define BTN_LOG 143
#define BTN_LN 144
#define BTN_EXP 145
#define BTN_PI 146
#define BTN_E 147
#define BTN_MS 150
#define BTN_MR 151
#define BTN_MC 152
#define BTN_MPLUS 153

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void CreateControls(HWND hwnd);
void HandleButtonClick(int id);
void UpdateDisplay();
void Calculate();
void AddToHistory(const std::string& text);
std::string FormatNumber(double num);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"CalculatorWindowClass";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        L"Advanced Calculator",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 520, 720,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) return 0;

    CreateControls(hwnd);
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        case WM_COMMAND:
            if (HIWORD(wParam) == BN_CLICKED) {
                HandleButtonClick(LOWORD(wParam));
            }
            return 0;

        case WM_CTLCOLORSTATIC: {
            HDC hdcStatic = (HDC)wParam;
            SetTextColor(hdcStatic, RGB(0, 0, 0));
            SetBkColor(hdcStatic, RGB(250, 250, 250));
            return (INT_PTR)CreateSolidBrush(RGB(250, 250, 250));
        }
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void CreateControls(HWND hwnd) {
    hHistory = CreateWindow(
        L"STATIC", L"",
        WS_CHILD | WS_VISIBLE | SS_RIGHT,
        10, 10, 480, 30,
        hwnd, (HMENU)ID_HISTORY, NULL, NULL
    );

    hDisplay = CreateWindow(
        L"STATIC", L"0",
        WS_CHILD | WS_VISIBLE | SS_RIGHT | WS_BORDER,
        10, 50, 480, 70,
        hwnd, (HMENU)ID_DISPLAY, NULL, NULL
    );

    HFONT hBigFont = CreateFont(40, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    SendMessage(hDisplay, WM_SETFONT, (WPARAM)hBigFont, TRUE);

    HFONT hSmallFont = CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    SendMessage(hHistory, WM_SETFONT, (WPARAM)hSmallFont, TRUE);

    auto CreateBtn = [hwnd](const wchar_t* text, int x, int y, int w, int h, int id) {
        HWND btn = CreateWindow(
            L"BUTTON", text,
            WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            x, y, w, h,
            hwnd, (HMENU)(intptr_t)id, NULL, NULL
        );
        HFONT btnFont = CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
            DEFAULT_PITCH | FF_DONTCARE, L"Arial");
        SendMessage(btn, WM_SETFONT, (WPARAM)btnFont, TRUE);
    };

    int startY = 130;
    int btnW = 90;
    int btnH = 60;
    int spacing = 12;

    CreateBtn(L"MC", 10, startY, btnW, btnH, BTN_MC);
    CreateBtn(L"MR", 10 + (btnW + spacing), startY, btnW, btnH, BTN_MR);
    CreateBtn(L"MS", 10 + 2*(btnW + spacing), startY, btnW, btnH, BTN_MS);
    CreateBtn(L"M+", 10 + 3*(btnW + spacing), startY, btnW, btnH, BTN_MPLUS);
    CreateBtn(L"C", 10 + 4*(btnW + spacing), startY, btnW, btnH, BTN_CLEAR);

    startY += btnH + spacing;

    CreateBtn(L"sin", 10, startY, btnW, btnH, BTN_SIN);
    CreateBtn(L"cos", 10 + (btnW + spacing), startY, btnW, btnH, BTN_COS);
    CreateBtn(L"tan", 10 + 2*(btnW + spacing), startY, btnW, btnH, BTN_TAN);
    CreateBtn(L"√", 10 + 3*(btnW + spacing), startY, btnW, btnH, BTN_SQRT);
    CreateBtn(L"⌫", 10 + 4*(btnW + spacing), startY, btnW, btnH, BTN_BACKSPACE);

    startY += btnH + spacing;

    CreateBtn(L"log", 10, startY, btnW, btnH, BTN_LOG);
    CreateBtn(L"ln", 10 + (btnW + spacing), startY, btnW, btnH, BTN_LN);
    CreateBtn(L"e^x", 10 + 2*(btnW + spacing), startY, btnW, btnH, BTN_EXP);
    CreateBtn(L"x²", 10 + 3*(btnW + spacing), startY, btnW, btnH, BTN_SQUARE);
    CreateBtn(L"1/x", 10 + 4*(btnW + spacing), startY, btnW, btnH, BTN_INVERSE);

    startY += btnH + spacing;

    CreateBtn(L"π", 10, startY, btnW, btnH, BTN_PI);
    CreateBtn(L"e", 10 + (btnW + spacing), startY, btnW, btnH, BTN_E);
    CreateBtn(L"%", 10 + 2*(btnW + spacing), startY, btnW, btnH, BTN_PERCENT);
    CreateBtn(L"±", 10 + 3*(btnW + spacing), startY, btnW, btnH, BTN_SIGN);
    CreateBtn(L"÷", 10 + 4*(btnW + spacing), startY, btnW, btnH, BTN_DIV);

    startY += btnH + spacing;

    CreateBtn(L"7", 10, startY, btnW, btnH, BTN_7);
    CreateBtn(L"8", 10 + (btnW + spacing), startY, btnW, btnH, BTN_8);
    CreateBtn(L"9", 10 + 2*(btnW + spacing), startY, btnW, btnH, BTN_9);
    CreateBtn(L"×", 10 + 3*(btnW + spacing), startY, btnW + spacing, btnH * 2 + spacing, BTN_MUL);

    startY += btnH + spacing;

    CreateBtn(L"4", 10, startY, btnW, btnH, BTN_4);
    CreateBtn(L"5", 10 + (btnW + spacing), startY, btnW, btnH, BTN_5);
    CreateBtn(L"6", 10 + 2*(btnW + spacing), startY, btnW, btnH, BTN_6);
    CreateBtn(L"−", 10 + 3*(btnW + spacing), startY, btnW + spacing, btnH * 2 + spacing, BTN_SUB);

    startY += btnH + spacing;

    CreateBtn(L"1", 10, startY, btnW, btnH, BTN_1);
    CreateBtn(L"2", 10 + (btnW + spacing), startY, btnW, btnH, BTN_2);
    CreateBtn(L"3", 10 + 2*(btnW + spacing), startY, btnW, btnH, BTN_3);
    CreateBtn(L"+", 10 + 3*(btnW + spacing), startY, btnW + spacing, btnH * 3 + 2*spacing, BTN_ADD);

    startY += btnH + spacing;

    CreateBtn(L"0", 10, startY, btnW * 2 + spacing, btnH, BTN_0);
    CreateBtn(L".", 10 + 2*(btnW + spacing), startY, btnW, btnH, BTN_DOT);
    CreateBtn(L"=", 10 + 3*(btnW + spacing), startY, btnW + spacing, btnH * 3 + 2*spacing, BTN_EQUALS);

    UpdateDisplay();
}

void HandleButtonClick(int id) {
    if (id >= BTN_0 && id <= BTN_9) {
        if (newNumber || currentNumber == "0") {
            currentNumber = "";
            newNumber = false;
        }
        currentNumber += '0' + (id - BTN_0);
        UpdateDisplay();
        return;
    }

    switch (id) {
        case BTN_DOT:
            if (newNumber) {
                currentNumber = "0";
                newNumber = false;
            }
            if (currentNumber.find('.') == std::string::npos) currentNumber += ".";
            UpdateDisplay();
            break;

        case BTN_ADD: case BTN_SUB: case BTN_MUL: case BTN_DIV:
            if (!operation.empty() && !newNumber) Calculate();
            previousNumber = currentNumber;
            operation = (id == BTN_ADD ? "+" : id == BTN_SUB ? "-" : id == BTN_MUL ? "×" : "÷");
            newNumber = true;
            AddToHistory(previousNumber + " " + operation);
            break;

        case BTN_EQUALS:
            if (!operation.empty()) Calculate();
            break;

        case BTN_CLEAR:
            currentNumber = "0";
            previousNumber = "";
            operation = "";
            newNumber = true;
            AddToHistory("");
            UpdateDisplay();
            break;

        case BTN_BACKSPACE:
            if (!newNumber && currentNumber.size() > 1) {
                currentNumber.pop_back();
            } else {
                currentNumber = "0";
            }
            UpdateDisplay();
            break;

        case BTN_SIGN:
            if (currentNumber != "0") {
                currentNumber = (currentNumber[0] == '-' ? currentNumber.substr(1) : "-" + currentNumber);
                UpdateDisplay();
            }
            break;

        case BTN_PERCENT: {
            double val = std::stod(currentNumber) / 100.0;
            currentNumber = FormatNumber(val);
            UpdateDisplay();
            break;
        }

        case BTN_SQRT: {
            double val = std::stod(currentNumber);
            currentNumber = (val < 0 ? "Error" : FormatNumber(std::sqrt(val)));
            UpdateDisplay();
            break;
        }

        case BTN_SQUARE: {
            double val = std::stod(currentNumber);
            currentNumber = FormatNumber(val * val);
            UpdateDisplay();
            break;
        }

        case BTN_INVERSE: {
            double val = std::stod(currentNumber);
            currentNumber = (val == 0.0 ? "Error" : FormatNumber(1.0 / val));
            UpdateDisplay();
            break;
        }

        case BTN_SIN: case BTN_COS: case BTN_TAN: {
            double angle = std::stod(currentNumber) * M_PI / 180.0;
            double res = (id == BTN_SIN ? sin(angle) : id == BTN_COS ? cos(angle) : tan(angle));
            currentNumber = FormatNumber(res);
            UpdateDisplay();
            break;
        }

        case BTN_LOG: {
            double val = std::stod(currentNumber);
            currentNumber = (val <= 0 ? "Error" : FormatNumber(std::log10(val)));
            UpdateDisplay();
            break;
        }

        case BTN_LN: {
            double val = std::stod(currentNumber);
            currentNumber = (val <= 0 ? "Error" : FormatNumber(std::log(val)));
            UpdateDisplay();
            break;
        }

        case BTN_EXP: {
            currentNumber = FormatNumber(std::exp(std::stod(currentNumber)));
            UpdateDisplay();
            break;
        }

        case BTN_PI:
            currentNumber = FormatNumber(M_PI);
            newNumber = false;
            UpdateDisplay();
            break;

        case BTN_E:
            currentNumber = FormatNumber(std::exp(1.0));
            newNumber = false;
            UpdateDisplay();
            break;

        case BTN_MS:
            memory = std::stod(currentNumber);
            break;

        case BTN_MR:
            currentNumber = FormatNumber(memory);
            newNumber = false;
            UpdateDisplay();
            break;

        case BTN_MC:
            memory = 0.0;
            break;

        case BTN_MPLUS:
            memory += std::stod(currentNumber);
            break;
    }
}

void Calculate() {
    if (operation.empty()) return;

    double prev = std::stod(previousNumber);
    double curr = std::stod(currentNumber);
    double result = 0.0;

    if (operation == "+") result = prev + curr;
    else if (operation == "-") result = prev - curr;
    else if (operation == "×") result = prev * curr;
    else if (operation == "÷") {
        if (curr == 0.0) {
            currentNumber = "Error";
            UpdateDisplay();
            return;
        }
        result = prev / curr;
    }

    currentNumber = FormatNumber(result);
    AddToHistory(previousNumber + " " + operation + " " + currentNumber + " = " + currentNumber);

    previousNumber = "";
    operation = "";
    newNumber = true;
    UpdateDisplay();
}

void UpdateDisplay() {
    SetWindowTextA(hDisplay, currentNumber.c_str());
}

void AddToHistory(const std::string& text) {
    SetWindowTextA(hHistory, text.c_str());
}

std::string FormatNumber(double num) {
    if (std::isnan(num) || std::isinf(num)) return "Error";

    std::ostringstream ss;
    ss << std::fixed << std::setprecision(12) << num;
    std::string s = ss.str();

    s.erase(s.find_last_not_of('0') + 1, std::string::npos);
    if (!s.empty() && s.back() == '.') s.pop_back();

    return s;
}