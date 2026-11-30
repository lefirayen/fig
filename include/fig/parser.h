#ifndef FIG_PARSER_H
#define FIG_PARSER_H

#include <cstddef>
#include <vector>

#include "fig/ast.h"
#include "fig/token.h"

namespace fig {
    class Parser {
        public:
            explicit Parser(std::vector<Token> tokens);
            std::vector<Stmt> run();
        
        private:
            const Token& peek() const;
            Token next();
            Token expect(Tok type, const char* what);
            Stmt  statement();
            Expr  expression();
            
            std::vector<Token> t_;
            std::size_t p_ = 0;
    };
}

#endif