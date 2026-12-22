#pragma once
#include <string>

struct Theme {
    std::string wall, floor, dot, power;
    std::string pacOpen[4];
    std::string pacClosed;
    std::string ghost[4];
    std::string scared, scaredBlink;
};

inline const Theme& theme() {
    static const Theme classic = [] {
        Theme x;
        x.wall  = "\033[44m  \033[0m";
        x.floor = "  ";
        x.dot   = "\033[37m \xC2\xB7\033[0m";
        x.power = "\033[1;97m \xE2\x97\x8F\033[0m";
        x.pacOpen[0] = "\033[1;93m V\033[0m";
        x.pacOpen[1] = "\033[1;93m >\033[0m";
        x.pacOpen[2] = "\033[1;93m \xCE\x9B\033[0m";
        x.pacOpen[3] = "\033[1;93m <\033[0m";
        x.pacClosed  = "\033[1;93m O\033[0m";
        x.ghost[0] = "\033[1;91m M\033[0m";
        x.ghost[1] = "\033[1;95m M\033[0m";
        x.ghost[2] = "\033[1;96m M\033[0m";
        x.ghost[3] = "\033[1;38;5;208m M\033[0m";
        x.scared      = "\033[1;97;45m w\033[0m";
        x.scaredBlink = "\033[1;30;47m w\033[0m";
        return x;
    }();
    return classic;
}
