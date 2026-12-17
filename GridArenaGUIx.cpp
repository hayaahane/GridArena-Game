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

const COLORREF CELL = RGB(35, 20, 75);
const COLORREF WHITE = RGB(250, 245, 255);
const COLORREF MUTED = RGB(190, 175, 230);

const COLORREF CYAN = RGB(0, 230, 255);
const COLORREF PINK = RGB(255, 65, 170);
const COLORREF GOLD = RGB(255, 205, 65);
const COLORREF PURPLE = RGB(155, 80, 255);
const COLORREF BLUE = RGB(65, 120, 255);
const COLORREF GREEN = RGB(50, 230, 160);
const COLORREF ORANGE = RGB(255, 130, 65);

struct GameInfo {
    const char* name;
    const char* description;
    COLORREF color;
};

const GameInfo games[] = {
    {"Numerical Tic-Tac-Toe", "3 x 3 | Numbers 1-9", GOLD},
    {"Infinity Tic-Tac-Toe", "3 x 3 | Last six marks", CYAN},
    {"Memory Tic-Tac-Toe", "3 x 3 | Hidden marks", PURPLE},
    {"SUS Game", "3 x 3 | Make S-U-S", PINK},
    {"Four in a Row", "6 x 7 | Connect four", BLUE},
    {"Misere Tic-Tac-Toe", "3 x 3 | Avoid a line", ORANGE},
    {"Diamond Tic-Tac-Toe", "7 x 7 | Diamond board", GREEN},
    {"Tic-Tac-Toe (5x5)", "5 x 5 | Extended board", PURPLE},
    {"Word Tic-Tac-Toe", "3 x 3 | Make a word", GOLD},
    {"Pyramid Tic-Tac-Toe", "Pyramid | 9 cells", ORANGE},
    {"Tic-Tac-Toe (4x4)", "4 x 4 | Move your pieces", CYAN}
};

const int GAME_COUNT = sizeof(games) / sizeof(games[0]);

enum class Screen {
    MENU,
    MODE,
    GAME
};

enum class Mode {
    SMART,
    RANDOM,
    TWO_PLAYERS
};

Screen currentScreen = Screen::MENU;
Mode currentMode = Mode::SMART;

int selectedGame = 0;
int selectedNumber = 1;
int mouseX = -1, mouseY = -1;
int tick = 0;

char selectedLetter = 'A';

int fromRow = -1, fromCol = -1;

string statusText;

shared_ptr<bgf::Board<char>> charBoard;
shared_ptr<bgf::Board<int>> intBoard;

unique_ptr<bgf::GameEngine<char>> charEngine;
unique_ptr<bgf::GameEngine<int>> intEngine;

HFONT titleFont, headingFont, normalFont;

RECT boardRect{};

bool hasSmart(int game) {
    return game >= 3;
}

bool gameFinished() {
    if (charEngine)
        return charEngine->get_status() != bgf::GameStatus::IN_PROGRESS;

    if (intEngine)
        return intEngine->get_status() != bgf::GameStatus::IN_PROGRESS;

    return true;
}

void updateStatus() {
    if (charEngine)
        statusText = gameFinished()
            ? charEngine->get_status_message()
            : "Turn: " + charEngine->get_current_player().get_name();

    if (intEngine)
        statusText = gameFinished()
            ? intEngine->get_status_message()
            : "Turn: " + intEngine->get_current_player().get_name();
}

void clearGame() {
    charEngine.reset();
    intEngine.reset();

    charBoard.reset();
    intBoard.reset();
}

