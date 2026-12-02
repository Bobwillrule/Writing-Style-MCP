#include "writing_style/version.hpp"

#include <iostream>
#include <string_view>

int main(int argc, char* argv[]) {
    constexpr std::string_view program = WRITING_STYLE_PROGRAM;
    if (argc == 2 && std::string_view{argv[1]} == "--version") {
        std::cout << program << ' ' << writing_style::version() << '\n';
        return 0;
    }

    std::cerr << "Usage: " << program << " --version\n";
    return 1;
}
