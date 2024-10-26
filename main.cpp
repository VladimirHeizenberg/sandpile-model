#include <iostream>

#include "string.h"
#include "lib/parser/parser.h"

int main(int argc, char** argv) {
    CommandLineArgs args;
    ReadArguments(&args, argc, argv);
    std::cout << args.input_path << std::endl
              << args.output_path << std::endl
              << args.max_iter << std::endl
              << args.freq << std::endl;
    
}