void createCharGame() {

    switch (selectedGame) {

    case 1:
        charBoard = make_shared<InfinityBoard>();
        break;

    case 2:
        charBoard = make_shared<MemoryBoard>();
        break;

    case 3:
        charBoard = make_shared<SUSBoard>();
        break;

    case 4:
        charBoard = make_shared<FourInARowBoard>();
        break;

    case 5:
        charBoard = make_shared<MisereBoard>();
        break;

    case 6:
        charBoard = make_shared<DiamondBoard>();
        break;

    case 7:
        charBoard = make_shared<FiveBoard>();
        break;

    case 8: {
        auto word = make_shared<WordBoard>("dic.txt");

        if (!word->has_words()) {
            statusText = "Cannot load dic.txt";
            return;
        }

        charBoard = word;
        break;
    }

    case 9:
        charBoard = make_shared<PyramidBoard>();
        break;

    case 10:
        charBoard = make_shared<FourxFourBoard>();
        break;

    default:
        return;
    }

    char first = (selectedGame == 3) ? 'S' : (selectedGame == 8 ? '1' : 'X');
    char second = (selectedGame == 3) ? 'U' : (selectedGame == 8 ? '2' : 'O');

    array<shared_ptr<bgf::Player<char>>, 2> players;

    players[0] = make_shared<bgf::Player<char>>(
        "Player 1", first, bgf::PlayerType::HUMAN
    );

    if (currentMode == Mode::TWO_PLAYERS)
        players[1] = make_shared<bgf::Player<char>>(
            "Player 2", second, bgf::PlayerType::HUMAN
        );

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
        players[1] = make_shared<bgf::RandomPlayer<char>>(
            "Random Computer", second
        );

    charEngine = make_unique<bgf::GameEngine<char>>(
        charBoard, players, nullptr
    );
}

void createNumberGame() {

    intBoard = make_shared<NumericalTicTacToe>();

    array<shared_ptr<bgf::Player<int>>, 2> players;

    players[0] = make_shared<bgf::Player<int>>(
        "Player 1", 1, bgf::PlayerType::HUMAN
    );

    if (currentMode == Mode::TWO_PLAYERS)
        players[1] = make_shared<bgf::Player<int>>(
            "Player 2", 2, bgf::PlayerType::HUMAN
        );

    else
        players[1] = make_shared<bgf::RandomPlayer<int>>(
            "Random Computer", 2
        );

    intEngine = make_unique<bgf::GameEngine<int>>(
        intBoard, players, nullptr
    );
}

void newGame() {

    clearGame();

    selectedNumber = 1;
    selectedLetter = 'A';

    fromRow = fromCol = -1;

    if (selectedGame == 0)
        createNumberGame();

    else
        createCharGame();

    updateStatus();
}

// ---------- layout ----------

RECT gameCard(int i) {

    int cols = 4;
    int gap = 18;
    int margin = 45;

    int screenWidth = GetSystemMetrics(SM_CXSCREEN);

    int width = (screenWidth - 2 * margin - (cols - 1) * gap) / cols;

    int height = 145;

    int x = margin + (i % cols) * (width + gap);
    int y = 145 + (i / cols) * (height + gap);

    return { x, y, x + width, y + height };
}

RECT modeButton(int i) {

    int screenWidth = GetSystemMetrics(SM_CXSCREEN);

    int width = 520;
    int x = (screenWidth - width) / 2;

    int y = 230 + i * 125;

    return { x, y, x + width, y + 95 };
}

RECT bottomButton(const RECT& client, int i) {

    int width = min<int>(185, (client.right - 120) / 5 - 12);
    int gap = 15;

    int total = 5 * width + 4 * gap;

    int startX = (client.right - total) / 2;

    int x = startX + i * (width + gap);
    int y = client.bottom - 75;

    return { x, y, x + width, y + 50 };
}

bool inside(const RECT& r, int x, int y) {

    return x >= r.left && x < r.right &&
        y >= r.top && y < r.bottom;
}

// ---------- drawing ----------

COLORREF mix(COLORREF a, COLORREF b, int pct) {

    auto part = [pct](int x, int y) {
        return x + (y - x) * pct / 100;
    };

    return RGB(
        part(GetRValue(a), GetRValue(b)),
        part(GetGValue(a), GetGValue(b)),
        part(GetBValue(a), GetBValue(b))
    );
}

void drawText(
    HDC dc,
    const string& text,
    int x,
    int y,
    COLORREF color,
    HFONT font,
    UINT align = TA_LEFT
) {

    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);

    HGDIOBJ old = SelectObject(dc, font);

    SetTextAlign(dc, align);

    TextOutA(dc, x, y, text.c_str(), (int)text.size());

    SelectObject(dc, old);
}

