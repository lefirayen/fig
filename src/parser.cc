#include "fig/parser.h"

#include <string>
#include <utility>

#include "fig/error.h"

namespace fig {
    Parser::Parser(std::vector<Token> tokens) : t_(std::move(tokens)) {}

    std::vector<Stmt> Parser::run() {
        std::vector<Stmt> prog;
        while (peek().type != Tok::Eof)
            prog.push_back(statement());
            
        return prog;
    }

    const Token& Parser::peek() const { return t_[p_]; }

    Token Parser::next() { return t_[p_++]; }

    Token Parser::expect(Tok type, const char* what) {
        if (peek().type != type)
            throw FigError(std::string("expected ") + what, peek().line);
    
        return next();
    }

    Stmt Parser::statement() {
        Stmt s;
        s.line = peek().line;
        
        if (peek().type == Tok::Local) {
            next();
            s.kind = Stmt::Local;
            s.name = expect(Tok::Ident, "variable name").text;
            expect(Tok::Assign, "'='");
            s.expr = expression();
            return s;
        }

        Token id = expect(Tok::Ident, "statement");
        if (peek().type == Tok::Assign) {
            next();
            s.kind = Stmt::Assign;
            s.name = id.text;
            s.expr = expression();
        } else if (peek().type == Tok::LParen) {
            if (id.text != "print")
                throw FigError("unknown function '" + id.text + "'", id.line);
            next();
            s.kind = Stmt::Print;
            s.expr = expression();
            expect(Tok::RParen, "')'");
        } else {
            throw FigError("expected '=' or '(' after '" + id.text + "'", id.line);
        }

        return s;
    }

    Expr Parser::expression() {
        Expr e;
        e.line = peek().line;
        bool neg = false;
        if (peek().type == Tok::Minus) { neg = true; next(); }

        if (peek().type == Tok::Int) {
            e.kind = Expr::Num;
            try {
                e.num = std::stoll(next().text);
            } catch (...) {
                throw FigError("integer out of range", e.line);
            }

            if (neg) e.num = -e.num;

        } else if (peek().type == Tok::Ident && !neg) {
            e.kind = Expr::Var;
            e.name = next().text;
        } else {
            throw FigError("expected a value", e.line);
        }

        return e;
    }
}






