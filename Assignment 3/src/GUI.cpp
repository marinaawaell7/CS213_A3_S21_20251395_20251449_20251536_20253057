#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include <string>
#include <vector>
#include <memory>
#include <array>
#include <algorithm>
#include <random>
#include <ctime>
#include <optional>
#include <type_traits>
#include <map>
#include <set>
#include <cmath>
#include <fstream>

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical Tic Tac Toe.h"
#include "Obstacles Tic Tac Toe.h"
#include "5x5Tic_Tac_Toe.h"
#include "word_tictactoe.h"
#include "Misere Tic Tac Toe.h"
#include "Diamond Tic-Tac-Toe.h"
#include "SUS_game.h"
#include "four-in-a-row.h"
#include "4x4 Tic-Tac-Toe.h"
#include "Pyramid Tic-Tac-Toe.h"
#include "Memory Tic-Tac-Toe.h"

using namespace std;

// ============================================================
// COLORS  (navy theme)
// ============================================================

const COLORREF BG       = RGB(8, 15, 44);
const COLORREF BG2      = RGB(17, 31, 78);
const COLORREF PANEL    = RGB(22, 36, 86);
const COLORREF PANEL2   = RGB(33, 50, 110);
const COLORREF PANEL3   = RGB(62, 84, 156);
const COLORREF FIELD    = RGB(11, 21, 58);

const COLORREF PINK     = RGB(236, 72, 153);
const COLORREF PINK2    = RGB(255, 128, 191);
const COLORREF PINK3    = RGB(255, 184, 219);

const COLORREF PURPLE   = RGB(139, 92, 246);
const COLORREF TEAL     = RGB(34, 211, 200);
const COLORREF BLUE     = RGB(70, 140, 255);
const COLORREF GOLD     = RGB(255, 203, 87);
const COLORREF CORAL    = RGB(255, 122, 107);
const COLORREF LIME     = RGB(132, 224, 130);

const COLORREF WHITE    = RGB(248, 249, 255);
const COLORREF MUTED    = RGB(168, 184, 224);
const COLORREF GRID     = RGB(72, 98, 176);
const COLORREF BLOCKED  = RGB(13, 22, 56);

const COLORREF XCOLOR   = RGB(255, 105, 170);
const COLORREF OCOLOR   = RGB(64, 214, 255);
const COLORREF SHADOW   = RGB(2, 6, 22);
const COLORREF WINCOLOR = RGB(255, 214, 102);

// one accent colour for every game card
const COLORREF ACCENTS[12] = {
    PINK, PURPLE, TEAL, BLUE, GOLD, CORAL,
    LIME, OCOLOR, PINK3, GOLD, PURPLE, TEAL
};

// ============================================================
// GAME TYPES
// ============================================================

enum GameID
{
    GAME_XO,
    GAME_NUMERICAL,
    GAME_OBSTACLES,
    GAME_5X5,
    GAME_WORD,
    GAME_MISERE,
    GAME_DIAMOND,
    GAME_SUS,
    GAME_FOUR,
    GAME_4X4,
    GAME_PYRAMID,
    GAME_MEMORY
};

enum Screen
{
    MENU,
    SETUP,
    PLAYING
};

enum PlayMode
{
    HUMAN_HUMAN,
    HUMAN_COMPUTER
};

struct GameInfo
{
    string name;
    string rules;
};

vector<GameInfo> games =
{
    {
        "Classic X-O",
        "Take turns placing X and O.\n"
        "The first player to make three\n"
        "symbols in a row, column or\n"
        "diagonal wins."
    },
    {
        "Numerical Tic-Tac-Toe",
        "Player 1 uses odd numbers.\n"
        "Player 2 uses even numbers.\n"
        "Each number can be used once.\n"
        "Make a line that adds up to 15."
    },
    {
        "Obstacles Tic-Tac-Toe",
        "A 6x6 board with obstacles.\n"
        "Make four consecutive symbols\n"
        "horizontally, vertically or\n"
        "diagonally to win."
    },
    {
        "5x5 Tic-Tac-Toe",
        "Play on a 5x5 board.\n"
        "The game ends after 24 moves.\n"
        "The player with more groups of\n"
        "three consecutive symbols wins."
    },
    {
        "Word Tic-Tac-Toe",
        "Choose a cell and enter a letter.\n"
        "Make a valid three-letter English\n"
        "word in a row, column or diagonal\n"
        "to win."
    },
    {
        "Misere Tic-Tac-Toe",
        "This is the opposite of classic XO.\n"
        "Try NOT to make three symbols\n"
        "in a row. The player who makes\n"
        "a line loses."
    },
    {
        "Diamond Tic-Tac-Toe",
        "Play on the diamond-shaped board.\n"
        "You need a three-in-a-row and a\n"
        "four-in-a-row in different directions\n"
        "to win."
    },
    {
        "SUS Tic-Tac-Toe",
        "Players use S and U.\n"
        "Make the sequence S-U-S in a row,\n"
        "column or diagonal to score points.\n"
        "The higher score wins when full."
    },
    {
        "Four-in-a-Row",
        "Drop your X or O into one of the\n"
        "seven columns. Pieces fall to the\n"
        "lowest empty cell. Connect four\n"
        "horizontally, vertically or diagonally."
    },
    {
        "4x4 Tic-Tac-Toe",
        "Play on a 4x4 board.\n"
        "Complete a winning line to win."
    },
    {
        "Pyramid Tic-Tac-Toe",
        "Play on a pyramid-shaped board.\n"
        "Complete a winning line to win."
    },
    {
        "Memory Tic-Tac-Toe",
        "Remember the board and your moves.\n"
        "Complete a winning line to win."
    }
};

// ============================================================
// GLOBAL STATE
// ============================================================

HWND hwndMain = nullptr;
HWND editPlayer1 = nullptr;
HWND editPlayer2 = nullptr;

HFONT inputFont = nullptr;
HBRUSH editBrush = nullptr;
HBRUSH windowBrush = nullptr;

Screen currentScreen = MENU;
GameID selectedGame = GAME_XO;
PlayMode selectedMode = HUMAN_HUMAN;

string player1Name = "Player 1";
string player2Name = "Player 2";

bool customFinished = false;
string customResult = "";

int selectedRow = -1;
int selectedCol = -1;

int windowWidth = 1280;
int windowHeight = 850;

int mouseX = -1;
int mouseY = -1;

int boardX = 0;
int boardY = 0;
int boardSize = 0;
int cellSize = 0;

int rulesX = 35;
int rulesY = 190;
int rulesW = 270;
int rulesH = 490;

shared_ptr<bgf::Board<char>> charBoard;
shared_ptr<bgf::Board<int>> intBoard;

shared_ptr<bgf::GameEngine<char>> charEngine;
shared_ptr<bgf::GameEngine<int>> intEngine;

// ============================================================
// WORD COMPUTER PLAYER
// ============================================================

class WordRandomPlayer : public bgf::Player<char>
{
public:
    WordRandomPlayer(string name, char symbol)
        : bgf::Player<char>(
            name,
            symbol,
            bgf::PlayerType::RANDOM
        )
    {
    }

    optional<bgf::Move<char>> choose_move() override
    {
        auto board = this->get_board_ptr();

        if (!board)
            return nullopt;

        auto moves = board->get_valid_moves('A');

        if (moves.empty())
            return nullopt;

        static mt19937 rng((unsigned)time(nullptr));

        uniform_int_distribution<int> cellDist(
            0, (int)moves.size() - 1
        );

        uniform_int_distribution<int> letterDist(0, 25);

        auto chosen = moves[cellDist(rng)];
        char letter = char('A' + letterDist(rng));

        return bgf::Move<char>(
            chosen.get_x(),
            chosen.get_y(),
            letter
        );
    }
};

// ============================================================
// DRAWING HELPERS  (anti-aliased, no extra libraries)
// ============================================================

// Back buffer: every shape is drawn straight into these pixels.
struct Canvas
{
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HBITMAP oldBitmap = nullptr;
    DWORD* pixels = nullptr;
    int w = 0;
    int h = 0;
} canvas;

vector<DWORD> backgroundCache;

// ---------- animation state ----------
struct PieceAnim
{
    string symbol;
    ULONGLONG start;
};

map<int, PieceAnim> pieceAnims;
map<long long, float> hoverAnims;

ULONGLONG winStart = 0;
ULONGLONG screenStart = 0;
ULONGLONG lastFrame = 0;
float frameStep = 0.1f;
bool needsAnimation = false;
int lastHumanCell = -1;
int shownScreen = -1;

