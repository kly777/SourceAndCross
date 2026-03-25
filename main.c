#include <stdio.h>

//=== TOKEN PART ===//
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_LEN 1024

typedef struct {
        char text[MAX_TOKEN_LEN];
} Token;

static _Bool is_single_char_token(char c) {
        static const char single_chars[] = "[]{}()|,+-*/&^%~?:";
        return strchr(single_chars, c) != NULL;
}

static inline _Bool is_delimiter(char c) {
        return isspace(c) || is_single_char_token(c);
}

void skip_comment(const char *code, int *pos) {
        if (code[*pos] == '/' && code[*pos + 1] == '/') {
                // 单行注释，跳过直到行尾
                while (code[*pos] != '\n' && code[*pos] != '\0') {
                        (*pos)++;
                }
        } else if (code[*pos] == '/' && code[*pos + 1] == '*') {
                // 多行注释
                (*pos) += 2;
                while (code[*pos] != '\0') {
                        if (code[*pos] == '*' && code[*pos + 1] == '/') {
                                (*pos) += 2;
                                break;
                        }
                        (*pos)++;
                }
        }
}

void skip_string(const char *code, int *pos) {
        char quote = code[*pos];
        (*pos)++;

        while (code[*pos] != '\0') {
                if (code[*pos] == '\\') {
                        (*pos) += 2; // 跳过转义字符
                        continue;
                }
                if (code[*pos] == quote) {
                        (*pos)++;
                        break;
                }
                (*pos)++;
        }
}

static void skip_whitespace(const char *code, int *pos) {
        while (code[*pos] && isspace(code[*pos])) {
                (*pos)++;
        }
}

static void copy_token(Token *dest, const char *src, int token_len) {
        if (token_len >= MAX_TOKEN_LEN) {
                token_len = MAX_TOKEN_LEN - 1;
        }
        memcpy(dest->text, src, token_len);
        dest->text[token_len] = '\0';
}

// 获取所有token，返回token数组和数量
Token *tokenize_all(const char *code, int *token_count) {
        Token *tokens = malloc(sizeof(Token) * 10000);
        if (!tokens)
                return NULL;

        int pos = 0;
        *token_count = 0;
        int len = strlen(code);

        while (pos < len) {
                skip_whitespace(code, &pos);
                if (pos >= len)
                        break;
                // 处理字符串
                if (code[pos] == '"' || code[pos] == '\'') {
                        int start = pos;
                        skip_string(code, &pos);
                        int token_len = pos - start;
                        copy_token(&tokens[*token_count], code + start,
                                   token_len);
                        (*token_count)++;
                        continue;
                }

                // 跳过注释
                if (code[pos] == '/' &&
                    (code[pos + 1] == '/' || code[pos + 1] == '*')) {
                        skip_comment(code, &pos);
                        continue;
                }

                // 预处理指令
                if (code[pos] == '#') {
                        int start = pos;
                        while (pos < len && code[pos] != '\n')
                                pos++;
                        copy_token(&tokens[*token_count], code + start,
                                   pos - start);
                        (*token_count)++;
                        continue;
                }

                // 比较运算符作为一个token
                if (code[pos] == '>' || code[pos] == '<' || code[pos] == '=' ||
                    code[pos] == '!') {
                        int start = pos;
                        pos++;
                        if (code[pos] == '=')
                                pos++;
                        int token_len = pos - start;
                        copy_token(&tokens[*token_count], code + start,
                                   token_len);
                        (*token_count)++;
                        continue;
                }

                // 自增自减处理 箭头运算符
                if (code[pos] == '+' || code[pos] == '-' || code[pos] == '*') {
                        int start = pos;
                        pos++;
                        if (code[pos] == '=' || code[pos] == '-' ||
                            code[pos] == '+' || code[pos] == '>') {
                                pos++;
                                int token_len = 2;
                                copy_token(&tokens[*token_count], code + start,
                                           token_len);
                                (*token_count)++;
                                continue;
                        } else {
                                int token_len = pos - start;
                                copy_token(&tokens[*token_count], code + start,
                                           token_len);
                                (*token_count)++;
                                continue;
                        }
                }

                // 逻辑运算符处理
                if (code[pos] == '!' || code[pos] == '&' || code[pos] == '|') {
                        int start = pos;
                        pos++;
                        if (code[pos] == '=' || code[pos] == '&' ||
                            code[pos] == '|')
                                pos++;
                        int token_len = pos - start;
                        copy_token(&tokens[*token_count], code + start,
                                   token_len);
                        (*token_count)++;
                        continue;
                }

                // 处理字符常量
                if (code[pos] == '\'') {
                        int start = pos;
                        skip_string(code, &pos);
                        int token_len = pos - start;
                        copy_token(&tokens[*token_count], code + start,
                                   token_len);
                        (*token_count)++;
                        continue;
                }

                // 处理单字符token
                if (is_single_char_token(code[pos])) {
                        tokens[*token_count].text[0] = code[pos];
                        tokens[*token_count].text[1] = '\0';
                        (*token_count)++;
                        pos++;
                        continue;
                }

                // 处理标识符、数字等
                if (!is_delimiter(code[pos])) {
                        int start = pos;
                        while (pos < len && !is_delimiter(code[pos])) {
                                pos++;
                        }
                        int token_len = pos - start;
                        copy_token(&tokens[*token_count], code + start,
                                   token_len);
                        (*token_count)++;
                        continue;
                }

                // 其他字符（理论上不应该到这里）
                pos++;
        }

        return tokens;
}

