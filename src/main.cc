#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <regex>

#include "fig/interpreter.h"
#include "fig/parser.h"
#include "fig/lexer.h"
#include "fig/error.h"

bool validFileExtension(std::string filename, std::string ext) {

    std::regex ext_regex(R"(^.+\)" + ext + R"($)", std::regex_constants::icase);
    
    if (std::regex_match(filename, ext_regex)) {
        return true;
    } else {
        return false;
    }
}

int main(int argc, char *argv[], char *envp[]) {
    if (argc != 2) {
        std::cerr << "usage: fig <filename.fig>";
        return EXIT_FAILURE;
    }   

    std::string path = argv[1];
    if (path.size() < 4 || !validFileExtension(path, ".fig")) {
        std::cerr << "error: source files must have the .fig extension\n";
        return EXIT_FAILURE;
    }

    std::ifstream in(path);
    if (!in) {
        std::cerr << "error: cannot open " << path << "\n";
        return EXIT_FAILURE;
    }

    std::stringstream buf;
    buf << in.rdbuf();

    try {
        auto tokens  = fig::Lexer(buf.str()).run();
        auto program = fig::Parser(std::move(tokens)).run(); 
        fig::Interpreter().run(program);
    } catch (const fig::FigError& e) {
        std::cerr << "fig error: " << e.what() << "\n";
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}