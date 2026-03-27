#include <math.h>
#include <stdio.h>

//=== TOKEN PART ===//
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
        char t[128];
} T;

int a(char c) { return strchr("[]{}()|,+-*/&^%~?:;", c) != NULL; }
int is(int c) { return isspace(c); }
int b(char c) { return is(c) || a(c); }

void s(char *c, int *p) {
        if (c[*p] == '/' && c[*p + 1] == '/') {
                // 单行注释，跳过直到行尾
                while (c[*p] != '\n' && c[*p] != '\0') {
                        (*p)++;
                }
        } else if (c[*p] == '/' && c[*p + 1] == '*') {
                // 多行注释
                (*p) += 2;
                while (c[*p] != '\0') {
                        if (c[*p] == '*' && c[*p + 1] == '/') {
                                (*p) += 2;
                                break;
                        }
                        (*p)++;
                }
        }
}

void ss(char *c, int *p) {
        char q = c[*p];
        (*p)++;

        while (c[*p] != '\0') {
                if (c[*p] == '\\') {
                        (*p) += 2; // 跳过转义字符
                        continue;
                }
                if (c[*p] == q) {
                        (*p)++;
                        break;
                }
                (*p)++;
        }
}

void sw(char *c, int *p) {
        while (c[*p] && is(c[*p])) {
                (*p)++;
        }
}

void ct(T *d, char *s, int t, _Bool n) {
        if (t >= 128) {
                t = 128 - 1;
        }
        memcpy(d->t, s, t);
        if (n) {
                if (is(s[t]) && !a(s[t + 1])) {
                        d->t[t] = ' ';
                        t++;
                }
        }
        d->t[t] = '\0';
}

// 获取所有token，返回token数组和数量
T *ta(char *c, int *tc) {
        T *ts = malloc(sizeof(T) * 10000);
        if (!ts)
                return NULL;

        int p = 0;
        *tc = 0;
        int l = strlen(c);

        while (p < l) {
                sw(c, &p);
                if (p >= l)
                        break;
                // 处理字符串
                if (c[p] == '"' || c[p] == '\'') {
                        int start = p;
                        ss(c, &p);
                        int l = p - start;
                        ct(&ts[*tc], c + start, l, 0);
                        (*tc)++;
                        continue;
                }

                // 跳过注释
                if (c[p] == '/' && (c[p + 1] == '/' || c[p + 1] == '*')) {
                        s(c, &p);
                        continue;
                }

                // 预处理指令
                if (c[p] == '#') {
                        int start = p;
                        while (p < l && c[p] != '\n')
                                p++;
                        ct(&ts[*tc], c + start, p - start - 1, 0);
                        (*tc)++;
                        continue;
                }

                // 比较运算符作为一个token
                if (c[p] == '>' || c[p] == '<' || c[p] == '=' || c[p] == '!') {
                        int start = p;
                        p++;
                        if (c[p] == '=')
                                p++;
                        int l = p - start;
                        ct(&ts[*tc], c + start, l, 0);
                        (*tc)++;
                        continue;
                }

                // 自增自减处理 箭头运算符
                if (c[p] == '+' || c[p] == '-' || c[p] == '*') {
                        int start = p;
                        p++;
                        if (c[p] == '=' || c[p] == '-' || c[p] == '+' ||
                            c[p] == '>') {
                                p++;
                                int l = 2;
                                ct(&ts[*tc], c + start, l, 0);
                                (*tc)++;
                                continue;
                        } else {
                                int l = p - start;
                                ct(&ts[*tc], c + start, l, 0);
                                (*tc)++;
                                continue;
                        }
                }

                // 逻辑运算符处理
                if (c[p] == '!' || c[p] == '&' || c[p] == '|') {
                        int start = p;
                        p++;
                        if (c[p] == '=' || c[p] == '&' || c[p] == '|')
                                p++;
                        int l = p - start;
                        ct(&ts[*tc], c + start, l, 0);
                        (*tc)++;
                        continue;
                }

                // 处理字符常量
                if (c[p] == '\'') {
                        int start = p;
                        ss(c, &p);
                        int l = p - start;
                        ct(&ts[*tc], c + start, l, 0);
                        (*tc)++;
                        continue;
                }

                // 处理单字符token
                if (a(c[p])) {
                        ts[*tc].t[0] = c[p];
                        ts[*tc].t[1] = '\0';
                        (*tc)++;
                        p++;
                        continue;
                }

                // 处理标识符、数字等
                if (!b(c[p])) {
                        int start = p;
                        while (p < l && !b(c[p])) {
                                p++;
                        }
                        int tl = p - start;
                        ct(&ts[*tc], c + start, tl, 1);

                        (*tc)++;
                        continue;
                }

                // 其他字符（理论上不应该到这里）
                p++;
        }

        return ts;
}

// ====GAME PART==== //
int f[3][3] = {0};

char xo(int i) { return "EXO"[i]; }

void r() {
        for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                        printf("%c ", xo(f[i][j]));
                }
                printf("\n");
        }
}

