#ifndef FIG_AST_H
#define FIG_AST_H

#include <cstdint>
#include <string>

namespace fig {
    struct Expr {
        enum Kind { Num, Var } kind = Num;
        int64_t num = 0;
        std::string name;
        int line = 0;
    };

    struct Stmt {
        enum Kind { Local, Assign, Print } kind = Local;
        std::string name;  // variable name (Local/Assign)
        Expr expr;         // value, or the argument for Print
        int line = 0;
    };
}

#endif