void ResetAnimations()
{
    pieceAnims.clear();
    winStart = 0;
    lastHumanCell = -1;
}

float Clamp01(float v)
{
    return v < 0 ? 0.0f : (v > 1 ? 1.0f : v);
}

float EaseOut(float t)
{
    t = 1.0f - Clamp01(t);
    return 1.0f - t * t * t;
}

COLORREF Mix(COLORREF a, COLORREF b, float t)
{
    t = Clamp01(t);

    return RGB(
        (int)(GetRValue(a) + (GetRValue(b) - GetRValue(a)) * t),
        (int)(GetGValue(a) + (GetGValue(b) - GetGValue(a)) * t),
        (int)(GetBValue(a) + (GetBValue(b) - GetBValue(a)) * t)
    );
}

void Blend(int x, int y, COLORREF color, float alpha)
{
    if (x < 0 || y < 0 || x >= canvas.w || y >= canvas.h || alpha <= 0)
        return;

    DWORD& p = canvas.pixels[y * canvas.w + x];
    int a = (int)(Clamp01(alpha) * 256);

    int r = (p >> 16) & 255;
    int g = (p >> 8) & 255;
    int b = p & 255;

    r += ((GetRValue(color) - r) * a) / 256;
    g += ((GetGValue(color) - g) * a) / 256;
    b += ((GetBValue(color) - b) * a) / 256;

    p = (r << 16) | (g << 8) | b;
}

// distance from a point to a rounded rectangle (negative = inside)
float RoundDistance(
    float px, float py,
    float x, float y,
    float w, float h,
    float radius
)
{
    float qx = fabsf(px - (x + w / 2)) - (w / 2 - radius);
    float qy = fabsf(py - (y + h / 2)) - (h / 2 - radius);

    float ax = qx > 0 ? qx : 0;
    float ay = qy > 0 ? qy : 0;

    float inside = qx > qy ? qx : qy;

    return sqrtf(ax * ax + ay * ay) +
           (inside < 0 ? inside : 0) - radius;
}

// filled rounded rectangle with a vertical gradient
void GradientRect(
    float x, float y, float w, float h,
    float radius,
    COLORREF top,
    COLORREF bottom,
    float alpha = 1.0f
)
{
    GdiFlush();
    radius = min(radius, min(w, h) / 2);

    for (int py = (int)y - 1; py <= (int)(y + h) + 1; py++)
    {
        COLORREF color = Mix(top, bottom, (py - y) / max(1.0f, h));

        for (int px = (int)x - 1; px <= (int)(x + w) + 1; px++)
        {
            float d = RoundDistance(
                px + 0.5f, py + 0.5f, x, y, w, h, radius
            );

            Blend(px, py, color, Clamp01(0.5f - d) * alpha);
        }
    }
}

// soft glow / shadow around a rounded rectangle
void Glow(
    float x, float y, float w, float h,
    float radius,
    COLORREF color,
    float blur,
    float alpha
)
{
    GdiFlush();

    for (int py = (int)(y - blur); py <= (int)(y + h + blur); py++)
    {
        for (int px = (int)(x - blur); px <= (int)(x + w + blur); px++)
        {
            float d = RoundDistance(
                px + 0.5f, py + 0.5f, x, y, w, h, radius
            );

            if (d >= blur)
                continue;

            float f = d <= 0 ? 1.0f : 1.0f - d / blur;

            Blend(px, py, color, f * f * alpha);
        }
    }
}

// thick line with round ends
void SoftLine(
    float x1, float y1,
    float x2, float y2,
    float thickness,
    COLORREF color,
    float alpha = 1.0f,
    float soft = 1.0f
)
{
    GdiFlush();

    float pad = thickness / 2 + soft + 1;
    float dx = x2 - x1;
    float dy = y2 - y1;
    float len2 = dx * dx + dy * dy;

    for (int py = (int)(min(y1, y2) - pad); py <= (int)(max(y1, y2) + pad); py++)
    {
        for (int px = (int)(min(x1, x2) - pad); px <= (int)(max(x1, x2) + pad); px++)
        {
            float t = len2 > 0
                ? Clamp01(((px + 0.5f - x1) * dx + (py + 0.5f - y1) * dy) / len2)
                : 0;

            float ex = px + 0.5f - (x1 + t * dx);
            float ey = py + 0.5f - (y1 + t * dy);
            float d = sqrtf(ex * ex + ey * ey) - thickness / 2;

            Blend(px, py, color, Clamp01(0.5f - d / soft) * alpha);
        }
    }
}

// circle outline drawn from the top, progress 0..1
void SoftArc(
    float cx, float cy,
    float radius,
    float thickness,
    float progress,
    COLORREF color,
    float alpha = 1.0f,
    float soft = 1.0f
)
{
    const float TWO_PI = 6.2831853f;
    float previousX = cx;
    float previousY = cy - radius;

    if (progress >= 1.0f)
    {
        GdiFlush();
        float pad = radius + thickness / 2 + soft + 1;

        for (int py = (int)(cy - pad); py <= (int)(cy + pad); py++)
        {
            for (int px = (int)(cx - pad); px <= (int)(cx + pad); px++)
            {
                float dx = px + 0.5f - cx;
                float dy = py + 0.5f - cy;
                float d = fabsf(sqrtf(dx * dx + dy * dy) - radius) - thickness / 2;

                Blend(px, py, color, Clamp01(0.5f - d / soft) * alpha);
            }
        }

        return;
    }

    int steps = (int)(40 * progress) + 1;

    for (int i = 1; i <= steps; i++)
    {
        float angle = TWO_PI * progress * i / steps;
        float x = cx + radius * sinf(angle);
        float y = cy - radius * cosf(angle);

        SoftLine(previousX, previousY, x, y, thickness, color, alpha, soft);

        previousX = x;
        previousY = y;
    }
}

void FillRect(HDC hdc, int x, int y, int w, int h, COLORREF color)
{
    GradientRect((float)x, (float)y, (float)w, (float)h, 0, color, color);
}

void DrawRounded(
    HDC hdc,
    int x,
    int y,
    int w,
    int h,
    COLORREF color,
    int radius = 16
)
{
    GradientRect(
        (float)x, (float)y, (float)w, (float)h,
        radius / 2.0f, color, color
    );
}

void DrawRoundedBorder(
    HDC hdc,
    int x,
    int y,
    int w,
    int h,
    COLORREF color,
    int radius = 16,
    int thickness = 1
)
{
    GdiFlush();
    float r = radius / 2.0f;

    for (int py = y - 1; py <= y + h + 1; py++)
    {
        for (int px = x - 1; px <= x + w + 1; px++)
        {
            float d = RoundDistance(
                px + 0.5f, py + 0.5f,
                (float)x, (float)y, (float)w, (float)h, r
            );

            float ring = fabsf(d + thickness / 2.0f) - thickness / 2.0f;

            Blend(px, py, color, Clamp01(0.5f - ring));
        }
    }
}

void DrawShadow(
    HDC hdc,
    int x,
    int y,
    int w,
    int h,
    int radius = 16
)
{
    Glow(
        (float)x, (float)y + 7, (float)w, (float)h,
        radius / 2.0f, SHADOW, 16, 0.5f
    );
}

void DrawPanel(HDC hdc, int x, int y, int w, int h)
{
    DrawShadow(hdc, x, y, w, h, 28);

    GradientRect(
        (float)x, (float)y, (float)w, (float)h, 16,
        Mix(PANEL, PANEL2, 0.6f), PANEL
    );

    DrawRoundedBorder(hdc, x, y, w, h, PANEL3, 32, 1);
}

void DrawTextAt(
    HDC hdc,
    const string& text,
    int x,
    int y,
    int w,
    int h,
    COLORREF color,
    int size,
    bool bold = false,
    UINT alignment = DT_LEFT | DT_VCENTER | DT_SINGLELINE
)
{
    HFONT font = CreateFontA(
        size, 0, 0, 0,
        bold ? FW_BOLD : FW_NORMAL,
        FALSE, FALSE, FALSE,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE,
        "Segoe UI"
    );

    HFONT oldFont = (HFONT)SelectObject(hdc, font);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, color);

    RECT r = { x, y, x + w, y + h };

    DrawTextA(
        hdc,
        text.c_str(),
        -1,
        &r,
        alignment
    );

    SelectObject(hdc, oldFont);
    DeleteObject(font);
}

bool IsInside(
    int x, int y,
    int rx, int ry,
    int rw, int rh
)
{
    return x >= rx && x <= rx + rw &&
           y >= ry && y <= ry + rh;
}