_Bool cw() {
        for (int i = 0; i < 3; i++) {
                if (f[i][0] == f[i][1] && f[i][1] == f[i][2] && f[i][0] != 0) {
                        return 1;
                }
                if (f[0][i] == f[1][i] && f[1][i] == f[2][i] && f[0][i] != 0) {
                        return 1;
                }
        }
        if (f[0][0] == f[1][1] && f[1][1] == f[2][2] && f[0][0] != 0) {
                return 1;
        }
        if (f[0][2] == f[1][1] && f[1][1] == f[2][0] && f[0][2] != 0) {
                return 1;
        }
        return 0;
}

void set(int i, int p) {
        if (p) {
                f[i / 3][i % 3] = 1;
        } else {
                f[i / 3][i % 3] = 2;
        }
}

// === DISPLAY PART ===

void dF(int b[][37]) {
        for (int i = 0; i < 37; i += 12) {
                for (int j = 0; j < 37; j++) {
                        b[i][j] = 1;

                        b[j][i] = 1;
                }
        }
}

void dG(int b[][37], int graph[][9], int line, int col) {
        int x = line * 12 + 2;
        int y = col * 12 + 2;
        for (int i = 0; i < 9; i++) {
                for (int j = 0; j < 9; j++) {
                        b[x + i][y + j] = graph[i][j];
                }
        }
}

const double WIDTH = 0.25;
const double HEIGHT = WIDTH * 2;

void d(T *tokens, int token_count) {

        int x[9][9] = {
            {0, 1, 0, 0, 0, 0, 0, 1, 0}, {1, 1, 1, 0, 0, 0, 1, 1, 1},
            {0, 1, 1, 1, 0, 1, 1, 1, 0}, {0, 0, 1, 1, 1, 1, 1, 0, 0},
            {0, 0, 0, 1, 1, 1, 0, 0, 0}, {0, 0, 1, 1, 1, 1, 1, 0, 0},
            {0, 1, 1, 1, 0, 1, 1, 1, 0}, {1, 1, 1, 0, 0, 0, 1, 1, 1},
            {0, 1, 0, 0, 0, 0, 0, 1, 0},
        };
        int o[9][9] = {
            {0, 0, 1, 1, 1, 1, 1, 0, 0}, {0, 1, 1, 0, 0, 0, 1, 1, 0},
            {1, 1, 1, 0, 0, 0, 1, 1, 1}, {1, 1, 0, 0, 0, 0, 0, 1, 1},
            {1, 1, 0, 0, 0, 0, 0, 1, 1}, {1, 1, 0, 0, 0, 0, 0, 1, 1},
            {1, 1, 1, 0, 0, 0, 1, 1, 1}, {0, 1, 1, 1, 1, 1, 1, 1, 0},
            {0, 0, 1, 1, 1, 1, 1, 0, 0},
        };
        int b[37][37] = {0};

        dF(b);
        dG(b, x, 0, 0);
        dG(b, o, 0, 1);
        dG(b, x, 2, 2);

        double current_x = (double)WIDTH / 2;
        double current_y = (double)HEIGHT / 2;
        FILE *target_file = fopen("main.target.c", "w");
        if (target_file == NULL) {
                printf("文件打开失败！\n");
                return;
        }
        for (int i = 0; i < token_count;) {
                if (tokens[i].t[0] == '#') {
                        fprintf(target_file, "%s\n", tokens[i].t);
                        i++;
                        continue;
                }
                if (b[(int)current_y][(int)current_x]) {
                        fprintf(target_file, "%s", tokens[i].t);
                        current_x += strlen(tokens[i].t) * WIDTH;
                        i++;
                } else {
                        fprintf(target_file, " ");
                        current_x += WIDTH;
                }
                if (current_x >= 37) {
                        fprintf(target_file, "\n");
                        current_x = (double)WIDTH / 2;
                        current_y += HEIGHT;
                }
                if (current_y >= 37) {
                        for (int j = 0; j < token_count - i; j++) {
                                fprintf(target_file, "%s", tokens[i + j].t);
                        }
                        break;
                }
        }
        fclose(target_file);
}

// === MAIN PART ===

// int player = 1;
// int main() {
//   int input;

// start:
//   render();

//   scanf_s("%d", &input);
//   if (input < 1 || input > 9 || f_buffer[input / 3][input % 3] != 0) {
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
        FILE *file;
        errno_t err = fopen_s(&file, "./main.cp.c", "rb");
        if (err != 0) {
                printf("Failed to open file\n");
                return 1;
        }
        fseek(file, 0, SEEK_END);
        long file_size = ftell(file);
        fseek(file, 0, SEEK_SET);
        char *c = malloc(file_size + 1);
        fread(c, 1, file_size, file);
        c[file_size] = '\0';
        fclose(file);

        int tc;

        T *tokens = ta(c, &tc);
        for (int i = 0; i < tc; i++) {
                printf("%s\n", tokens[i].t);
        }
        d(tokens, tc);
        free(tokens);
        free(c);
        return 0;
}
