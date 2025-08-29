#include <fstream>
#include "words.h"

int main (int argc, char *argv[]) {
    if (argc != 2) return EXIT_FAILURE;

    std::ifstream jsf (argv[1], std::ifstream::in);

    if (!jsf.is_open()) return EXIT_FAILURE;

    std::string word;

    std::ofstream ofs("words.txt");
    while (!jsf.eof()) {
        ofs << w_peek(jsf) << "\t\t";
        ofs << w_take(jsf) << "\n";
    }

    jsf.close();

    return 0;
}