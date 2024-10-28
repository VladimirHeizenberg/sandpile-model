#pragma once

#include <iostream>

#include "lib/string/string.h"

struct CommandLineArgs {
    String output_path;
    String input_path;
    uint64_t max_iter;
    uint64_t freq;
    bool endless = true;
};

int32_t ReadArguments(CommandLineArgs* args, int32_t argc, char** argv);
