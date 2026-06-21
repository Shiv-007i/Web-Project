#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <string>
#include <algorithm>
#include <csignal>
#include <windows.h>

using namespace std;
using namespace chrono;

const int COLS = 120;
const int ROWS = 30;

constexpr int ms(int seconds, int millis) { return seconds * 1000 + millis; }

struct Lyric
{
    string text;
    int timestamp;
};

static volatile sig_atomic_t g_quit = 0;
void onSignal(int) { g_quit = 1; }

void moveCursor(int row, int col)
{
    cout << "\033[" << row << ";" << col << "H" << flush;
}

void clearLyricLine()
{
    moveCursor(ROWS / 2, 1);
    cout << "\033[2K" << flush;
}

void typeWriter(const string& text, int charSpeedMs = 55)
{
    for (char c : text)
    {
        if (g_quit) break;
        cout << c << flush;
        this_thread::sleep_for(milliseconds(charSpeedMs));
    }
}

int main()
{
    signal(SIGINT, onSignal);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    system("title Ankh Teri Qaatil");
    system("mode con: cols=120 lines=30");

    cout << "\033[2J\033[H";
    cout << "\033[40m\033[97m";
    cout << "\033[?25l";
    cout << flush;

    vector<Lyric> lyrics =
    {
        // Intro types in ~1.5s, stays until 5.5s for her to read
        
        {"Zulfein lehra de jo tu",                ms( 5,  500)},
        {"Shaam yeh dhal jaaye",                  ms( 8,  200)},
        {"Jab se dekha hai tujhko",               ms(10,  680)},
        {"Kho baitha hoon dil",                   ms(13,  100)},
        {"Ek pal bhi tujhse doori",               ms(15,  770)},
        {"Sehna ab mushkil",                      ms(18,  270)},
        {"Ankh teri qaatil",                      ms(20,  230)},
        {"Jana le le meri jaan",                  ms(21,  750)},
        {"Main hoon haazir",                      ms(23,  160)},
        {"Kabhi thoda muskura de mere khaatir",   ms(24,  520)},
        {"Teri yaadon mein doob raha dil",        ms(27,   10)},
        {"Ankh teri qaatil",                      ms(30,  740)},
        {"Jana le le meri jaan",                  ms(32,   50)},
        {"Main hoon haazir",                      ms(33,  350)},
        {"Kabhi thoda muskura de mere khaatir",   ms(34,  530)},
        {"Teri yaadon mein doob raha dil",        ms(37,  300)},
    };

    const int charSpeedMs = 55;

    auto startTime = steady_clock::now();

    for (const auto& line : lyrics)
    {
        if (g_quit) break;

        int textLen     = static_cast<int>(line.text.length());
        int centerCol   = max(1, (COLS - textLen) / 2);
        int typingDurMs = textLen * charSpeedMs;

        auto wakeTime = startTime + milliseconds(line.timestamp - typingDurMs);
        this_thread::sleep_until(wakeTime);

        if (g_quit) break;

        clearLyricLine();
        moveCursor(ROWS / 2, centerCol);
        typeWriter(line.text, charSpeedMs);
    }

    if (!g_quit)
        this_thread::sleep_for(seconds(3));

    clearLyricLine();
    cout << "\033[?25h\033[0m" << flush;

    return 0;
}