bool IsHovered(int x, int y, int w, int h)
{
    return IsInside(mouseX, mouseY, x, y, w, h);
}

// 0..1 value that fades in and out smoothly while hovering
float HoverAmount(int x, int y, int w, int h)
{
    long long key = ((long long)currentScreen << 40) |
                    ((long long)x << 20) | y;

    float target = IsHovered(x, y, w, h) ? 1.0f : 0.0f;
    float& value = hoverAnims[key];

    value += (target - value) * frameStep;

    if (fabsf(target - value) < 0.02f)
        value = target;
    else
        needsAnimation = true;

    return value;
}

void DrawButton(
    HDC hdc,
    int x,
    int y,
    int w,
    int h,
    const string& text,
    COLORREF normalColor = TEAL,
    bool selected = false
)
{
    float hover = HoverAmount(x, y, w, h);
    int lift = (int)(hover * 3 + 0.5f);

    COLORREF color = Mix(normalColor, PINK2, selected ? 0 : hover * 0.75f);

    DrawShadow(hdc, x, y, w, h, 28);

    if (selected || hover > 0)
    {
        Glow(
            (float)x, (float)(y - lift), (float)w, (float)h, 14,
            color, 18, selected ? 0.45f : hover * 0.45f
        );
    }

    GradientRect(
        (float)x, (float)(y - lift), (float)w, (float)h, 14,
        Mix(color, WHITE, 0.14f), Mix(color, BG, 0.18f)
    );

    DrawRoundedBorder(
        hdc,
        x, y - lift,
        w, h,
        Mix(color, WHITE, selected ? 0.6f : 0.25f),
        28,
        selected ? 2 : 1
    );

    DrawTextAt(
        hdc,
        text,
        x, y - lift,
        w, h,
        WHITE,
        21,
        true,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE
    );
}

void DrawBackground(HDC hdc)
{
    size_t count = (size_t)canvas.w * canvas.h;

    // the background never moves, so build it once per window size
    if (backgroundCache.size() != count)
    {
        for (int y = 0; y < canvas.h; y++)
        {
            float v = (float)y / canvas.h;

            for (int x = 0; x < canvas.w; x++)
            {
                canvas.pixels[y * canvas.w + x] = 0;
                Blend(x, y, Mix(BG2, BG, v), 1.0f);

                auto spot = [&](float cx, float cy, float r, COLORREF c, float a)
                {
                    float dx = x - cx;
                    float dy = y - cy;
                    float f = 1.0f - sqrtf(dx * dx + dy * dy) / r;

                    if (f > 0)
                        Blend(x, y, c, f * f * a);
                };

                spot((float)canvas.w, 0, 620, PURPLE, 0.40f);
                spot(0, (float)canvas.h, 560, TEAL, 0.22f);
                spot(canvas.w * 0.45f, -80, 480, PINK, 0.16f);
            }
        }

        backgroundCache.assign(canvas.pixels, canvas.pixels + count);
    }
    else
    {
        GdiFlush();
        copy(backgroundCache.begin(), backgroundCache.end(), canvas.pixels);
    }

    // rainbow strip on top
    for (int x = 0; x < canvas.w; x++)
    {
        float t = 3.0f * x / canvas.w;
        COLORREF c = t < 1 ? Mix(PINK, PURPLE, t)
                   : t < 2 ? Mix(PURPLE, BLUE, t - 1)
                           : Mix(BLUE, TEAL, t - 2);

        for (int y = 0; y < 4; y++)
            Blend(x, y, c, 1.0f);
    }
}

void DrawHeader(HDC hdc)
{
    DrawTextAt(
        hdc,
        "FCAI",
        38, 20,
        230, 55,
        WHITE, 38, true
    );

    DrawTextAt(
        hdc,
        "CS 213  |  BOARD GAMES",
        40, 74,
        400, 28,
        PINK2, 14, true
    );

    // small X and O logo
    float lx = (float)windowWidth - 118;

    SoftLine(lx, 52, lx + 24, 76, 6, XCOLOR);
    SoftLine(lx + 24, 52, lx, 76, 6, XCOLOR);
    SoftArc(lx + 62, 64, 13, 6, 1.0f, OCOLOR);

    GradientRect(
        35, 118, (float)windowWidth - 70, 2, 1,
        PANEL3, PANEL3, 0.7f
    );
}

// ============================================================
// PLAYER INPUTS
// ============================================================

void HidePlayerInputs()
{
    if (editPlayer1)
        ShowWindow(editPlayer1, SW_HIDE);

    if (editPlayer2)
        ShowWindow(editPlayer2, SW_HIDE);
}

void PositionPlayerInputs()
{
    if (!editPlayer1 || !editPlayer2)
        return;

    int x = (windowWidth - 650) / 2;

    SetWindowPos(
        editPlayer1,
        nullptr,
        x + 116,
        510,
        418,
        28,
        SWP_NOZORDER
    );

    SetWindowPos(
        editPlayer2,
        nullptr,
        x + 116,
        617,
        418,
        28,
        SWP_NOZORDER
    );
}

void CreatePlayerInputs()
{
    if (!editPlayer1)
    {
        editPlayer1 = CreateWindowExA(
            0,
            "EDIT",
            "",
            WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
            0, 0, 100, 30,
            hwndMain,
            nullptr,
            GetModuleHandle(nullptr),
            nullptr
        );

        editPlayer2 = CreateWindowExA(
            0,
            "EDIT",
            "",
            WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
            0, 0, 100, 30,
            hwndMain,
            nullptr,
            GetModuleHandle(nullptr),
            nullptr
        );

        inputFont = CreateFontA(
            23, 0, 0, 0,
            FW_NORMAL,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_DONTCARE,
            "Segoe UI"
        );

        SendMessage(editPlayer1, WM_SETFONT, (WPARAM)inputFont, TRUE);
        SendMessage(editPlayer2, WM_SETFONT, (WPARAM)inputFont, TRUE);
    }

    SetWindowTextA(editPlayer1, player1Name.c_str());
    SetWindowTextA(editPlayer2, player2Name.c_str());

    PositionPlayerInputs();

    ShowWindow(editPlayer1, SW_SHOW);

    if (selectedMode == HUMAN_HUMAN)
        ShowWindow(editPlayer2, SW_SHOW);
    else
        ShowWindow(editPlayer2, SW_HIDE);
}

void ReadPlayerNames()
{
    char buffer[256] = {};

    if (editPlayer1)
    {
        GetWindowTextA(editPlayer1, buffer, 255);
        player1Name = buffer;

        if (player1Name.empty())
            player1Name = "Player 1";
    }

    if (editPlayer2)
    {
        GetWindowTextA(editPlayer2, buffer, 255);
        player2Name = buffer;

        if (player2Name.empty())
            player2Name = "Player 2";
    }
}

// ============================================================
// RULES
// ============================================================

void DrawRules(HDC hdc)
{
    DrawPanel(
        hdc,
        rulesX,
        rulesY,
        rulesW,
        rulesH
    );

    COLORREF accent = ACCENTS[selectedGame];

    DrawTextAt(
        hdc,
        "Rules",
        rulesX + 28,
        rulesY + 24,
        rulesW - 56,
        42,
        Mix(accent, WHITE, 0.3f),
        26,
        true
    );

    GradientRect(
        (float)rulesX + 28, (float)rulesY + 72, 54, 4, 2,
        accent, accent
    );

    DrawTextAt(
        hdc,
        games[selectedGame].rules,
        rulesX + 28,
        rulesY + 100,
        rulesW - 46,
        rulesH - 125,
        WHITE,
        17,
        false,
        DT_LEFT | DT_TOP | DT_WORDBREAK
    );
}

// ============================================================
// RESET
// ============================================================

void ResetSession()
{
    charBoard.reset();
    intBoard.reset();

    charEngine.reset();
    intEngine.reset();

    selectedRow = -1;
    selectedCol = -1;

    customFinished = false;
    customResult.clear();

    ResetAnimations();
}

// ============================================================
// CREATE GAMES
// ============================================================

