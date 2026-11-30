#ifndef FIG_LEXER_H
#define FIG_LEXER_H

#include <cstddef>
#include <string>
#include <vector>

#include "fig/token.h"

namespace fig {
    class Lexer {
        public: 
            explicit Lexer(std::string src);
            std::vector<Token> run();

        private:
            void skipSpaceAndComments();

            std::string s_;
            std::size_t i_ = 0;
            int line_ = 1;
    };

}

#endif