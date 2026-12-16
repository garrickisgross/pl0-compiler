#ifndef PRINT_H
#define PRINT_H
#include "errors.h"
#include "types.h"

#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define BOLD_YL "\033[1;33m"
#define RESET   "\033[0m"

void print_err(STATUS err_no, BuildContext ctx);

#endif // PRINT_H

