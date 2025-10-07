#include "header.h"

//Check keyword
int isKeyword(const char *word) {
    for (int i = 0; i < sizeof(res_kwords_data)/sizeof(res_kwords_data[0]); i++) {
        if (strcmp(word, res_kwords_data[i]) == 0) return 1;
    }
    for (int i = 0; i < sizeof(res_kwords_non_data)/sizeof(res_kwords_non_data[0]); i++) {
        if (strcmp(word, res_kwords_non_data[i]) == 0) return 1;
    }
    return 0;
}

//Check single-char symbol
int isSymbol(char c) {
    for (int i = 0; i < sizeof(symbols)/sizeof(symbols[0]); i++) {
        if (c == symbols[i]) return 1;
    }
    return 0;
}

//Check single-char operator
int isOperator(char c) {
    for (int i = 0; i < sizeof(operators)/sizeof(operators[0]); i++) {
        if (c == operators[i]) return 1;
    }
    return 0;
}

// Check multi-char operator
int isMultiOp(const char *s) {
    for (int i = 0; i < sizeof(oper1)/sizeof(oper1[0]); i++) {
        if (strcmp(s, oper1[i]) == 0) return 1;
    }
    return 0;
}

//Process buffer (after hitting delimiter)
void processBuffer(char *buffer) {
    if (strlen(buffer) == 0) return;

    if (isKeyword(buffer)) {
        printf("%-12s %s\n", "KEYWORD    :", buffer);
    } else if (isdigit(buffer[0])) {
        printf("%-12s %s\n", "NUMBER     :", buffer);
    } else {
        printf("%-12s %s\n", "IDENTIFIER :", buffer);
    }

    buffer[0] = '\0'; // reset
}

//Main tokenizer
void tokenize(FILE *fp) {
    char c;
    char buffer[100] = "";
    int i = 0;

    while ((c = fgetc(fp)) != EOF) {
       // skip preprocessor directive
        if (c == '#') { 
        while ((c = fgetc(fp)) != '\n' && c != EOF);
        continue;
         }
        // If whitespace -> process buffer
        if (isspace(c)) {
            processBuffer(buffer);
            i = 0;
            continue;
        }

        // Check multi-char operator
        if (isOperator(c)) {
            buffer[i] = '\0';
            processBuffer(buffer);
            i = 0;

            char next = fgetc(fp);
            char op[3] = {c, next, '\0'};
            if (isMultiOp(op)) {
                printf("%-12s %s\n", "OPERATOR   :", op);
            } else {
                ungetc(next, fp);
                printf("%-12s %c\n", "OPERATOR   :", c);
            }
            continue;
        }

        // Check symbols
        if (isSymbol(c)) {
            buffer[i] = '\0';
            processBuffer(buffer);
            i = 0;
            printf("%-12s %c\n", "SYMBOL     :", c);
            continue;
        }

        // Else -> accumulate in buffer
        buffer[i++] = c;
        buffer[i] = '\0';
    }

    // Last token (if file doesn't end with space)
    processBuffer(buffer);
}
