#include <iostream>
#include <fstream>
#include <sstream>

#include <cctype>
#include <cstdint>
#include <stdexcept>

#include <vector>
#include <string>
#include <unordered_map>

#include <regex>

// --------------- Errors ---------------------
struct FigError : std::runtime_error {
    FigError(const std::string& msg, int line) : std::runtime_error("line " + std::to_string(line) + ": " + msg) {}
};


// ---------------------------- Lexer ---------------------------- 
enum class Tok { Local, Ident, Int, Assign, LParen, RParen, Minus, Eof };

struct Token {
    Tok type;
    std::string text;
    int line;
};

class Lexer {
    public:
        explicit Lexer(std::string src) : s_(std::move(src)) {}

        std::vector<Token> run() {
            std::vector<Token> out;

            for (;;) {
                skipSpaceAndComments();

                if (i_ >= s_.size()) break;
                char c = s_[i_];

                if (std::isdigit((unsigned char)c)) {
                    
                    size_t start = i_;
                    while (i_ < s_.size() && std::isdigit((unsigned char)s_[i_])) 
                        i_++;

                    out.push_back({Tok::Int, s_.substr(start, i_ - start), line_});
                
                } else if (std::isalpha((unsigned char)c) || c == '_') {
                    
                    size_t start = i_;
                    while (i_ < s_.size() && (std::isalnum((unsigned char)s_[i_]) || s_[i_] == '_'))
                        i_++;
                    
                    std::string word = s_.substr(start, i_ - start);
                    out.push_back({word == "local" ? Tok::Local : Tok::Ident, word, line_});

                } else if (c == '=') { out.push_back({Tok::Assign, "=", line_}); i_++; }
                  else if (c == '(') { out.push_back({Tok::LParen, "(", line_}); i_++; }
                  else if (c == ')') { out.push_back({Tok::RParen, ")", line_}); i_++; }
                  else if (c == '-') { out.push_back({Tok::Minus,  "-", line_}); i_++; }
                  else throw FigError(std::string("unexpected character '") + c + "'", line_);
            }

            out.push_back({Tok::Eof, "", line_});
            return out;
        }

        private:
            void skipSpaceAndComments() {
                while (i_ < s_.size()) {
                    char c = s_[i_];
                    if (c == '\n') { line_++; i_++; }
                    else if (std::isspace((unsigned char)c)) i_++;
                    else if (c == '-' && i_ + 1 < s_.size() && s_[i_ + 1] == '-') {
                        while (i_ < s_.size() && s_[i_] != '\n') i_++;
                    }
                    else break;
                }
            }

            std::string s_;
            size_t i_ = 0;
            int line_ = 1;
};

// ---------------------------- AST ----------------------------

struct Expr {
    enum Kind { Num, Var } kind;
    int64_t num = 0;
    std::string name;
    int line = 0;
};

struct Stmt {
    enum Kind { Local, Assign, Print } kind;
    std::string name; // variable name (local / assign)
    Expr expr;        // value, or the argument for Print
    int line = 0;
};

// ---------------------------- Parser ----------------------------

class Parser {
    public: 
        explicit Parser(std::vector<Token> t) : t_(std::move(t)) {}

        std::vector<Stmt> run() {
            std::vector<Stmt> prog;
            while (peek().type != Tok::Eof) prog.push_back(statement());
            return prog;
        }

    private:
        const Token& peek() const { return t_[p_]; }

        Token next() { return t_[p_++]; }

        Token expect(Tok type, const char* what) {
            if (peek().type != type)
                throw FigError(std::string("excepted ") + what, peek().line);
            return next();
        }

        Stmt statement() {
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
                    throw FigError("Unknown function '" + id.text + "'", id.line);
                next();
                s.kind = Stmt::Print;
                s.expr = expression();
                expect(Tok::RParen, "')'");
            } else {
                throw FigError("expected '=' or '(' after '" + id.text + "'", id.line);
            }

            return s;
        }

        Expr expression() {
            Expr e;
            e.line = peek().line;
            bool neg = false;
            
            if (peek().type == Tok::Minus) { neg = true; next(); }
            
            if (peek().type == Tok::Int) {
                e.kind = Expr::Num;
                
                try {
                    e.num = std::stoll(next().text);
                } catch(...) {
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

        std::vector<Token> t_;
        size_t p_ = 0;
};

// ---------------------------- Interpreter ----------------------------

class Interpreter {
    public:
        void run(const std::vector<Stmt>& prog) {

            for (const Stmt& s : prog)
                exec(s);
            
        }

    private:
        int64_t eval(const Expr& e) {
            if (e.kind == Expr::Num)
                return e.num;
            
            auto it = vars_.find(e.name);
            if (it == vars_.end()) 
                throw FigError("undefined variables '" + e.name + "'", e.line);
            
            return it->second;
        }

        void exec(const Stmt& s) {
            switch (s.kind) {
                case Stmt::Local:
                case Stmt::Assign:
                    vars_[s.name] = eval(s.expr);
                    break;
                case Stmt::Print:
                    std::cout << eval(s.expr) << '\n';
                    break;
            }
        }

        std::unordered_map<std::string, int64_t> vars_;
};

bool validFileExtension(std::string filename, std::string ext) {

    
    std::regex ext_regex(R"(^.+\)" + ext + R"($)", std::regex_constants::icase);
    
    if (std::regex_match(filename, ext_regex)) {
        return true;
    } else {
        return false;
    }
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        std::cerr << "Usage: fig <filename>\n";
        return EXIT_FAILURE;
    }

    std::string path = argv[1];

    if (path.size() < 4 || !validFileExtension(path, ".fig")) {
        std::cerr << "error: source files must have the .fig extension\n";
        return EXIT_FAILURE;
    }

    std::ifstream in(path);
    if (!in) {
        std::cerr << "error: cannot open " << path << '\n';
        return EXIT_FAILURE;
    }

    std::stringstream buf;
    buf << in.rdbuf();

    try {
        auto tokens = Lexer(buf.str()).run();
        auto program = Parser(std::move(tokens)).run();
        Interpreter().run(program);
    } catch (const FigError& e) {
        std::cerr << "Fig Error: " << e.what() << "\n";
        return EXIT_FAILURE;
    }   

    return EXIT_SUCCESS;
}