void rounded(
    HDC dc,
    RECT r,
    COLORREF border,
    COLORREF fill,
    int radius = 20
) {

    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 3, border);

    HGDIOBJ oldBrush = SelectObject(dc, brush);
    HGDIOBJ oldPen = SelectObject(dc, pen);

    RoundRect(
        dc,
        r.left, r.top,
        r.right, r.bottom,
        radius, radius
    );

    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);

    DeleteObject(brush);
    DeleteObject(pen);
}

void card(
    HDC dc,
    RECT r,
    const string& title,
    const string& note,
    COLORREF color
) {

    bool hot = inside(r, mouseX, mouseY);

    if (hot) {
        rounded(
            dc,
            { r.left - 5, r.top - 5, r.right + 5, r.bottom + 5 },
            mix(color, WHITE, 30),
            color,
            28
        );
    }

    rounded(
        dc,
        r,
        mix(color, WHITE, hot ? 75 : 35),
        mix(RGB(20, 8, 50), color, hot ? 45 : 25)
    );

    int cx = (r.left + r.right) / 2;
    int h = r.bottom - r.top;

    drawText(
        dc,
        title,
        cx,
        r.top + (note.empty() ? h / 2 - 11 : h / 2 - 28),
        WHITE,
        headingFont,
        TA_CENTER
    );

    if (!note.empty()) {
        drawText(
            dc,
            note,
            cx,
            r.top + h / 2 + 10,
            WHITE,
            normalFont,
            TA_CENTER
        );
    }
}

void drawSpace(HDC dc, const RECT& client) {

    COLORREF gradient[] = {
        RGB(10, 5, 35),
        RGB(65, 15, 115),
        RGB(15, 35, 100),
        RGB(5, 10, 45)
    };

    for (int y = 0; y < client.bottom; y += 4) {

        int p = y * 100 / (client.bottom + 1);

        COLORREF c;

        if (p < 33)
            c = mix(gradient[0], gradient[1], p * 3);

        else if (p < 66)
            c = mix(gradient[1], gradient[2], (p - 33) * 3);

        else
            c = mix(gradient[2], gradient[3], (p - 66) * 3);

        RECT band = { 0, y, client.right, y + 4 };

        HBRUSH brush = CreateSolidBrush(c);

        FillRect(dc, &band, brush);

        DeleteObject(brush);
    }

    const COLORREF tint[] = {
        WHITE, CYAN, PINK, GOLD, PURPLE, GREEN
    };

    for (int i = 0; i < 180; ++i) {

        int x = (i * 977 + tick * (1 + i % 3)) % (client.right + 1);
        int y = (i * 613) % (client.bottom + 1);

        int size = (i + tick / 4) % 11 == 0 ? 4 : 2;

        RECT star = { x, y, x + size, y + size };

        HBRUSH brush = CreateSolidBrush(tint[i % 6]);

        FillRect(dc, &star, brush);

        DeleteObject(brush);
    }
}

void drawMenu(HDC dc) {

    int width = GetSystemMetrics(SM_CXSCREEN);

    drawText(
        dc, "GRID ARENA",
        width / 2, 35,
        GOLD, titleFont, TA_CENTER
    );

    drawText(
        dc, "CHOOSE YOUR GAME",
        width / 2, 95,
        CYAN, headingFont, TA_CENTER
    );

    for (int i = 0; i < GAME_COUNT; ++i) {

        card(
            dc,
            gameCard(i),
            games[i].name,
            games[i].description,
            games[i].color
        );
    }
}

void drawModeMenu(HDC dc, const RECT& client) {

    int center = client.right / 2;

    drawText(
        dc,
        games[selectedGame].name,
        center, 80,
        games[selectedGame].color,
        titleFont,
        TA_CENTER
    );

    drawText(
        dc,
        "CHOOSE YOUR OPPONENT",
        center, 165,
        WHITE,
        headingFont,
        TA_CENTER
    );

    card(
        dc,
        modeButton(0),
        "HUMAN VS HUMAN",
        "Two players on this computer",
        CYAN
    );

    card(
        dc,
        modeButton(1),
        "HUMAN VS RANDOM AI",
        "Computer chooses random moves",
        GOLD
    );

    card(
        dc,
        modeButton(2),
        "HUMAN VS SMART AI",
        hasSmart(selectedGame)
            ? "Computer plans its moves"
            : "Smart AI is not available for this game",
        hasSmart(selectedGame)
            ? PINK : RGB(110, 100, 130)
    );

    card(
        dc,
        bottomButton(client, 0),
        "BACK",
        "",
        PINK
    );
}
// ---------- board colors ----------

