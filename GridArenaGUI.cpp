#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "BoardGame_Framework.h"
#include "NumericalTicTacToe.h"
#include "InfinityTicTacToe.h"
#include "MemoryTicTacToe.h"
#include "SUS.h"
#include "FourInARow.h"
#include "MisereTicTacToe.h"
#include "DiamondTicTacToe.h"
#include "Tic-Tac-Toe(5x5).h"
#include "Word Tic-tac-toe.h"
#include "PyramidTic-Tac-Toe.h"
#include "Tic-Tac-Toe(4x4).h"

using namespace std;

constexpr char WINDOW_CLASS[] = "GridArenaWindow";
const COLORREF CELL = RGB(44, 26, 88), WHITE = RGB(245, 240, 255), MUTED = RGB(190, 175, 230);
const COLORREF CYAN = RGB(70, 235, 255), PINK = RGB(255, 90, 180), GOLD = RGB(255, 210, 90);

struct GameInfo { const char* name; const char* description; COLORREF color; };
const GameInfo games[] = {
    {"Numerical Tic-Tac-Toe", "3 x 3 | Numbers 1-9", RGB(255, 190, 60)},
    {"Infinity Tic-Tac-Toe", "3 x 3 | Last six marks", RGB(70, 235, 255)},
    {"Memory Tic-Tac-Toe", "3 x 3 | Hidden marks", RGB(175, 120, 255)},
    {"SUS Game", "3 x 3 | Make S-U-S", RGB(255, 90, 140)},
    {"Four in a Row", "6 x 7 | Connect four", RGB(80, 150, 255)},
    {"Misere Tic-Tac-Toe", "3 x 3 | Avoid a line", RGB(255, 140, 70)},
    {"Diamond Tic-Tac-Toe", "7 x 7 | Diamond board", RGB(90, 240, 160)},
    {"Tic-Tac-Toe (5x5)", "5 x 5 | Extended board", RGB(240, 100, 240)},
    {"Word Tic-Tac-Toe", "3 x 3 | Make a word", RGB(250, 230, 90)},
    {"Pyramid Tic-Tac-Toe", "Pyramid | 9 cells", RGB(255, 170, 120)},
    {"Tic-Tac-Toe (4x4)", "4 x 4 | Move your pieces", RGB(120, 200, 255)}
};
const int GAME_COUNT = sizeof(games) / sizeof(games[0]);

enum class Screen { MENU, MODE, GAME };
enum class Mode { SMART, RANDOM, TWO_PLAYERS };

Screen currentScreen = Screen::MENU;
Mode currentMode = Mode::SMART;
int selectedGame = 0, selectedNumber = 1, mouseX = -1, mouseY = -1, tick = 0;
char selectedLetter = 'A';
int fromRow = -1, fromCol = -1;   // selected piece in the 4x4 game
string statusText;

shared_ptr<bgf::Board<char>> charBoard;
shared_ptr<bgf::Board<int>> intBoard;
unique_ptr<bgf::GameEngine<char>> charEngine;
unique_ptr<bgf::GameEngine<int>> intEngine;
HFONT titleFont, headingFont, normalFont;
RECT boardRect{};

bool hasSmart(int game) { return game >= 3; }

bool gameFinished() {
    if (charEngine) return charEngine->get_status() != bgf::GameStatus::IN_PROGRESS;
    if (intEngine) return intEngine->get_status() != bgf::GameStatus::IN_PROGRESS;
    return true;
}

void updateStatus() {
    if (charEngine)
        statusText = gameFinished() ? charEngine->get_status_message()
            : "Turn: " + charEngine->get_current_player().get_name();
    if (intEngine)
        statusText = gameFinished() ? intEngine->get_status_message()
            : "Turn: " + intEngine->get_current_player().get_name();
}

void clearGame() {
    charEngine.reset(); intEngine.reset();
    charBoard.reset(); intBoard.reset();
}

