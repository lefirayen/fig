#include "fig/interpreter.h"

#include <iostream>

#include "fig/error.h"

namespace fig {
    void Interpreter::run(const std::vector<Stmt>& prog) {
        for (const Stmt& s : prog)
            exec(s);
    }

    int64_t Interpreter::eval(const Expr& e) {
        if (e.kind == Expr::Num) return e.num;

        auto it = vars_.find(e.name);
        if (it == vars_.end())
            throw FigError("undefined variable '" + e.name + "'", e.line);
        
        return it->second;
    }

    void Interpreter::exec(const Stmt& s) {
        switch(s.kind) {
            case Stmt::Local:
            case Stmt::Assign:
                vars_[s.name] = eval(s.expr);
                break;
            case Stmt::Print:
                std::cout << eval(s.expr) << '\n';
                break;
        }
    }
}