#ifndef _FIG_ERRORS_H
#define _FIG_ERRORS_H

#include <stdexcept>
#include <string> 

namespace fig {
    struct FigError : std::runtime_error {
        FigError(const std::string& msg, int line)
            : std::runtime_error("line " + std::to_string(line) + ": " + msg) {}
    };
    
}

#endif