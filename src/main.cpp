#include <iostream>
#include <program.h>

int main() {
    Program program;
    if (!program.initialize()) {
        std::cerr << "Failed to initialize program" << std::endl;
        return -1;
    }

    program.run();
    return 0;
}