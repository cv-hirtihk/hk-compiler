#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef enum {
  INT,
  KEYWORD,
  SEPARATOR,
  END_OF_TOKENS,
} TokenType;

typedef struct {
  TokenType type;
  char *value;
} Token;

void print_token(Token token) {
    printf("TOKEN VALUE: ");
    for (int i = 0; token.value[i] != '\0'; i++) {
        printf("%c", token.value[i]);
    }
    if (token.type == INT) {
        printf(" TOKEN TYPE: INT\n");
    }
    if (token.type == KEYWORD) {
        printf(" TOKEN TYPE: KEYWORD\n");
    }
    if (token.type == SEPARATOR) {
        printf(" TOKEN TYPE: SEPARATOR\n");
    }
}

Token* generate_number(char *buffer, int *current_index) {
    Token *token = malloc(sizeof(Token));
    token->type = INT;
    char *value = malloc(sizeof(char) * 8);
    int value_index = 0; 
    while (isdigit(buffer[*current_index]) && buffer[*current_index] != '\0') {
        value[value_index] = buffer[*current_index];
        value_index++;
        (*current_index)++;
    }
    value[value_index] = '\0';
    token->value = value;
    (*current_index)--;
    return token;
}

Token* generate_keyword(char *buffer, int *current_index) {
    Token *token = malloc(sizeof(Token));
    char *keyword = malloc(sizeof(char) * 8);
    int value_index = 0;
    while(isalpha(buffer[*current_index]) && buffer[*current_index] != '\0') {
        keyword[value_index] = buffer[*current_index];
        (*current_index)++;
        value_index++;
    }
    if(strcmp(keyword, "exit")) {
        printf("TYPE EXIT\n");
        keyword[value_index] = '\0';
        token->value = keyword;
        token->type = KEYWORD;
    }
    (*current_index)--;
    return token;
}

Token* generate_separator(char *buffer, int *current_index) {
    Token *token = malloc(sizeof(Token));
    token->value = malloc(sizeof(char) * 2);
    token->value[0] = buffer[*current_index];
    token->value[1] = '\0';
    token->type = SEPARATOR;
    return token;
}

Token* lexer(FILE *file) {
    fseek(file, 0, SEEK_END);
    int size = ftell(file);
    fseek(file, 0, SEEK_SET);
    char *buffer = malloc(size + 1);
    buffer[size] = '\0';
    fread(buffer, 1, size, file);
    fclose(file);

    Token *tokens = malloc(sizeof(Token) * 1024);
    int current_index = 0;
    size_t token_index = 0;

    while(buffer[current_index] != '\0') {
        Token *token = malloc(sizeof(Token)); 
        if (buffer[current_index] == ';') {
            token = generate_separator(buffer, &current_index);
            tokens[token_index] = *token;
            token_index++;
        } else if (buffer[current_index] == '(') {
            token = generate_separator(buffer, &current_index);
            tokens[token_index] = *token;
            token_index++;
        } else if (buffer[current_index] == ')') {
            token = generate_separator(buffer, &current_index);
            tokens[token_index] = *token;
            token_index++;
        } else if (isdigit(buffer[current_index])) {
            token = generate_number(buffer, &current_index);
            tokens[token_index] = *token;
            token_index++;
        } else if (isalpha(buffer[current_index])) {
            token = generate_keyword(buffer, &current_index);
            tokens[token_index] = *token;
            token_index++;
        }
        free(token);
        current_index++;
    }
    tokens[token_index].value = '\0';
    tokens[token_index].type = END_OF_TOKENS;
    return tokens;
}
