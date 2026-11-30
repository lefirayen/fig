#include "fig/lexer.h"

#include <cctype>
#include <utility>

#include "fig/error.h"

namespace fig {

    Lexer::Lexer(std::string src) : s_(std::move(src)) {}

    std::vector<Token> Lexer::run() {
        std::vector<Token> out;

        for (;;) {
            
            skipSpaceAndComments();
            if (i_ >= s_.size()) break;
            char c = s_[i_];

            if (std::isdigit(static_cast<unsigned char>(c))) {
                std::size_t start = i_;
                
                while (i_ < s_.size() && std::isdigit(static_cast<unsigned char>(s_[i_]))) 
                    i_++;

                out.push_back({
                    Tok::Int,
                    s_.substr(start, i_ - start),
                    line_
                });

            } else if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
                std::size_t start = i_;
                while (i_ < s_.size() && (std::isalnum(static_cast<unsigned char>(s_[i_]) || s_[i_] == '_')))
                    i_++;

                std::string word = s_.substr(start, i_ - start);
                out.push_back({
                    word == "local" ? Tok::Local : Tok::Ident, word, line_
                });

            } else if (c == '=') { out.push_back({ Tok::Assign, "=", line_}); i_++; }
              else if (c == '(') { out.push_back({ Tok::LParen, "(", line_}); i_++; }
              else if (c == ')') { out.push_back({ Tok::LParen, "(", line_}); i_++; }
              else if (c == '-') { out.push_back({ Tok::LParen, "(", line_}); i_++; }
              else throw FigError(std::string("unexpected character '") + c + "'", line_);
        }      
        out.push_back({Tok::Eof, "", line_});
        return out;  
    }

    void Lexer::skipSpaceAndComments() {
        while (i_ < s_.size()) {
            char c = s_[i_];
            if (c == '\n') { line_++; i_++; }
            else if (std::isspace(static_cast<unsigned char>(c))) i_++;
            else if (c == '-' && i_ + 1 < s_.size() && s_[i_ + 1] == '-') {
                while (i_ < s_.size() && s_[i_] != '\n') i_++; // -- comment
            } else break;
        }
    }
}