// ====GAME PART==== //
int front_buffer[3][3] = {0};
int back_buffer[3][3] = {0};

char x_or_o(int i) { return "EXO"[i]; }

void render() {
        for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                        printf("%c ", x_or_o(front_buffer[i][j]));
                }
                printf("\n");
        }
}

_Bool check_win() {
        for (int i = 0; i < 3; i++) {
                if (front_buffer[i][0] == front_buffer[i][1] &&
                    front_buffer[i][1] == front_buffer[i][2] &&
                    front_buffer[i][0] != 0) {
                        return 1;
                }
                if (front_buffer[0][i] == front_buffer[1][i] &&
                    front_buffer[1][i] == front_buffer[2][i] &&
                    front_buffer[0][i] != 0) {
                        return 1;
                }
        }
        if (front_buffer[0][0] == front_buffer[1][1] &&
            front_buffer[1][1] == front_buffer[2][2] &&
            front_buffer[0][0] != 0) {
                return 1;
        }
        if (front_buffer[0][2] == front_buffer[1][1] &&
            front_buffer[1][1] == front_buffer[2][0] &&
            front_buffer[0][2] != 0) {
                return 1;
        }
        return 0;
}

void set(int input, int player) {
        if (player) {
                front_buffer[input / 3][input % 3] = 1;
        } else {
                front_buffer[input / 3][input % 3] = 2;
        }
}

// int player = 1;
// int main() {
//   int input;

// start:
//   render();

//   scanf_s("%d", &input);
//   if (input < 1 || input > 9 || front_buffer[input / 3][input % 3] != 0) {
//     printf("Invalid move\n");
//     goto start;
//   }
//   set(input, player);
//   if (check_win()) {
//     render();
//     printf("Player %c wins!\n", "OX"[player]);
//     return 0;
//   }

//   player = !player;

//   main();
// }
int main() {
        FILE *file = fopen("./main.cp.c", "rb");
        if (!file) {
                printf("Failed to open file\n");
                return 1;
        }
        fseek(file, 0, SEEK_END);
        long file_size = ftell(file);
        fseek(file, 0, SEEK_SET);
        char *code = malloc(file_size + 1);
        fread(code, 1, file_size, file);
        code[file_size] = '\0';
        fclose(file);

        int token_count;

        Token *tokens = tokenize_all(code, &token_count);
        for (int i = 0; i < token_count; i++) {
                printf("%s\n", tokens[i].text);
        }
        free(tokens);
        free(code);
        return 0;
}
