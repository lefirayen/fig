#ifndef _FIG_TOKEN_H
#define _FIG_TOKEN_H

#include <string>

namespace fig {
    enum class Tok { Local, Int, Ident, Assign, LParen, RParen, Minus, Eof};

    struct Token {
        Tok type;
        std::string text;
        int line;
    };
}

#endif