void createCharGame() {
    switch (selectedGame) {
    case 1: charBoard = make_shared<InfinityBoard>(); break;
    case 2: charBoard = make_shared<MemoryBoard>(); break;
    case 3: charBoard = make_shared<SUSBoard>(); break;
    case 4: charBoard = make_shared<FourInARowBoard>(); break;
    case 5: charBoard = make_shared<MisereBoard>(); break;
    case 6: charBoard = make_shared<DiamondBoard>(); break;
    case 7: charBoard = make_shared<FiveBoard>(); break;
    case 8: {
        auto word = make_shared<WordBoard>("dic.txt");
        if (!word->has_words()) { statusText = "Cannot load dic.txt"; return; }
        charBoard = word;
        break;
    }
    case 9: charBoard = make_shared<PyramidBoard>(); break;
    case 10: charBoard = make_shared<FourxFourBoard>(); break;
    default: return;
    }

    char first = selectedGame == 8 ? '1' : 'X';
    char second = selectedGame == 8 ? '2' : 'O';
    array<shared_ptr<bgf::Player<char>>, 2> players;
    players[0] = make_shared<bgf::Player<char>>("Player 1", first, bgf::PlayerType::HUMAN);

    if (currentMode == Mode::TWO_PLAYERS)
        players[1] = make_shared<bgf::Player<char>>("Player 2", second, bgf::PlayerType::HUMAN);
    else if (currentMode == Mode::SMART && selectedGame == 3)
        players[1] = make_shared<SUSAIPlayer>("Smart AI", second);
    else if (currentMode == Mode::SMART && selectedGame == 4)
        players[1] = make_shared<FourInARowAIPlayer>("Smart AI", second);
    else if (currentMode == Mode::SMART && selectedGame == 5)
        players[1] = make_shared<MisereMinimaxPlayer>("Smart AI", second);
    else if (currentMode == Mode::SMART && selectedGame == 6)
        players[1] = make_shared<DiamondMinimaxPlayer>("Smart AI", second);
    else if (currentMode == Mode::SMART && selectedGame == 7)
        players[1] = make_shared<FiveAIPlayer>("Smart AI", second);
    else if (currentMode == Mode::SMART && selectedGame == 8)
        players[1] = make_shared<WordAIPlayer>("Smart AI", second);
    else if (currentMode == Mode::SMART && selectedGame == 9)
        players[1] = make_shared<PyramidMinimaxPlayer>("Smart AI", second);
    else if (currentMode == Mode::SMART && selectedGame == 10)
        players[1] = make_shared<FourxFourAIPlayer>("Smart AI", second);
    else
        players[1] = make_shared<bgf::RandomPlayer<char>>("Random Computer", second);

    charEngine = make_unique<bgf::GameEngine<char>>(charBoard, players, nullptr);
}

void createNumberGame() {
    intBoard = make_shared<NumericalTicTacToe>();
    array<shared_ptr<bgf::Player<int>>, 2> players;
    players[0] = make_shared<bgf::Player<int>>("Player 1", 1, bgf::PlayerType::HUMAN);
    if (currentMode == Mode::TWO_PLAYERS)
        players[1] = make_shared<bgf::Player<int>>("Player 2", 2, bgf::PlayerType::HUMAN);
    else
        players[1] = make_shared<bgf::RandomPlayer<int>>("Random Computer", 2);
    intEngine = make_unique<bgf::GameEngine<int>>(intBoard, players, nullptr);
}

void newGame() {
    clearGame();
    selectedNumber = 1;
    selectedLetter = 'A';
    fromRow = fromCol = -1;
    if (selectedGame == 0) createNumberGame();
    else createCharGame();
    updateStatus();
}

// ---------- layout ----------
RECT gameCard(int i) {
    int x = 40 + (i % 3) * 345, y = 150 + (i / 3) * 135;
    return { x, y, x + 320, y + 115 };
}
RECT modeButton(int i) { return { 340, 230 + i * 110, 760, 315 + i * 110 }; }
RECT bottomButton(const RECT& client, int i) {
    int x = 35 + i * 205, y = client.bottom - 65;
    return { x, y, x + 185, y + 44 };
}
bool inside(const RECT& r, int x, int y) {
    return x >= r.left && x < r.right && y >= r.top && y < r.bottom;
}

