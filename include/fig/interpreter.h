#ifndef FIG_INTERPRETER_H
#define FIG_INTERPRETER_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "fig/ast.h"

namespace fig {
    class Interpreter {
        public:
            void run(const std::vector<Stmt>& prog);

        private:
            int64_t eval(const Expr& e);
            void    exec(const Stmt& s);

            std::unordered_map<std::string, int64_t> vars_;
    };
}

#endif