void CreateCharGame()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    char firstSymbol = 'X';
    char secondSymbol = 'O';

    if (selectedGame == GAME_WORD)
    {
        firstSymbol = '1';
        secondSymbol = '2';
    }
    else if (selectedGame == GAME_SUS)
    {
        firstSymbol = 'S';
        secondSymbol = 'U';
    }

    players[0] = make_shared<bgf::Player<char>>(
        player1Name,
        firstSymbol,
        bgf::PlayerType::HUMAN
    );

    if (selectedMode == HUMAN_COMPUTER)
    {
        switch (selectedGame)
        {
        case GAME_XO: players[1] = make_shared<XOMinimaxPlayer>("Computer", secondSymbol); break;
        case GAME_OBSTACLES: players[1] = make_shared<ObstaclesSmartPlayer>("Computer", secondSymbol); break;
        case GAME_5X5: players[1] = make_shared<FiveByFiveAI>("Computer", secondSymbol); break;
        case GAME_WORD: players[1] = make_shared<WordTicTacToeAI>("Computer", secondSymbol); break;
        case GAME_MISERE: players[1] = make_shared<MisereSmartAI>("Computer", secondSymbol); break;
        case GAME_DIAMOND: players[1] = make_shared<DiamondSmartAI>("Computer", secondSymbol); break;
        case GAME_SUS: players[1] = make_shared<SUSSmartAI>("Computer", secondSymbol); break;
        case GAME_FOUR: players[1] = make_shared<FourSmartAI>("Computer", secondSymbol); break;
        case GAME_4X4: players[1] = make_shared<FourByFourTicTacToe_SmartPlayer>("Computer", secondSymbol); break;
        case GAME_PYRAMID: players[1] = make_shared<PyramidSmartPlayer>("Computer", secondSymbol); break;
        case GAME_MEMORY: players[1] = make_shared<MemorySmartPlayer>("Computer", secondSymbol); break;
        default: players[1] = make_shared<bgf::RandomPlayer<char>>("Computer", secondSymbol); break;
        }
    }
    else
    {
        players[1] = make_shared<bgf::Player<char>>(
            player2Name, secondSymbol, bgf::PlayerType::HUMAN
        );
    }

    switch (selectedGame)
    {
    case GAME_XO:
        charBoard = make_shared<XOBoard>();
        break;

    case GAME_OBSTACLES:
        charBoard = make_shared<ObstaclesBoard>();
        break;

    case GAME_5X5:
        charBoard = make_shared<FiveByFiveBoard>();
        break;

    case GAME_WORD:
    {
        auto wordBoard = make_shared<WordTicTacToeBoard>();

        if (!wordBoard->dictionary_loaded())
        {
            MessageBoxA(
                hwndMain,
                "The dictionary file dic.txt was not found.\n\n"
                "Place dic.txt in the program's working directory.",
                "Dictionary Not Found",
                MB_OK | MB_ICONWARNING
            );

            ResetSession();
            currentScreen = MENU;
            HidePlayerInputs();
            return;
        }

        charBoard = wordBoard;
        break;
    }

    case GAME_MISERE:
        charBoard = make_shared<MisereBoard>();
        break;

    case GAME_DIAMOND:
        charBoard = make_shared<DiamondBoard>();
        break;

    case GAME_SUS:
        charBoard = make_shared<SUSBoard>();
        break;

    case GAME_FOUR:
        charBoard = make_shared<FourBoard>();
        break;

    case GAME_4X4:
        charBoard = make_shared<FourByFourTicTacToe_Board>();
        break;

    case GAME_PYRAMID:
        charBoard = make_shared<PyramidBoard>();
        break;

    case GAME_MEMORY:
        charBoard = make_shared<MemoryBoard>();
        break;

    default:
        return;
    }

    charEngine = make_shared<bgf::GameEngine<char>>(
        charBoard,
        players
    );
}

void CreateNumericalGame()
{
    array<shared_ptr<bgf::Player<int>>, 2> players;

    players[0] = make_shared<bgf::Player<int>>(
        player1Name,
        1,
        bgf::PlayerType::HUMAN
    );

    if (selectedMode == HUMAN_COMPUTER)
    {
        players[1] = make_shared<bgf::RandomPlayer<int>>(
            "Computer",
            2
        );
    }
    else
    {
        players[1] = make_shared<bgf::Player<int>>(
            player2Name,
            2,
            bgf::PlayerType::HUMAN
        );
    }

    intBoard = make_shared<NumericalBoard>();

    intEngine = make_shared<bgf::GameEngine<int>>(
        intBoard,
        players
    );
}

void StartSelectedGame()
{
    ReadPlayerNames();

    ResetSession();

    if (selectedGame == GAME_NUMERICAL)
        CreateNumericalGame();
    else
        CreateCharGame();

    if (currentScreen != MENU)
    {
        currentScreen = PLAYING;
        HidePlayerInputs();
    }

    InvalidateRect(hwndMain, nullptr, FALSE);
}

// ============================================================
// 5x5 RESULT
// ============================================================

int CountFiveByFiveLines(char symbol)
{
    if (!charBoard)
        return 0;

    auto matrix = charBoard->get_board_matrix();

    int rows = (int)matrix.size();

    if (rows == 0)
        return 0;

    int cols = (int)matrix[0].size();
    int total = 0;

    int dr[4] = { 0, 1, 1, 1 };
    int dc[4] = { 1, 0, 1, -1 };

    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            if (matrix[r][c] != symbol)
                continue;

            for (int d = 0; d < 4; d++)
            {
                int r1 = r + dr[d];
                int c1 = c + dc[d];

                int r2 = r + 2 * dr[d];
                int c2 = c + 2 * dc[d];

                if (r1 < 0 || r1 >= rows ||
                    c1 < 0 || c1 >= cols ||
                    r2 < 0 || r2 >= rows ||
                    c2 < 0 || c2 >= cols)
                    continue;

                if (matrix[r1][c1] == symbol &&
                    matrix[r2][c2] == symbol)
                {
                    total++;
                }
            }
        }
    }

    return total;
}

void CheckFiveByFiveEnd()
{
    if (selectedGame != GAME_5X5 || !charBoard)
        return;

    if (charBoard->get_n_moves() < 24)
        return;

    int xLines = CountFiveByFiveLines('X');
    int oLines = CountFiveByFiveLines('O');

    customFinished = true;

    if (xLines > oLines)
        customResult = "X wins! More groups of three.";
    else if (oLines > xLines)
        customResult = "O wins! More groups of three.";
    else
        customResult = "Draw! Both players have the same score.";
}

// ============================================================
// GAME STATUS
// ============================================================

bool IsGameFinished()
{
    if (customFinished)
        return true;

    if (selectedGame == GAME_NUMERICAL)
    {
        if (!intEngine)
            return true;

        return intEngine->get_status() !=
            bgf::GameStatus::IN_PROGRESS;
    }

    if (!charEngine)
        return true;

    return charEngine->get_status() !=
        bgf::GameStatus::IN_PROGRESS;
}

string GetGameResult()
{
    if (customFinished)
        return customResult;

    if (selectedGame == GAME_NUMERICAL && intEngine)
        return intEngine->get_status_message();

    if (charEngine)
        return charEngine->get_status_message();

    return "";
}

void RunComputerTurn()
{
    if (selectedMode != HUMAN_COMPUTER || IsGameFinished())
        return;

    if (selectedGame == GAME_NUMERICAL)
    {
        if (intEngine &&
            intEngine->get_current_player().get_type() !=
            bgf::PlayerType::HUMAN)
        {
            intEngine->step_ai();
        }
    }
    else
    {
        if (charEngine &&
            charEngine->get_current_player().get_type() !=
            bgf::PlayerType::HUMAN)
        {
            charEngine->step_ai();
        }
    }

    CheckFiveByFiveEnd();
}

// ============================================================
// BOARD LAYOUT
// ============================================================

void CalculateBoardLayout()
{
    int rows = 3;
    int cols = 3;

    if (selectedGame == GAME_OBSTACLES)
        rows = cols = 6;
    else if (selectedGame == GAME_FOUR)
    {
        rows = 6;
        cols = 7;
    }
    else if (selectedGame == GAME_4X4)
        rows = cols = 4;
    else if (selectedGame == GAME_PYRAMID){
    rows = 3;
    cols = 5;
    }
    else if (selectedGame == GAME_5X5 ||
             selectedGame == GAME_DIAMOND)
        rows = cols = 5;

    int availableW = windowWidth - 390;
    int availableH = windowHeight - 310;

    boardSize = min(availableW, availableH);
    boardSize = min(boardSize, 570);

    if (boardSize < 240)
        boardSize = 240;

    cellSize = boardSize / max(rows, cols);
    boardSize = cellSize * max(rows, cols);

    boardX = 350 + (availableW - boardSize) / 2;
    boardY = 215 + (availableH - boardSize) / 2;

    if (boardX < 330)
        boardX = 330;

    if (boardY < 160)
        boardY = 160;
}