// ---------- drawing ----------
COLORREF mix(COLORREF a, COLORREF b, int pct) {
    auto part = [pct](int x, int y) { return x + (y - x) * pct / 100; };
    return RGB(part(GetRValue(a), GetRValue(b)), part(GetGValue(a), GetGValue(b)),
               part(GetBValue(a), GetBValue(b)));
}
void drawText(HDC dc, const string& text, int x, int y, COLORREF color, HFONT font,
              UINT align = TA_LEFT) {
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    HGDIOBJ old = SelectObject(dc, font);
    SetTextAlign(dc, align);
    TextOutA(dc, x, y, text.c_str(), (int)text.size());
    SelectObject(dc, old);
}
void rounded(HDC dc, RECT r, COLORREF border, COLORREF fill, int radius = 20) {
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 3, border);
    HGDIOBJ oldBrush = SelectObject(dc, brush), oldPen = SelectObject(dc, pen);
    RoundRect(dc, r.left, r.top, r.right, r.bottom, radius, radius);
    SelectObject(dc, oldBrush); SelectObject(dc, oldPen);
    DeleteObject(brush); DeleteObject(pen);
}
void card(HDC dc, RECT r, const string& title, const string& note, COLORREF color) {
    bool hot = inside(r, mouseX, mouseY);
    if (hot) rounded(dc, { r.left - 5, r.top - 5, r.right + 5, r.bottom + 5 },
                     mix(color, WHITE, 30), color, 28);
    rounded(dc, r, mix(color, WHITE, hot ? 60 : 20), mix(RGB(20, 8, 50), color, hot ? 75 : 55));
    int cx = (r.left + r.right) / 2, h = r.bottom - r.top;
    drawText(dc, title, cx, r.top + (note.empty() ? h / 2 - 11 : h / 2 - 28), WHITE,
             headingFont, TA_CENTER);
    if (!note.empty())
        drawText(dc, note, cx, r.top + h / 2 + 10, WHITE, normalFont, TA_CENTER);
}
void drawSpace(HDC dc, const RECT& client) {
    for (int y = 0; y < client.bottom; y += 4) {
        int p = y * 100 / (client.bottom + 1);
        COLORREF c = p < 50 ? mix(RGB(10, 6, 40), RGB(70, 20, 120), p * 2)
                            : mix(RGB(70, 20, 120), RGB(12, 45, 100), (p - 50) * 2);
        RECT band = { 0, y, client.right, y + 4 };
        HBRUSH brush = CreateSolidBrush(c);
        FillRect(dc, &band, brush);
        DeleteObject(brush);
    }
    const COLORREF tint[3] = { WHITE, CYAN, PINK };
    for (int i = 0; i < 180; ++i) {
        int x = (i * 977 + tick * (1 + i % 3)) % (client.right + 1);
        int y = (i * 613) % (client.bottom + 1);
        int size = (i + tick / 4) % 11 == 0 ? 4 : 2;
        RECT star = { x, y, x + size, y + size };
        HBRUSH brush = CreateSolidBrush(tint[i % 3]);
        FillRect(dc, &star, brush);
        DeleteObject(brush);
    }
}
void drawMenu(HDC dc) {
    drawText(dc, "GRID ARENA", 560, 40, GOLD, titleFont, TA_CENTER);
    drawText(dc, "CHOOSE YOUR GAME", 560, 100, CYAN, headingFont, TA_CENTER);
    for (int i = 0; i < GAME_COUNT; ++i)
        card(dc, gameCard(i), games[i].name, games[i].description, games[i].color);
}
void drawModeMenu(HDC dc, const RECT& client) {
    drawText(dc, games[selectedGame].name, 550, 80, games[selectedGame].color, titleFont, TA_CENTER);
    drawText(dc, "Who do you want to play against?", 550, 160, WHITE, headingFont, TA_CENTER);
    card(dc, modeButton(0), "HUMAN", "Two players on this computer", CYAN);
    card(dc, modeButton(1), "RANDOM", "Computer picks random moves", GOLD);
    card(dc, modeButton(2), "SMART AI",
         hasSmart(selectedGame) ? "Computer that plans its moves" : "Not available for this game",
         hasSmart(selectedGame) ? PINK : RGB(110, 100, 130));
    card(dc, bottomButton(client, 0), "Back", "", PINK);
}
COLORREF markFill(const string& v) {
    if (v == "X") return RGB(0, 170, 230);
    if (v == "O") return RGB(240, 40, 140);
    if (v == "?") return RGB(130, 80, 220);
    if (selectedGame == 0) return (v[0] - '0') % 2 ? RGB(0, 170, 230) : RGB(240, 40, 140);
    const COLORREF palette[6] = { RGB(255, 140, 0), RGB(140, 70, 255), RGB(0, 185, 120),
                                  RGB(230, 50, 80), RGB(30, 110, 255), RGB(210, 50, 210) };
    return palette[v[0] % 6];
}

