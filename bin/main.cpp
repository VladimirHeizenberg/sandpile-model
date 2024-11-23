#include <iostream>

#include "lib/parser/parser.h"
#include "lib/sandpile/sandpile.h"
#include "lib/string/string.h"

int main(int argc, char** argv) {
    CommandLineArgs args;
    ReadArguments(&args, argc, argv);
    RunUtility(args);
}