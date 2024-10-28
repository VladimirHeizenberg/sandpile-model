#include <iostream>

#include "lib/parser/parser.h"
#include "lib/sandpile/sandpile.h"
#include "lib/string/string.h"

int main(int argc, char** argv) {
    CommandLineArgs args;
    ReadArguments(&args, argc, argv);
    std::cout << args.input_path << std::endl
              << args.output_path << std::endl
              << args.max_iter << std::endl
              << args.freq << std::endl;
    RunUtility(args);
}