void drawBoard(HDC dc, const RECT& client) {
    if (!charEngine && !intEngine) return;
    vector<vector<string>> cells;
    if (charEngine) {
        for (const auto& line : charEngine->get_board().get_display_matrix()) {
            cells.emplace_back();
            for (char v : line)
                cells.back().push_back(v == '#' ? "#" : v == ' ' || v == '.' || v == 0 ? "" : string(1, v));
        }
    }
    else {
        for (const auto& line : intEngine->get_board().get_display_matrix()) {
            cells.emplace_back();
            for (int v : line) cells.back().push_back(v ? to_string(v) : "");
        }
    }
    if (cells.empty()) return;
    int rows = (int)cells.size(), cols = (int)cells[0].size();
    int size = min(min(650 / cols, 500 / rows), 110);
    int left = (client.right - size * cols) / 2, top = 165;
    boardRect = { left, top, left + size * cols, top + size * rows };
    COLORREF color = games[selectedGame].color;

    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) {
            if (selectedGame == 6 && !DiamondBoard::inside_diamond(r, c)) continue;
            if (cells[r][c] == "#") continue;   // outside the pyramid
            RECT cell = { left + c * size + 4, top + r * size + 4,
                          left + (c + 1) * size - 4, top + (r + 1) * size - 4 };
            bool hot = !gameFinished() && inside(cell, mouseX, mouseY);
            bool picked = r == fromRow && c == fromCol;
            const string& v = cells[r][c];
            // empty cells alternate between two colours; used cells take the mark's colour
            COLORREF fill = v.empty() ? mix(CELL, color, (r + c) % 2 ? 22 : 8) : markFill(v);
            if (hot || picked) fill = mix(fill, WHITE, picked ? 45 : 25);
            if (!v.empty()) {
                RECT halo = { cell.left - 3, cell.top - 3, cell.right + 3, cell.bottom + 3 };
                rounded(dc, halo, mix(fill, WHITE, (tick + r + c) % 20 < 10 ? 55 : 25), fill, 20);
            }
            rounded(dc, cell, v.empty() ? (hot ? WHITE : color) : WHITE, fill, 16);
            drawText(dc, v, (cell.left + cell.right) / 2, (cell.top + cell.bottom) / 2 - 22,
                     WHITE, titleFont, TA_CENTER);
        }
}
void drawGame(HDC dc, const RECT& client) {
    COLORREF color = games[selectedGame].color;
    drawText(dc, games[selectedGame].name, 40, 25, color, titleFont);
    rounded(dc, { 40, 80, client.right - 40, 120 }, color, mix(CELL, color, gameFinished() ? 60 : 10));
    drawText(dc, statusText, client.right / 2, 90, WHITE, headingFont, TA_CENTER);
    if (selectedGame == 8)
        drawText(dc, string("Choose letter with keyboard: ") + selectedLetter, 42, 132, GOLD, normalFont);
    if (selectedGame == 0)
        drawText(dc, string("Choose number with keyboard: ") + to_string(selectedNumber), 42, 132, GOLD, normalFont);
    if (selectedGame == 10)
        drawText(dc, "Click your piece, then an empty cell next to it", 42, 132, GOLD, normalFont);
    drawBoard(dc, client);
    card(dc, bottomButton(client, 0), "Back", "", PINK);
    card(dc, bottomButton(client, 1), "New Game", "", CYAN);
    const char* names[3] = { "Human", "Random", "Smart AI" };
    const Mode modes[3] = { Mode::TWO_PLAYERS, Mode::RANDOM, Mode::SMART };
    const COLORREF colors[3] = { CYAN, GOLD, PINK };
    for (int i = 0; i < 3; ++i) {
        bool available = i != 2 || hasSmart(selectedGame);
        RECT r = bottomButton(client, i + 2);
        card(dc, r, names[i], "", available ? colors[i] : RGB(110, 100, 130));
        if (currentMode == modes[i])   // underline the chosen opponent
            rounded(dc, { r.left + 25, r.bottom - 9, r.right - 25, r.bottom - 3 }, WHITE, WHITE, 6);
    }
}
void paintWindow(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC screen = BeginPaint(hwnd, &ps);
    RECT client;
    GetClientRect(hwnd, &client);
    HDC dc = CreateCompatibleDC(screen);   // draw off screen to stop flicker
    HBITMAP bitmap = CreateCompatibleBitmap(screen, client.right, client.bottom);
    HGDIOBJ old = SelectObject(dc, bitmap);

    drawSpace(dc, client);
    if (currentScreen == Screen::MENU) drawMenu(dc);
    else if (currentScreen == Screen::MODE) drawModeMenu(dc, client);
    else drawGame(dc, client);

    BitBlt(screen, 0, 0, client.right, client.bottom, dc, 0, 0, SRCCOPY);
    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
    EndPaint(hwnd, &ps);
}

