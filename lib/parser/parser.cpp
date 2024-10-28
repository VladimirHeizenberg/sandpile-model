#include "parser.h"

#include <iostream>

#include "lib/string/string.h"

void PrintInstructionsForArguments() {
  std::cout << "Options:" << std::endl
            << "-h --help \t \t = Show this screen" << std::endl
            << "-o path --output=path\t = Path to the dir where "
               "the pictures will be saved" << std::endl
            << "-i path --input=path\t \t = Path to the tsv-file "
               "with the initial state " << std::endl
            << "-m n --max_iter=n\t \t = maximum number of iterations of model" << std::endl
            << "-f t --freq=t\t \t = frequency of saving the result" << std::endl;
  std::exit(0);
}

void PrintHelp() {
    std::cout << "Run with -h or --help to get more information" << std::endl;
}

bool IsCommand(String& argument) {
    return ((argument == "-i") || (argument == "--input")) ||
           ((argument == "-o") || (argument == "--output")) ||
           ((argument == "-m") || (argument == "--max_iter")) ||
           ((argument == "-f") || (argument == "--freq"));
}

int32_t FindEqualSymbol(String& argument) {
    int32_t i = 0;
    while (argument[i] != '\0') {
        if (argument[i] == '=') {
            return i;
        }
        i++;
    }
    return 0;
}

void ReadArgumentAndValue(CommandLineArgs* args, String& argument, String& value) {
    if ((argument == "-o") || (argument == "--output")) {
        args->output_path = value;
    } else if ((argument == "-i") || (argument == "--input")) {
        args->input_path = value;
    } else if (value.IsDigit()) {
        // arguments that need int32_t after them
        if ((argument == "-m") || (argument == "--max_iter")) {
            args->endless = false;
            args->max_iter = value.ToInt();
        } else if ((argument == "-f") || (argument == "--freq")) {
            args->freq = value.ToInt();
        }
    }
}

void ReadArgumentWithEqualSymbol(CommandLineArgs* args, String& argument, int32_t index_of_equal_symbol) {
    String command = argument.GetSubStr(0, index_of_equal_symbol);
    String value =
        argument.GetSubStr(index_of_equal_symbol + 1, (int)argument.Size());
    if (IsCommand(command)) {
        ReadArgumentAndValue(args, command, value);
    } else {
        std::cout << "Unknown argument: " << argument << std::endl;
        PrintHelp();
        std::exit(1);
    }
}

int32_t ReadArguments(CommandLineArgs* args, int32_t argc, char** argv) {
    bool is_after_end_of_options = false;
    for (int32_t i = 1; i < argc; i++) {
        String argument(argv[i]);

        int32_t equal_index = FindEqualSymbol(argument);

        if (argument == "-h" || argument == "--help") {
            PrintInstructionsForArguments();
        } else if (equal_index) {
            ReadArgumentWithEqualSymbol(args, argument, equal_index);
        } else {
            String value;
            if (i < argc - 1) {
                value = String(argv[i + 1]);
                i++;
            } else {
                std::cout << "Wrong format of argument: " << argument
                          << std::endl;
                PrintHelp();
                std::exit(1);
            }
            ReadArgumentAndValue(args, argument, value);
        }
    }
    return 0;
}