// ============================================================
// MENU
// ============================================================

void DrawMenu(HDC hdc)
{
    DrawBackground(hdc);
    DrawHeader(hdc);

    DrawTextAt(
        hdc,
        "WELCOME TO GAME BOARD",
        0, 148,
        windowWidth, 55,
        WHITE, 38, true,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE
    );

    DrawTextAt(
        hdc,
        "Choose your game and start playing",
        0, 206,
        windowWidth, 30,
        MUTED, 17, false,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE
    );

    int cardW = 340;
    int cardH = 125;
    int gapX = 25;
    int gapY = 25;

    int totalW = 3 * cardW + 2 * gapX;
    int startX = (windowWidth - totalW) / 2;
    int startY = 220;

    float age = (GetTickCount64() - screenStart) / 1000.0f;

    for (int i = 0; i < 12; i++)
    {
        int row = i / 3;
        int col = i % 3;

        int x = startX + col * (cardW + gapX);
        int baseY = startY + row * (cardH + gapY);

        // cards slide up one after another
        float enter = EaseOut((age - i * 0.04f) / 0.35f);

        if (enter < 1)
            needsAnimation = true;

        float hover = HoverAmount(x, baseY, cardW, cardH);
        int y = baseY + (int)((1 - enter) * 30 - hover * 6);

        COLORREF accent = ACCENTS[i];

        DrawShadow(hdc, x, y, cardW, cardH, 36);

        if (hover > 0)
        {
            Glow(
                (float)x, (float)y, (float)cardW, (float)cardH, 18,
                accent, 24, hover * 0.5f
            );
        }

        GradientRect(
            (float)x, (float)y, (float)cardW, (float)cardH, 18,
            Mix(PANEL2, accent, 0.14f + hover * 0.18f),
            Mix(PANEL, accent, 0.03f + hover * 0.08f)
        );

        DrawRoundedBorder(
            hdc,
            x, y,
            cardW, cardH,
            Mix(PANEL3, accent, 0.25f + hover * 0.75f),
            36,
            hover > 0.5f ? 2 : 1
        );

        GradientRect(
            (float)x + 18, (float)y + 20, 50, 50, 14,
            Mix(accent, WHITE, 0.2f), Mix(accent, BG, 0.25f)
        );

        DrawTextAt(
            hdc,
            "0" + to_string(i + 1),
            x + 18, y + 20,
            50, 50,
            WHITE, 22, true,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE
        );

        DrawTextAt(
            hdc,
            games[i].name,
            x + 84, y + 20,
            cardW - 96, 50,
            WHITE, 20, true
        );

        DrawTextAt(
            hdc,
            hover > 0.5f ? "OPEN GAME  >" : "Explore game",
            x + 84, y + 80,
            cardW - 100, 25,
            Mix(MUTED, Mix(accent, WHITE, 0.45f), hover),
            15, false
        );
    }

    DrawTextAt(
        hdc,
        "FCAI  |  CS 213",
        0, windowHeight - 45,
        windowWidth, 25,
        MUTED, 13, true,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE
    );
}

// ============================================================
// SETUP
// ============================================================

void DrawInputField(HDC hdc, int x, int y, COLORREF accent)
{
    GradientRect((float)x, (float)y, 450, 48, 12, FIELD, FIELD);
    DrawRoundedBorder(hdc, x, y, 450, 48, Mix(PANEL3, accent, 0.55f), 24, 2);
}

void DrawSetup(HDC hdc)
{
    DrawBackground(hdc);
    DrawHeader(hdc);

    DrawTextAt(
        hdc,
        "LET'S PLAY",
        0, 135,
        windowWidth, 50,
        WHITE, 38, true,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE
    );

    DrawTextAt(
        hdc,
        "Customize your game experience",
        0, 188,
        windowWidth, 28,
        MUTED, 16, false,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE
    );

    int x = (windowWidth - 650) / 2;
    int y = 230;

    DrawPanel(hdc, x, y, 650, 545);

    DrawTextAt(
        hdc,
        games[selectedGame].name,
        x + 30, y + 20,
        590, 45,
        Mix(ACCENTS[selectedGame], WHITE, 0.4f), 27, true,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE
    );

    DrawTextAt(
        hdc,
        "CHOOSE YOUR GAME MODE",
        x + 40, y + 85,
        570, 28,
        MUTED, 13, true,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE
    );

    DrawButton(
        hdc,
        x + 55, y + 125,
        255, 58,
        "Human vs Human",
        selectedMode == HUMAN_HUMAN ? PINK : PANEL2,
        selectedMode == HUMAN_HUMAN
    );

    DrawButton(
        hdc,
        x + 340, y + 125,
        255, 58,
        "Human vs Computer",
        selectedMode == HUMAN_COMPUTER ? PURPLE : PANEL2,
        selectedMode == HUMAN_COMPUTER
    );

    DrawTextAt(
        hdc,
        "PLAYER 1 NAME",
        x + 100, 468,
        450, 25,
        XCOLOR, 13, true
    );

    DrawInputField(hdc, x + 100, 500, XCOLOR);

    DrawTextAt(
        hdc,
        selectedMode == HUMAN_HUMAN ? "PLAYER 2 NAME" : "PLAYER 2",
        x + 100, 575,
        450, 25,
        OCOLOR, 13, true
    );

    DrawInputField(hdc, x + 100, 607, OCOLOR);

    if (selectedMode == HUMAN_COMPUTER)
    {
        DrawTextAt(
            hdc,
            "Computer  |  AI Player",
            x + 116, 607,
            420, 48,
            WHITE, 17, true
        );
    }

    DrawButton(
        hdc,
        x + 55, y + 465,
        190, 52,
        "BACK",
        PANEL2
    );

    DrawButton(
        hdc,
        x + 275, y + 455,
        320, 68,
        "PLAY  >",
        PINK
    );
}

// ============================================================
// BOARD DRAWING
// ============================================================

struct WinLine
{
    int r1, c1, r2, c2;
};

// X and O are drawn as shapes, stroke by stroke
void DrawMark(float cx, float cy, float size, const string& symbol, float t)
{
    float s = size * 0.25f;
    float thick = size * 0.11f;

    if (symbol == "X")
    {
        float a = EaseOut(t * 2);
        float b = EaseOut(t * 2 - 1);

        auto stroke = [&](float width, float alpha, float soft)
        {
            SoftLine(cx - s, cy - s, cx - s + 2 * s * a, cy - s + 2 * s * a,
                     width, XCOLOR, alpha, soft);

            if (b > 0)
            {
                SoftLine(cx + s, cy - s, cx + s - 2 * s * b, cy - s + 2 * s * b,
                         width, XCOLOR, alpha, soft);
            }
        };

        stroke(thick, 0.28f, size * 0.12f);
        stroke(thick, 1.0f, 1.0f);
    }
    else
    {
        SoftArc(cx, cy, s * 1.08f, thick, 1.0f * EaseOut(t), OCOLOR, 1.0f, 1.0f);

        if (t >= 1)
            SoftArc(cx, cy, s * 1.08f, thick, 1.0f, OCOLOR, 0.25f, size * 0.12f);
    }
}