COLORREF markFill(const string& v) {

    if (v == "X") return CYAN;
    if (v == "O") return PINK;
    if (v == "?") return PURPLE;

    if (selectedGame == 0)
        return (v[0] - '0') % 2 ? CYAN : PINK;

    const COLORREF palette[] = {
        ORANGE, PURPLE, GREEN,
        RGB(230, 50, 80),
        BLUE, RGB(210, 50, 210)
    };

    return palette[v[0] % 6];
}

// ---------- draw board ----------

void drawBoard(HDC dc, const RECT& client) {

    if (!charEngine && !intEngine)
        return;

    vector<vector<string>> cells;

    if (charEngine) {

        for (const auto& line :
            charEngine->get_board().get_display_matrix()) {

            cells.emplace_back();

            for (char v : line) {

                cells.back().push_back(
                    v == '#' ? "#" :
                    v == ' ' || v == '.' || v == 0 ? "" :
                    string(1, v)
                );
            }
        }
    }
    else {

        for (const auto& line :
            intEngine->get_board().get_display_matrix()) {

            cells.emplace_back();

            for (int v : line)
                cells.back().push_back(v ? to_string(v) : "");
        }
    }

    if (cells.empty())
        return;

    int rows = (int)cells.size();
    int cols = (int)cells[0].size();

    int size = min(min(650 / cols, 500 / rows), 110);

    int left = (client.right - size * cols) / 2;
    int top = 165;

    boardRect = {
        left,
        top,
        left + size * cols,
        top + size * rows
    };

    COLORREF color = games[selectedGame].color;

    for (int r = 0; r < rows; ++r) {

        for (int c = 0; c < cols; ++c) {

            if (selectedGame == 6 &&
                !DiamondBoard::inside_diamond(r, c))
                continue;

            if (cells[r][c] == "#")
                continue;

            RECT cell = {
                left + c * size + 4,
                top + r * size + 4,
                left + (c + 1) * size - 4,
                top + (r + 1) * size - 4
            };

            bool hot =
                !gameFinished() &&
                inside(cell, mouseX, mouseY);

            bool picked = r == fromRow && c == fromCol;

            const string& v = cells[r][c];

            COLORREF fill = v.empty()
                ? mix(CELL, color, (r + c) % 2 ? 30 : 12)
                : markFill(v);

            if (hot || picked)
                fill = mix(fill, WHITE, picked ? 55 : 30);

            if (!v.empty()) {

                RECT halo = {
                    cell.left - 3,
                    cell.top - 3,
                    cell.right + 3,
                    cell.bottom + 3
                };

                rounded(
                    dc,
                    halo,
                    mix(fill, WHITE,
                        (tick + r + c) % 20 < 10 ? 65 : 30),
                    fill,
                    20
                );
            }

            rounded(
                dc,
                cell,
                v.empty() ? (hot ? WHITE : color) : WHITE,
                fill,
                16
            );

            drawText(
                dc,
                v,
                (cell.left + cell.right) / 2,
                (cell.top + cell.bottom) / 2 - 22,
                WHITE,
                titleFont,
                TA_CENTER
            );
        }
    }
}

// ---------- game screen ----------

