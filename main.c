#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include "lexer.h"
#include "parser.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Wrong syntax. Expected: %s <filename.hk>\n", argv[0]);
    }

    FILE *file;
    file = fopen(argv[1], "r");
    if (!file) {
        printf("Error: File not found\n");
        exit(1);
    }

    Token *tokens = lexer(file);
    for (size_t i = 0; tokens[i].type != END_OF_TOKENS; i++) {
        print_token(tokens[i]);
    }
    printf("============================\n");

    parser(tokens);
    return 0;
}