template<typename T>
void DrawBoardMatrix(
    HDC hdc,
    const vector<vector<T>>& matrix
)
{
    int rows = (int)matrix.size();

    if (rows == 0)
        return;

    int cols = (int)matrix[0].size();
    ULONGLONG now = GetTickCount64();

    // register new pieces (the computer's move appears a moment later)
    vector<pair<int, string>> fresh;

    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            T value = matrix[r][c];
            string symbol;

            if constexpr (is_same_v<T, char>)
            {
                if (value != '#' && value != '.' && value != ' ' && value != 0)
                    symbol = string(1, value);
            }
            else
            {
                if (value != 0 && value != -1)
                    symbol = to_string(value);
            }

            int id = r * 10 + c;
            auto found = pieceAnims.find(id);

            if (symbol.empty())
            {
                if (found != pieceAnims.end())
                    pieceAnims.erase(found);
            }
            else if (found == pieceAnims.end() || found->second.symbol != symbol)
            {
                fresh.push_back({ id, symbol });
            }
        }
    }

    for (auto& piece : fresh)
    {
        bool later = fresh.size() > 1 && piece.first != lastHumanCell;

        pieceAnims[piece.first] = { piece.second, now + (later ? 450 : 0) };
    }

    DrawPanel(
        hdc,
        boardX - 12, boardY - 12,
        boardSize + 24, boardSize + 24
    );

    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            int x = boardX + c * cellSize;
            int y = boardY + r * cellSize;

            T value = matrix[r][c];

            bool blocked = false;

            if constexpr (is_same_v<T, char>)
                blocked = (value == '#');

            auto found = pieceAnims.find(r * 10 + c);
            bool empty = found == pieceAnims.end();
            bool selected = r == selectedRow && c == selectedCol;

            float hover = 0;

            if (!blocked && empty && !IsGameFinished())
                hover = HoverAmount(x + 3, y + 3, cellSize - 6, cellSize - 6);

            COLORREF top = blocked ? BLOCKED : Mix(PANEL2, PURPLE, hover * 0.55f);
            COLORREF bottom = blocked ? BLOCKED : Mix(PANEL, BLUE, hover * 0.35f);

            GradientRect(
                (float)x + 3, (float)y + 3,
                (float)cellSize - 6, (float)cellSize - 6,
                12, top, bottom
            );

            DrawRoundedBorder(
                hdc,
                x + 3, y + 3,
                cellSize - 6, cellSize - 6,
                selected ? GOLD : Mix(blocked ? PANEL : GRID, PINK2, hover),
                24, selected ? 3 : 1
            );

            if (blocked)
            {
                // the obstacle is shown as a "#"
                float u = cellSize / 10.0f;

                for (int k = 4; k <= 6; k += 2)
                {
                    SoftLine(x + k * u, y + 3 * u, x + k * u, y + 7 * u, 4, GRID);
                    SoftLine(x + 3 * u, y + k * u, x + 7 * u, y + k * u, 4, GRID);
                }
            }
            else if (!empty)
            {
                float t = now < found->second.start
                    ? 0.0f
                    : (now - found->second.start) / 320.0f;

                if (t < 1)
                    needsAnimation = true;

                if (t <= 0)
                    continue;

                const string& symbol = found->second.symbol;

                if (symbol == "X" || symbol == "O")
                {
                    DrawMark(
                        x + cellSize / 2.0f, y + cellSize / 2.0f,
                        (float)cellSize, symbol, Clamp01(t)
                    );
                }
                else
                {
                    DrawTextAt(
                        hdc,
                        symbol,
                        x, y,
                        cellSize, cellSize,
                        Mix(PANEL2, WHITE, EaseOut(t)),
                        max(20, (int)(cellSize / 2 * (0.6f + 0.4f * EaseOut(t)))),
                        true,
                        DT_CENTER | DT_VCENTER | DT_SINGLELINE
                    );
                }
            }
        }
    }
}

// ============================================================
// WINNING LINE  (display only, reads the board, changes nothing)
// ============================================================

// first run of `length` cells in one direction that passes the test
template<typename T, typename Test>
bool FindRun(
    const vector<vector<T>>& m,
    int length,
    Test test,
    vector<WinLine>& out,
    int skipDirection = -1,
    int* usedDirection = nullptr
)
{
    int dr[4] = { 0, 1, 1, 1 };
    int dc[4] = { 1, 0, 1, -1 };
    int rows = (int)m.size();

    for (int d = 0; d < 4; d++)
    {
        if (d == skipDirection)
            continue;

        for (int r = 0; r < rows; r++)
        {
            int cols = (int)m[r].size();

            for (int c = 0; c < cols; c++)
            {
                int endR = r + (length - 1) * dr[d];
                int endC = c + (length - 1) * dc[d];

                if (endR < 0 || endR >= rows || endC < 0 || endC >= cols)
                    continue;

                vector<T> cells;

                for (int k = 0; k < length; k++)
                    cells.push_back(m[r + k * dr[d]][c + k * dc[d]]);

                if (test(cells))
                {
                    out.push_back({ r, c, endR, endC });

                    if (usedDirection)
                        *usedDirection = d;

                    return true;
                }
            }
        }
    }

    return false;
}

bool IsDictionaryWord(const string& word)
{
    static set<string> words;
    static bool loaded = false;

    if (!loaded)
    {
        ifstream file("dic.txt");
        string item;

        while (file >> item)
        {
            for (auto& ch : item)
                ch = (char)toupper((unsigned char)ch);

            words.insert(item);
        }

        loaded = true;
    }

    return words.count(word) > 0;
}

vector<WinLine> FindWinningLines()
{
    vector<WinLine> lines;

    if (!IsGameFinished())
        return lines;

    if (selectedGame == GAME_NUMERICAL)
    {
        if (intBoard)
        {
            FindRun(intBoard->get_display_matrix(), 3, [](const vector<int>& v)
            {
                return v[0] > 0 && v[1] > 0 && v[2] > 0 &&
                       v[0] + v[1] + v[2] == 15;
            }, lines);
        }

        return lines;
    }

    if (!charBoard)
        return lines;

    auto m = charBoard->get_display_matrix();

    if (selectedGame == GAME_WORD)
    {
        FindRun(m, 3, [](const vector<char>& v)
        {
            return IsDictionaryWord(string(v.begin(), v.end()));
        }, lines);

        return lines;
    }

    if (selectedGame == GAME_SUS)
    {
        auto sus = dynamic_pointer_cast<SUSBoard>(charBoard);
        if (!sus)
            return lines;

        char winner = sus->get_score('S') > sus->get_score('U') ? 'S' : 'U';
        if (sus->get_score('S') == sus->get_score('U'))
            return lines;

        FindRun(m, 3, [winner](const vector<char>& v)
        {
            return v[0] == 'S' && v[1] == 'U' && v[2] == 'S';
        }, lines);

        // The board's SUS scoring counts all completed sequences. Show the
        // winning player's score in the result panel; the sequence overlay is
        // a visual cue and does not change the board or score.
        return lines;
    }

    if (selectedGame == GAME_5X5)
    {
        // highlight every group of three that belongs to the winner
        int x = CountFiveByFiveLines('X');
        int o = CountFiveByFiveLines('O');

        if (x == o)
            return lines;

        char winner = x > o ? 'X' : 'O';
        int dr[4] = { 0, 1, 1, 1 };
        int dc[4] = { 1, 0, 1, -1 };

        for (int r = 0; r < 5; r++)
            for (int c = 0; c < 5; c++)
                for (int d = 0; d < 4; d++)
                {
                    int r2 = r + 2 * dr[d];
                    int c2 = c + 2 * dc[d];

                    if (r2 < 0 || r2 >= 5 || c2 < 0 || c2 >= 5)
                        continue;

                    if (m[r][c] == winner &&
                        m[r + dr[d]][c + dc[d]] == winner &&
                        m[r2][c2] == winner)
                        lines.push_back({ r, c, r2, c2 });
                }

        return lines;
    }

    for (char symbol : { 'X', 'O' })
    {
        auto same = [symbol](const vector<char>& v)
        {
            return all_of(v.begin(), v.end(),
                          [symbol](char ch) { return ch == symbol; });
        };

        if (selectedGame == GAME_DIAMOND)
        {
            // needs a four and a three in different directions
            for (int skip = 0; skip < 4; skip++)
            {
                vector<WinLine> pair;
                int direction = -1;

                auto four = [&](const vector<char>& v) { return same(v); };

                if (FindRun(m, 4, four, pair, skip, &direction) &&
                    FindRun(m, 3, same, pair, direction))
                    return pair;
            }
        }
        else
        {
            int length = (selectedGame == GAME_OBSTACLES ||
                          selectedGame == GAME_FOUR) ? 4 : 3;

            if (FindRun(m, length, same, lines))
                return lines;
        }
    }

    return lines;
}

void DrawWinningLines()
{
    vector<WinLine> lines = FindWinningLines();

    if (lines.empty())
        return;

    ULONGLONG now = GetTickCount64();

    if (winStart == 0)
    {
        // wait until the last piece has finished appearing
        winStart = now;

        for (auto& piece : pieceAnims)
            winStart = max(winStart, piece.second.start + 300);
    }

    float t = now < winStart ? 0.0f : (now - winStart) / 450.0f;

    if (t < 1)
        needsAnimation = true;

    if (t <= 0)
        return;

    float grow = EaseOut(t);

    for (auto& line : lines)
    {
        float x1 = boardX + (line.c1 + 0.5f) * cellSize;
        float y1 = boardY + (line.r1 + 0.5f) * cellSize;
        float x2 = boardX + (line.c2 + 0.5f) * cellSize;
        float y2 = boardY + (line.r2 + 0.5f) * cellSize;

        // stretch a little past the centre of the end cells
        float dx = x2 - x1;
        float dy = y2 - y1;
        float length = sqrtf(dx * dx + dy * dy);
        float extra = cellSize * 0.34f / length;

        x1 -= dx * extra;
        y1 -= dy * extra;
        x2 += dx * extra;
        y2 += dy * extra;

        float ex = x1 + (x2 - x1) * grow;
        float ey = y1 + (y2 - y1) * grow;
        float thick = max(7.0f, cellSize * 0.075f);

        SoftLine(x1, y1, ex, ey, thick, WINCOLOR, 0.45f, thick * 1.8f);
        SoftLine(x1, y1, ex, ey, thick, WINCOLOR);
        SoftLine(x1, y1, ex, ey, thick * 0.3f, WHITE, 0.85f);
    }
}