void drawGame(HDC dc, const RECT& client) {

    COLORREF color = games[selectedGame].color;

    drawText(
        dc,
        games[selectedGame].name,
        40, 25,
        color,
        titleFont
    );

    rounded(
        dc,
        { 40, 80, client.right - 40, 120 },
        color,
        mix(CELL, color, gameFinished() ? 60 : 20)
    );

    drawText(
        dc,
        statusText,
        client.right / 2,
        90,
        WHITE,
        headingFont,
        TA_CENTER
    );

    if (selectedGame == 8) {

        drawText(
            dc,
            string("Choose letter with keyboard: ") + selectedLetter,
            42, 132,
            GOLD,
            normalFont
        );
    }

    if (selectedGame == 0) {

        drawText(
            dc,
            string("Choose number with keyboard: ") +
            to_string(selectedNumber),
            42, 132,
            GOLD,
            normalFont
        );
    }

    if (selectedGame == 10) {

        drawText(
            dc,
            "Click your piece, then an empty cell next to it",
            42, 132,
            GOLD,
            normalFont
        );
    }

    drawBoard(dc, client);

    card(dc, bottomButton(client, 0), "BACK", "", PINK);
    card(dc, bottomButton(client, 1), "NEW GAME", "", CYAN);

    const char* names[3] = {
        "HUMAN",
        "RANDOM AI",
        "SMART AI"
    };

    const Mode modes[3] = {
        Mode::TWO_PLAYERS,
        Mode::RANDOM,
        Mode::SMART
    };

    const COLORREF colors[3] = {
        CYAN,
        GOLD,
        PINK
    };

    for (int i = 0; i < 3; ++i) {

        bool available =
            i != 2 || hasSmart(selectedGame);

        RECT r = bottomButton(client, i + 2);

        card(
            dc,
            r,
            names[i],
            "",
            available ? colors[i] : RGB(110, 100, 130)
        );

        if (currentMode == modes[i]) {

            rounded(
                dc,
                {
                    r.left + 25,
                    r.bottom - 9,
                    r.right - 25,
                    r.bottom - 3
                },
                WHITE,
                WHITE,
                6
            );
        }
    }
}

// ---------- paint window ----------

void paintWindow(HWND hwnd) {

    PAINTSTRUCT ps;

    HDC screen = BeginPaint(hwnd, &ps);

    RECT client;
    GetClientRect(hwnd, &client);

    HDC dc = CreateCompatibleDC(screen);

    HBITMAP bitmap = CreateCompatibleBitmap(
        screen,
        client.right,
        client.bottom
    );

    HGDIOBJ old = SelectObject(dc, bitmap);

    drawSpace(dc, client);

    if (currentScreen == Screen::MENU)
        drawMenu(dc);

    else if (currentScreen == Screen::MODE)
        drawModeMenu(dc, client);

    else
        drawGame(dc, client);

    BitBlt(
        screen,
        0, 0,
        client.right,
        client.bottom,
        dc,
        0, 0,
        SRCCOPY
    );

    SelectObject(dc, old);

    DeleteObject(bitmap);
    DeleteDC(dc);

    EndPaint(hwnd, &ps);
}

// ---------- input ----------

void handleCellClick(int x, int y) {

    if (gameFinished() || !inside(boardRect, x, y))
        return;

    int cols = charEngine
        ? charEngine->get_board().get_columns()
        : intEngine->get_board().get_columns();

    int size = (boardRect.right - boardRect.left) / cols;

    int row = (y - boardRect.top) / size;
    int col = (x - boardRect.left) / size;

    if (intEngine) {

        if (intEngine->submit_move(
            bgf::Move<int>(row, col, selectedNumber)
        )) {
            intEngine->step_ai();
        }
    }
    else {

        char symbol = selectedGame == 8
            ? selectedLetter
            : charEngine->get_current_player().get_symbol();

        if (selectedGame == 10) {

            if (charEngine->get_board().get_cell(row, col) == symbol) {

                fromRow = row;
                fromCol = col;
            }

            else if (fromRow >= 0 &&
                charEngine->submit_move(
                    bgf::Move<char>(
                        row, col, symbol,
                        fromRow, fromCol
                    )
                )) {

                fromRow = fromCol = -1;

                charEngine->step_ai();
            }
        }

        else if (charEngine->submit_move(
            bgf::Move<char>(row, col, symbol)
        )) {

            charEngine->step_ai();
        }
    }

    updateStatus();
}

// ---------- handle clicks ----------

