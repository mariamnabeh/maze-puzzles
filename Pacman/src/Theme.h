#pragma once
#include <string>
#include <vector>

struct Theme {
    std::string name;
    std::string wall, floor, dot, power, hint;
    std::string pacOpen[4];
    std::string pacClosed;
    std::string ghost[4];
    std::string scared, scaredBlink;
};

inline std::vector<Theme> makeThemes() {
    std::vector<Theme> t;

    {
        Theme x;
        x.name  = "Classic";
        x.wall  = "\033[44m  \033[0m";
        x.floor = "  ";
        x.dot   = "\033[37m \xC2\xB7\033[0m";
        x.power = "\033[1;97m \xE2\x97\x8F\033[0m";
        x.hint  = "\033[1;32m \xE2\x80\xA2\033[0m";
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
        t.push_back(x);
    }

    {
        Theme x;
        x.name  = "Emoji";
        x.wall  = "\033[44m  \033[0m";
        x.floor = "  ";
        x.dot   = "\033[37m \xC2\xB7\033[0m";
        x.power = "\xF0\x9F\x8D\x8E";
        x.hint  = "\033[1;32m \xE2\x80\xA2\033[0m";
        x.pacOpen[0] = x.pacOpen[1] = x.pacOpen[2] = x.pacOpen[3] = "\xF0\x9F\x98\xAE";
        x.pacClosed  = "\xF0\x9F\x98\x90";
        x.ghost[0] = "\xF0\x9F\x91\xBB";
        x.ghost[1] = "\xF0\x9F\xA4\xA1";
        x.ghost[2] = "\xF0\x9F\x91\xBD";
        x.ghost[3] = "\xF0\x9F\x91\xB9";
        x.scared      = "\xF0\x9F\x98\xB1";
        x.scaredBlink = "\xF0\x9F\x98\xB1";
        t.push_back(x);
    }

    {
        Theme x = t[0];
        x.name = "Custom";
        t.push_back(x);
    }
    return t;
}