// ---------- input ----------
void handleCellClick(int x, int y) {
    if (gameFinished() || !inside(boardRect, x, y)) return;
    int cols = charEngine ? charEngine->get_board().get_columns() : intEngine->get_board().get_columns();
    int size = (boardRect.right - boardRect.left) / cols;
    int row = (y - boardRect.top) / size, col = (x - boardRect.left) / size;

    if (intEngine) {
        if (intEngine->submit_move(bgf::Move<int>(row, col, selectedNumber)))
            intEngine->step_ai();
    }
    else {
        char symbol = selectedGame == 8 ? selectedLetter
            : charEngine->get_current_player().get_symbol();
        if (selectedGame == 10) {
            if (charEngine->get_board().get_cell(row, col) == symbol) {
                fromRow = row;
                fromCol = col;
            }
            else if (fromRow >= 0 &&
                     charEngine->submit_move(bgf::Move<char>(row, col, symbol, fromRow, fromCol))) {
                fromRow = fromCol = -1;
                charEngine->step_ai();
            }
        }
        else if (charEngine->submit_move(bgf::Move<char>(row, col, symbol)))
            charEngine->step_ai();
    }
    updateStatus();
}

void handleClick(HWND hwnd, int x, int y) {
    RECT client;
    GetClientRect(hwnd, &client);

    if (currentScreen == Screen::MENU) {
        for (int i = 0; i < GAME_COUNT; ++i)
            if (inside(gameCard(i), x, y)) {
                selectedGame = i;
                currentScreen = Screen::MODE;
                break;
            }
    }
    else if (currentScreen == Screen::MODE) {
        const Mode modes[3] = { Mode::TWO_PLAYERS, Mode::RANDOM, Mode::SMART };
        if (inside(bottomButton(client, 0), x, y)) currentScreen = Screen::MENU;
        for (int i = 0; i < 3; ++i)
            if (inside(modeButton(i), x, y) && (i != 2 || hasSmart(selectedGame))) {
                currentMode = modes[i];
                currentScreen = Screen::GAME;
                newGame();
                break;
            }
    }
    else if (inside(bottomButton(client, 0), x, y)) {
        clearGame();
        currentScreen = Screen::MENU;
    }
    else if (inside(bottomButton(client, 1), x, y)) newGame();
    else {
        const Mode modes[3] = { Mode::TWO_PLAYERS, Mode::RANDOM, Mode::SMART };
        for (int i = 0; i < 3; ++i)
            if (inside(bottomButton(client, i + 2), x, y)) {
                if (i != 2 || hasSmart(selectedGame)) {
                    currentMode = modes[i];
                    newGame();
                }
                return;
            }
        handleCellClick(x, y);
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        titleFont = CreateFontA(40, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        headingFont = CreateFontA(21, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        normalFont = CreateFontA(16, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        SetTimer(hwnd, 1, 60, nullptr);
        return 0;
    case WM_TIMER:
        ++tick;
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT:
        paintWindow(hwnd);
        return 0;
    case WM_MOUSEMOVE:
        mouseX = LOWORD(lParam);
        mouseY = HIWORD(lParam);
        return 0;
    case WM_CHAR: {
        char key = (char)wParam;
        if (key >= 'a' && key <= 'z') key = (char)(key - 'a' + 'A');
        if (selectedGame == 8 && key >= 'A' && key <= 'Z') selectedLetter = key;
        if (selectedGame == 0 && key >= '1' && key <= '9') selectedNumber = key - '0';
        return 0;
    }
    case WM_LBUTTONDOWN:
        handleClick(hwnd, LOWORD(lParam), HIWORD(lParam));
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    case WM_DESTROY:
        KillTimer(hwnd, 1);
        DeleteObject(titleFont); DeleteObject(headingFont); DeleteObject(normalFont);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, message, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int showCommand) {
    WNDCLASSA wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = WINDOW_CLASS;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    if (!RegisterClassA(&wc)) {
        MessageBoxA(nullptr, "RegisterClass failed", "GridArena Error", MB_OK);
        return 1;
    }
    HWND hwnd = CreateWindowA(WINDOW_CLASS, "GridArena - Galaxy", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1120, 850, nullptr, nullptr, instance, nullptr);
    if (!hwnd) {
        MessageBoxA(nullptr, "CreateWindow failed", "GridArena Error", MB_OK);
        return 1;
    }
    ShowWindow(hwnd, showCommand);
    UpdateWindow(hwnd);
    MSG message{};
    while (GetMessageA(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
    return (int)message.wParam;
}