void handleClick(HWND hwnd, int x, int y) {

    RECT client;
    GetClientRect(hwnd, &client);

    if (currentScreen == Screen::MENU) {

        for (int i = 0; i < GAME_COUNT; ++i) {

            if (inside(gameCard(i), x, y)) {

                selectedGame = i;
                currentScreen = Screen::MODE;

                break;
            }
        }
    }

    else if (currentScreen == Screen::MODE) {

        const Mode modes[3] = {
            Mode::TWO_PLAYERS,
            Mode::RANDOM,
            Mode::SMART
        };

        if (inside(bottomButton(client, 0), x, y)) {

            currentScreen = Screen::MENU;
        }

        for (int i = 0; i < 3; ++i) {

            if (inside(modeButton(i), x, y) &&
                (i != 2 || hasSmart(selectedGame))) {

                currentMode = modes[i];

                currentScreen = Screen::GAME;

                newGame();

                break;
            }
        }
    }

    else if (inside(bottomButton(client, 0), x, y)) {

        clearGame();

        currentScreen = Screen::MENU;
    }

    else if (inside(bottomButton(client, 1), x, y)) {

        newGame();
    }

    else {

        const Mode modes[3] = {
            Mode::TWO_PLAYERS,
            Mode::RANDOM,
            Mode::SMART
        };

        for (int i = 0; i < 3; ++i) {

            if (inside(bottomButton(client, i + 2), x, y)) {

                if (i != 2 || hasSmart(selectedGame)) {

                    currentMode = modes[i];

                    newGame();
                }

                return;
            }
        }

        handleCellClick(x, y);
    }
}

// ---------- window procedure ----------

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
) {

    switch (message) {

    case WM_CREATE:

        titleFont = CreateFontA(
            40, 0, 0, 0,
            FW_BOLD,
            0, 0, 0,
            DEFAULT_CHARSET,
            0, 0,
            CLEARTYPE_QUALITY,
            0,
            "Segoe UI"
        );

        headingFont = CreateFontA(
            21, 0, 0, 0,
            FW_SEMIBOLD,
            0, 0, 0,
            DEFAULT_CHARSET,
            0, 0,
            CLEARTYPE_QUALITY,
            0,
            "Segoe UI"
        );

        normalFont = CreateFontA(
            16, 0, 0, 0,
            FW_NORMAL,
            0, 0, 0,
            DEFAULT_CHARSET,
            0, 0,
            CLEARTYPE_QUALITY,
            0,
            "Segoe UI"
        );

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

        InvalidateRect(hwnd, nullptr, FALSE);

        return 0;

    case WM_CHAR: {

        char key = (char)wParam;

        if (key >= 'a' && key <= 'z')
            key = (char)(key - 'a' + 'A');

        if (selectedGame == 8 &&
            key >= 'A' && key <= 'Z')
            selectedLetter = key;

        if (selectedGame == 0 &&
            key >= '1' && key <= '9')
            selectedNumber = key - '0';

        InvalidateRect(hwnd, nullptr, FALSE);

        return 0;
    }

    case WM_LBUTTONDOWN:

        handleClick(
            hwnd,
            LOWORD(lParam),
            HIWORD(lParam)
        );

        InvalidateRect(hwnd, nullptr, FALSE);

        return 0;

    case WM_DESTROY:

        KillTimer(hwnd, 1);

        DeleteObject(titleFont);
        DeleteObject(headingFont);
        DeleteObject(normalFont);

        PostQuitMessage(0);

        return 0;
    }

    return DefWindowProcA(
        hwnd,
        message,
        wParam,
        lParam
    );
}

// ---------- main ----------

int WINAPI WinMain(
    HINSTANCE instance,
    HINSTANCE,
    LPSTR,
    int showCommand
) {

    WNDCLASSA wc{};

    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = WINDOW_CLASS;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);

    if (!RegisterClassA(&wc)) {

        MessageBoxA(
            nullptr,
            "RegisterClass failed",
            "GridArena Error",
            MB_OK
        );

        return 1;
    }

    HWND hwnd = CreateWindowA(
        WINDOW_CLASS,
        "GridArena - Galaxy",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        1120,
        850,
        nullptr,
        nullptr,
        instance,
        nullptr
    );

    if (!hwnd) {

        MessageBoxA(
            nullptr,
            "CreateWindow failed",
            "GridArena Error",
            MB_OK
        );

        return 1;
    }

    ShowWindow(hwnd, SW_MAXIMIZE);

    UpdateWindow(hwnd);

    MSG message{};

    while (GetMessageA(
        &message,
        nullptr,
        0,
        0
    ) > 0) {

        TranslateMessage(&message);

        DispatchMessageA(&message);
    }

    return (int)message.wParam;
}