// ============================================================
// GAME SCREEN
// ============================================================

void DrawGame(HDC hdc)
{
    DrawBackground(hdc);
    DrawHeader(hdc);
    DrawRules(hdc);

    CalculateBoardLayout();

    string currentName;

    if (selectedGame == GAME_NUMERICAL && intEngine)
        currentName = intEngine->get_current_player().get_name();
    else if (charEngine)
        currentName = charEngine->get_current_player().get_name();

    DrawTextAt(
        hdc,
        games[selectedGame].name,
        340, 145,
        windowWidth - 370, 35,
        WHITE, 26, true,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE
    );

    if (!IsGameFinished())
    {
        DrawTextAt(
            hdc,
            "CURRENT TURN  |  " + currentName,
            340, 178,
            windowWidth - 370, 30,
            PINK2, 16, true,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE
        );
    }

    if (selectedGame == GAME_NUMERICAL && intBoard)
    {
        DrawBoardMatrix(
            hdc,
            intBoard->get_display_matrix()
        );
    }
    else if (charBoard)
    {
        DrawBoardMatrix(
            hdc,
            charBoard->get_display_matrix()
        );
    }

    DrawWinningLines();

    if (selectedGame == GAME_NUMERICAL && !IsGameFinished())
    {
        DrawTextAt(
            hdc,
            "Player 1: Odd numbers     |     Player 2: Even numbers",
            340,
            boardY + boardSize + 16,
            windowWidth - 370,
            30,
            MUTED, 13, true,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE
        );
    }

    if (selectedGame == GAME_WORD && selectedRow != -1)
    {
        DrawTextAt(
            hdc,
            "Cell selected. Press a letter A-Z on your keyboard.",
            340,
            boardY + boardSize + 42,
            windowWidth - 370,
            30,
            PINK2, 14, true,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE
        );
    }

    if (selectedGame == GAME_NUMERICAL && selectedRow != -1)
    {
        DrawTextAt(
            hdc,
            "Cell selected. Press an available number on your keyboard.",
            340,
            boardY + boardSize + 42,
            windowWidth - 370,
            30,
            PINK2, 14, true,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE
        );
    }

    if (IsGameFinished())
    {
        int resultY = boardY + boardSize + 22;
        int resultW = windowWidth - 650;

        Glow(340, (float)resultY, (float)resultW, 56, 14, GOLD, 18, 0.3f);
        DrawPanel(hdc, 340, resultY, resultW, 56);
        DrawRoundedBorder(hdc, 340, resultY, resultW, 56, GOLD, 32, 2);

        DrawTextAt(
            hdc,
            GetGameResult(),
            355,
            resultY,
            resultW - 30,
            56,
            WINCOLOR, 19, true,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS
        );
    }

    DrawButton(
        hdc,
        windowWidth - 285,
        windowHeight - 75,
        115, 42,
        "MENU",
        PANEL2
    );

    DrawButton(
        hdc,
        windowWidth - 155,
        windowHeight - 75,
        120, 42,
        "NEW GAME",
        PINK
    );
}

// ============================================================
// CLICK HANDLERS
// ============================================================

void HandleMenuClick(int x, int y)
{
    int cardW = 340;
    int cardH = 125;
    int gapX = 25;
    int gapY = 25;

    int totalW = 3 * cardW + 2 * gapX;
    int startX = (windowWidth - totalW) / 2;
    int startY = 220;

    for (int i = 0; i < 12; i++)
    {
        int row = i / 3;
        int col = i % 3;

        int cx = startX + col * (cardW + gapX);
        int cy = startY + row * (cardH + gapY);

        if (IsInside(x, y, cx, cy, cardW, cardH))
        {
            selectedGame = (GameID)i;
            selectedMode = HUMAN_HUMAN;
            currentScreen = SETUP;

            CreatePlayerInputs();

            InvalidateRect(hwndMain, nullptr, FALSE);
            return;
        }
    }
}

void HandleSetupClick(int x, int y)
{
    int left = (windowWidth - 650) / 2;
    int top = 230;

    if (IsInside(x, y, left + 55, top + 125, 255, 58))
    {
        selectedMode = HUMAN_HUMAN;

        if (editPlayer2)
            ShowWindow(editPlayer2, SW_SHOW);
    }
    else if (IsInside(x, y, left + 340, top + 125, 255, 58))
    {
        selectedMode = HUMAN_COMPUTER;

        if (editPlayer2)
            ShowWindow(editPlayer2, SW_HIDE);
    }
    else if (IsInside(x, y, left + 55, top + 465, 190, 52))
    {
        currentScreen = MENU;
        HidePlayerInputs();
    }
    else if (IsInside(x, y, left + 275, top + 455, 320, 68))
    {
        StartSelectedGame();
    }

    InvalidateRect(hwndMain, nullptr, FALSE);
}

void HandleBoardClick(int x, int y)
{
    if (IsInside(
        x, y,
        windowWidth - 285,
        windowHeight - 75,
        115, 42
    ))
    {
        ResetSession();
        currentScreen = MENU;
        HidePlayerInputs();

        InvalidateRect(hwndMain, nullptr, FALSE);
        return;
    }

    if (IsInside(
        x, y,
        windowWidth - 155,
        windowHeight - 75,
        120, 42
    ))
    {
        StartSelectedGame();
        return;
    }

    if (IsGameFinished())
        return;

    if (selectedGame == GAME_NUMERICAL)
    {
        if (!intBoard || !intEngine)
            return;
    }
    else
    {
        if (!charBoard || !charEngine)
            return;
    }

    CalculateBoardLayout();

    if (x < boardX || y < boardY ||
        x >= boardX + boardSize ||
        y >= boardY + boardSize)
        return;

    int row = (y - boardY) / cellSize;
    int col = (x - boardX) / cellSize;

    // Four-in-a-Row uses a 6x7 board. A click selects a column;
    // the move is placed in that column's lowest available cell.
    if (selectedGame == GAME_FOUR)
    {
        if (row < 0 || row >= 6 || col < 0 || col >= 7)
            return;

        auto fourBoard = dynamic_pointer_cast<FourBoard>(charBoard);
        if (!fourBoard)
            return;

        auto current = charEngine->get_current_player();
        if (selectedMode == HUMAN_COMPUTER &&
            current.get_type() != bgf::PlayerType::HUMAN)
            return;

        int dropRow = fourBoard->get_next_row(col);
        if (dropRow == -1)
            return;

        lastHumanCell = dropRow * 10 + col;
        bgf::Move<char> move(dropRow, col, current.get_symbol());
        if (charEngine->submit_move(move))
            RunComputerTurn();

        InvalidateRect(hwndMain, nullptr, FALSE);
        return;
    }

    if (selectedGame == GAME_4X4)
    {
        auto current = charEngine->get_current_player();

        if (selectedMode == HUMAN_COMPUTER && current.get_type() != bgf::PlayerType::HUMAN)
        return;
        auto matrix = charBoard->get_board_matrix();
        char symbol = current.get_symbol();
        if (selectedRow == -1){
            // First click
            if (matrix[row][col] == symbol){
                selectedRow = row;
                selectedCol = col;
            }
        }
    else{
        if (matrix[row][col] == symbol){
            selectedRow = row;
            selectedCol = col;
        }
        else if (matrix[row][col] == ' '){
            bgf::Move<char> move(row, col, symbol, selectedRow, selectedCol);

            if (charEngine->submit_move(move)){
                selectedRow = -1;
                selectedCol = -1;
                RunComputerTurn();
            }
        }
    }
    InvalidateRect(hwndMain, nullptr, FALSE);
    return;
    }

    if (selectedGame == GAME_NUMERICAL ||
        selectedGame == GAME_WORD)
    {
        if (selectedMode == HUMAN_COMPUTER)
        {
            if (selectedGame == GAME_NUMERICAL)
            {
                if (intEngine->get_current_player().get_type() !=
                    bgf::PlayerType::HUMAN)
                    return;
            }
            else
            {
                if (charEngine->get_current_player().get_type() !=
                    bgf::PlayerType::HUMAN)
                    return;
            }
        }

        selectedRow = row;
        selectedCol = col;
    }
    else
    {
        auto current = charEngine->get_current_player();

        if (selectedMode == HUMAN_COMPUTER &&
            current.get_type() != bgf::PlayerType::HUMAN)
            return;

        lastHumanCell = row * 10 + col;

        bgf::Move<char> move(
            row,
            col,
            current.get_symbol()
        );

        if (charEngine->submit_move(move))
        {
            CheckFiveByFiveEnd();
            RunComputerTurn();
        }
    }

    InvalidateRect(hwndMain, nullptr, FALSE);
}

