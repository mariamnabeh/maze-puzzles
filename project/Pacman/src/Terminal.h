#pragma once
#include <string>
#include <cstdio>
#include <cctype>
#include <chrono>
#include <thread>
#include <cstdlib>
#ifdef _WIN32
  #include <windows.h>
  #include <conio.h>
#else
  #include <termios.h>
  #include <unistd.h>
  #include <sys/select.h>
  #include <csignal>
#endif

enum class Key { None, Up, Down, Left, Right, Quit, Hint, Bot, Theme, Pause, Other };

class Terminal {
public:
    Terminal() {
#ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if (GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | 0x0004);
#else
        if (tcgetattr(STDIN_FILENO, &saved_) == 0) {
            savedOk_ = true;
            termios raw = saved_;
            raw.c_lflag &= ~(ICANON | ECHO);
            raw.c_cc[VMIN] = 0; raw.c_cc[VTIME] = 0;
            tcsetattr(STDIN_FILENO, TCSANOW, &raw);
        }
        std::signal(SIGINT, onSignal);
        std::signal(SIGTERM, onSignal);
#endif
        std::fputs("\033[?25l\033[2J", stdout);
        std::fflush(stdout);
    }
    ~Terminal() { restore(); }

    void show(const std::string& frame) {
        std::fputs("\033[H", stdout);
        std::fwrite(frame.data(), 1, frame.size(), stdout);
        std::fputs("\033[J", stdout);
        std::fflush(stdout);
    }
    void clear() { std::fputs("\033[2J", stdout); }
    static void sleepMs(int ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }

    Key poll() {
        Key last = Key::None;
#ifdef _WIN32
        while (_kbhit()) {
            int c = _getch();
            Key k = Key::Other;
            if (c == 0 || c == 224) {
                switch (_getch()) { case 72: k = Key::Up; break; case 80: k = Key::Down; break;
                                    case 75: k = Key::Left; break; case 77: k = Key::Right; break; }
            } else k = fromChar(c);
            if (k != Key::Other) last = k; else if (last == Key::None) last = Key::Other;
        }
#else
        int c;
        while ((c = readByte()) != -1) {
            Key k = Key::Other;
            if (c == 27) {
                int a = readByte();
                if (a == '[' || a == 'O') {
                    switch (readByte()) { case 'A': k = Key::Up; break; case 'B': k = Key::Down; break;
                                          case 'D': k = Key::Left; break; case 'C': k = Key::Right; break; }
                }
            } else k = fromChar(c);
            if (k != Key::Other) last = k; else if (last == Key::None) last = Key::Other;
        }
#endif
        return last;
    }

private:
    static Key fromChar(int c) {
        switch (std::tolower(c)) {
            case 'w': return Key::Up;    case 's': return Key::Down;
            case 'a': return Key::Left;  case 'd': return Key::Right;
            case 'q': return Key::Quit;  case 'h': return Key::Hint;
            case 'b': return Key::Bot;   case 't': return Key::Theme;
            case ' ': case 'p': return Key::Pause;
        }
        return Key::Other;
    }
#ifndef _WIN32
    inline static termios saved_{};
    inline static bool savedOk_ = false;
    static int readByte() {
        fd_set fds; FD_ZERO(&fds); FD_SET(STDIN_FILENO, &fds);
        timeval tv{0, 0};
        if (select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv) <= 0) return -1;
        unsigned char ch;
        return read(STDIN_FILENO, &ch, 1) == 1 ? ch : -1;
    }
    static void onSignal(int) { restore(); _exit(0); }
#endif
    static void restore() {
        std::fputs("\033[0m\033[?25h\n", stdout);
        std::fflush(stdout);
#ifndef _WIN32
        if (savedOk_) tcsetattr(STDIN_FILENO, TCSANOW, &saved_);
#endif
    }
};