// ============================================================
// KEYBOARD
// ============================================================

void HandleKey(WPARAM key)
{
    if (currentScreen != PLAYING || IsGameFinished())
        return;

    if (selectedRow < 0 || selectedCol < 0)
        return;

    if (selectedGame == GAME_NUMERICAL)
    {
        if (key < '1' || key > '9')
            return;

        auto& current = intEngine->get_current_player();

        if (selectedMode == HUMAN_COMPUTER &&
            current.get_type() != bgf::PlayerType::HUMAN)
            return;

        int number = (int)(key - '0');
        int parity = current.get_symbol();

        if ((parity == 1 && number % 2 == 0) ||
            (parity == 2 && number % 2 != 0))
        {
            MessageBoxA(
                hwndMain,
                "Choose a number with the correct parity.",
                "Invalid Number",
                MB_OK | MB_ICONINFORMATION
            );
            return;
        }

        auto matrix = intBoard->get_board_matrix();

        for (auto& row : matrix)
        {
            for (auto value : row)
            {
                if (value == number)
                {
                    MessageBoxA(
                        hwndMain,
                        "This number has already been used.",
                        "Number Used",
                        MB_OK | MB_ICONINFORMATION
                    );
                    return;
                }
            }
        }

        lastHumanCell = selectedRow * 10 + selectedCol;

        bgf::Move<int> move(
            selectedRow,
            selectedCol,
            number
        );

        if (intEngine->submit_move(move))
            RunComputerTurn();

        selectedRow = -1;
        selectedCol = -1;
    }
    else if (selectedGame == GAME_WORD)
    {
        if (key < 'A' || key > 'Z')
            return;

        auto current = charEngine->get_current_player();

        if (selectedMode == HUMAN_COMPUTER &&
            current.get_type() != bgf::PlayerType::HUMAN)
            return;

        lastHumanCell = selectedRow * 10 + selectedCol;

        bgf::Move<char> move(
            selectedRow,
            selectedCol,
            (char)key
        );

        if (charEngine->submit_move(move))
            RunComputerTurn();

        selectedRow = -1;
        selectedCol = -1;
    }

    InvalidateRect(hwndMain, nullptr, FALSE);
}

// ============================================================
// PAINT - DOUBLE BUFFERING
// ============================================================

void ReleaseCanvas()
{
    if (!canvas.dc)
        return;

    SelectObject(canvas.dc, canvas.oldBitmap);
    DeleteObject(canvas.bitmap);
    DeleteDC(canvas.dc);

    canvas = Canvas();
}

// the back buffer is kept between frames and rebuilt only on resize
bool PrepareCanvas(HDC screenDC, int width, int height)
{
    if (canvas.dc && canvas.w == width && canvas.h == height)
        return true;

    ReleaseCanvas();

    if (width <= 0 || height <= 0)
        return false;

    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;

    canvas.dc = CreateCompatibleDC(screenDC);
    canvas.bitmap = CreateDIBSection(
        screenDC, &info, DIB_RGB_COLORS, &bits, nullptr, 0
    );
    canvas.oldBitmap = (HBITMAP)SelectObject(canvas.dc, canvas.bitmap);
    canvas.pixels = (DWORD*)bits;
    canvas.w = width;
    canvas.h = height;
    backgroundCache.clear();

    return bits != nullptr;
}

void PaintApplication(HWND hwnd)
{
    PAINTSTRUCT ps;
    HDC screenDC = BeginPaint(hwnd, &ps);

    RECT clientRect;
    GetClientRect(hwnd, &clientRect);

    int width = clientRect.right;
    int height = clientRect.bottom;

    if (PrepareCanvas(screenDC, width, height))
    {
        ULONGLONG now = GetTickCount64();
        float dt = min(50.0f, (float)(now - lastFrame));
        lastFrame = now;

        frameStep = 1.0f - expf(-max(dt, 15.0f) / 60.0f);
        needsAnimation = false;

        if (shownScreen != currentScreen)
        {
            shownScreen = currentScreen;
            screenStart = now;
            hoverAnims.clear();
        }

        if (currentScreen == MENU)
            DrawMenu(canvas.dc);
        else if (currentScreen == SETUP)
            DrawSetup(canvas.dc);
        else if (currentScreen == PLAYING)
            DrawGame(canvas.dc);

        BitBlt(
            screenDC,
            0, 0,
            width, height,
            canvas.dc,
            0, 0,
            SRCCOPY
        );

        // the timer only runs while something is moving
        if (needsAnimation)
            SetTimer(hwnd, 1, 15, nullptr);
        else
            KillTimer(hwnd, 1);
    }

    EndPaint(hwnd, &ps);
}

// ============================================================
// WINDOW PROCEDURE
// ============================================================

LRESULT CALLBACK WindowProcedure(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
)
{
    switch (msg)
    {
    case WM_SIZE:
    {
        windowWidth = LOWORD(lParam);
        windowHeight = HIWORD(lParam);

        PositionPlayerInputs();

        InvalidateRect(hwnd, nullptr, TRUE);
        return 0;
    }

    case WM_TIMER:
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;

    case WM_ERASEBKGND:
        return 1;

    case WM_CTLCOLOREDIT:
    {
        HDC hdc = (HDC)wParam;

        SetTextColor(hdc, WHITE);
        SetBkColor(hdc, FIELD);

        if (!editBrush)
            editBrush = CreateSolidBrush(FIELD);

        return (LRESULT)editBrush;
    }

    case WM_MOUSEMOVE:
    {
        int newX = GET_X_LPARAM(lParam);
        int newY = GET_Y_LPARAM(lParam);

        if (newX != mouseX || newY != mouseY)
        {
            mouseX = newX;
            mouseY = newY;

            InvalidateRect(hwnd, nullptr, FALSE);
        }

        TRACKMOUSEEVENT event = {};
        event.cbSize = sizeof(TRACKMOUSEEVENT);
        event.dwFlags = TME_LEAVE;
        event.hwndTrack = hwnd;

        TrackMouseEvent(&event);

        return 0;
    }

    case WM_MOUSELEAVE:
    {
        mouseX = -1;
        mouseY = -1;

        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    }

    case WM_LBUTTONDOWN:
    {
        int x = GET_X_LPARAM(lParam);
        int y = GET_Y_LPARAM(lParam);

        if (currentScreen == MENU)
            HandleMenuClick(x, y);
        else if (currentScreen == SETUP)
            HandleSetupClick(x, y);
        else if (currentScreen == PLAYING)
            HandleBoardClick(x, y);

        return 0;
    }

    case WM_KEYDOWN:
        if (GetFocus() != editPlayer1 &&
            GetFocus() != editPlayer2)
        {
            HandleKey(wParam);
        }
        return 0;

    case WM_PAINT:
        PaintApplication(hwnd);
        return 0;

    case WM_DESTROY:
        KillTimer(hwnd, 1);
        ReleaseCanvas();

        if (inputFont)
            DeleteObject(inputFont);

        if (editBrush)
            DeleteObject(editBrush);

        if (windowBrush)
            DeleteObject(windowBrush);

        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(
        hwnd,
        msg,
        wParam,
        lParam
    );
}

// ============================================================
// WINMAIN
// ============================================================

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int nCmdShow
)
{
    const char CLASS_NAME[] = "FCAIBoardGamesWindow";

    windowBrush = CreateSolidBrush(BG);

    WNDCLASSA wc = {};

    wc.lpfnWndProc = WindowProcedure;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = windowBrush;

    if (!RegisterClassA(&wc))
        return 0;

    hwndMain = CreateWindowExA(
        0,
        CLASS_NAME,
        "FCAI - CS213 Board Games",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        1280,
        850,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (!hwndMain)
        return 0;

    ShowWindow(hwndMain, nCmdShow);
    UpdateWindow(hwndMain);

    MSG msg = {};

    while (GetMessage(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}