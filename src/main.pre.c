typedef struct _iobuf FILE;
void free(void *);
int printf(char *, ...);
int fprintf(FILE *, char *, ...);
void *memcpy(void *, void *, int);
void *M(void *t, void *s, int n) { memcpy(t, s, n); }
int isspace(int);
char *strchr(char *, int);
typedef struct {
        char t[128];
} T;

void *malloc(int);
int strlen(char *);
FILE *fopen(char *, char *);
int fseek(FILE *, long, int);
int fclose(FILE *);
int ftell(FILE *);
int fread(void *, int, int, FILE *);
int scanf(char *, ...);
void exit(int);

// 0 表示空位，1 表示玩家 x，2 表示玩家 o
int b[9] = {0};
int p = 1;

int main() {
        //
        FILE *s = fopen(__FILE__, "r+b");
        fseek(s, 0, 2);
        long l = ftell(s);
        fseek(s, 0, 0);
        char *c = malloc(l + 1);
        fread(c, 1, l, s);
        c[l] = '\0';
        fclose(s);

        // tokenize
        T *t = malloc(sizeof(T) * 20000);
        int a = 0;
        if (t) {
                int d = 0;
                int len = strlen(c);

                while (d < len) {
                L:
                        // skip_whitespace
                        while (c[d] && isspace(c[d])) {
                                d++;
                        }
                        if (d >= len)
                                break;
                        // 处理字符串
                        if (c[d] == '"') {
                                int start = d;
                                // skip_string
                                char q = c[d];
                                d++;
                                while (c[d] != '\0') {
                                P:
                                        if (c[d] == '\\') {
                                                d += 2;
                                                goto P;
                                        }
                                        if (c[d] == q) {
                                                d++;
                                                break;
                                        }
                                        d++;
                                }
                                int l = d - start;
                                // copy_token
                                if (l >= 128)
                                        l = 127;
                                M(t[a].t, c + start, l);
                                t[a].t[l] = '\0';
                                a++;
                                goto L;
                        }

                        // 跳过注释
                        if (c[d] == '/' &&
                            (c[d + 1] == '/' || c[d + 1] == '*')) {
                                if (c[d] == '/' && c[d + 1] == '/') {
                                        while (c[d] != '\n' && c[d] != '\0') {
                                                d++;
                                        }
                                } else if (c[d] == '/' && c[d + 1] == '*') {
                                        d += 2;
                                        while (c[d] != '\0') {
                                                if (c[d] == '*' &&
                                                    c[d + 1] == '/') {
                                                        d += 2;
                                                        break;
                                                }
                                                d++;
                                        }
                                }
                                goto L;
                        }

                        // 预处理指令
                        if (c[d] == '#') {
                                int start = d;
                                while (d < len && c[d] != '\n')
                                        d++;
                                int l = d - start - 1;
                                if (l >= 128)
                                        l = 127;
                                M(t[a].t, c + start, l);
                                t[a].t[l] = '\0';
                                a++;
                                goto L;
                        }

                        // 比较运算符作为一个token
                        if (c[d] == '>' || c[d] == '<' || c[d] == '=' ||
                            c[d] == '!') {
                                int start = d;
                                d++;
                                if (c[d] == '=')
                                        d++;
                                int l = d - start;
                                if (l >= 128)
                                        l = 127;
                                M(t[a].t, c + start, l);
                                t[a].t[l] = '\0';
                                a++;
                                goto L;
                        }

                        // 自增自减处理 箭头运算符
                        if (c[d] == '+' || c[d] == '-' || c[d] == '*') {
                                int start = d;
                                d++;
                                int l;
                                if (c[d] == '=' || c[d] == '-' || c[d] == '+' ||
                                    c[d] == '>') {
                                        d++;
                                        l = 2;
                                } else {
                                        l = d - start;
                                        if (l >= 128)
                                                l = 127;
                                }
                                M(t[a].t, c + start, l);
                                t[a].t[l] = '\0';
                                a++;
                                goto L;
                        }

                        // 逻辑运算符处理
                        if (c[d] == '!' || c[d] == '&' || c[d] == '|') {
                                int start = d;
                                d++;
                                if (c[d] == '=' || c[d] == '&' || c[d] == '|')
                                        d++;
                                int l = d - start;
                                if (l >= 128)
                                        l = 127;
                                M(t[a].t, c + start, l);
                                t[a].t[l] = '\0';
                                a++;
                                goto L;
                        }

                        // 处理字符常量
                        if (c[d] == '\'') {
                                int s = d;
                                // skip_string
                                char q = c[d];
                                d++;
                                while (c[d] != '\0') {
                                        if (c[d] == '\\') {
                                                d += 2;
                                                continue;
                                        }
                                        if (c[d] == q) {
                                                d++;
                                                break;
                                        }
                                        d++;
                                }
                                int l = d - s;
                                if (l >= 128)
                                        l = 127;
                                M(t[a].t, c + s, l);
                                t[a].t[l] = '\0';
                                a++;
                                goto L;
                        }

                        // 处理单字符token
                        char *Y = "[]{}()|,+-*/&^%~?:;";
                        int m = 0;
                        for (int si = 0; Y[si]; si++) {
                                if (c[d] == Y[si]) {
                                        m = 1;
                                        break;
                                }
                        }
                        if (m) {
                                t[a].t[0] = c[d];
                                t[a].t[1] = '\0';
                                a++;
                                d++;
                                goto L;
                        }

                        // 处理标识符、数字等
                        int D = isspace(c[d]);
                        if (!D) {
                                for (int si = 0; Y[si]; si++) {
                                        if (c[d] == Y[si]) {
                                                D = 1;
                                                break;
                                        }
                                }
                        }
                        if (!D) {
                                int S = d;
                                while (d < len) {
                                        int D = isspace(c[d]);
                                        if (!D) {
                                                for (int i = 0; Y[i]; i++) {
                                                        if (c[d] == Y[i]) {
                                                                D = 1;
                                                                break;
                                                        }
                                                }
                                        }
                                        if (D)
                                                break;
                                        d++;
                                }
                                int l = d - S;
                                if (l >= 128)
                                        l = 127;
                                M(t[a].t, c + S, l);
                                int A = 0;
                                if (l < 128) {
                                        if (isspace(c[S + l]) && l + 1 < 128) {
                                                int N = 0;
                                                for (int s = 0; Y[s]; s++) {
                                                        if (c[S + l + 1] ==
                                                            Y[s]) {
                                                                N = 1;
                                                                break;
                                                        }
                                                }
                                                if (!N) {
                                                        t[a].t[l] = ' ';
                                                        l++;
                                                }
                                        }
                                }
                                t[a].t[l] = '\0';
                                a++;
                                goto L;
                        }

                        d++;
                }
        }
        free(c);

        /////

        // 渲染代码并写入文件
        double W = 0.25;
        double H = W * 2;

        int X[9][9] = {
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
        int C[37][37] = {0};

        // draw_frame 内联
        for (int i = 0; i < 37; i += 12) {
                for (int j = 0; j < 37; j++) {
                        C[i][j] = 1;
                        C[j][i] = 1;
                }
        }

        // draw_glyph 内联
        for (int i = 0; i < 9; i++) {
                if (b[i] == 1) {
                        int l = i / 3;
                        int c = i % 3;
                        int x = l * 12 + 2;
                        int y = c * 12 + 2;
                        for (int i = 0; i < 9; i++) {
                                for (int j = 0; j < 9; j++) {
                                        C[x + i][y + j] = X[i][j];
                                }
                        }
                } else if (b[i] == 2) {
                        int l = i / 3;
                        int c = i % 3;
                        int x = l * 12 + 2;
                        int y = c * 12 + 2;
                        for (int i = 0; i < 9; i++) {
                                for (int j = 0; j < 9; j++) {
                                        C[x + i][y + j] = o[i][j];
                                }
                        }
                }
        }
        // TODO: 移动到orig中
        int B = 30;
r:
        double x = W / 2;
        double y = H / 2;

        FILE *O = fopen(__FILE__, "wb");
        for (int i = 0; i < a;) {

                if (t[i].t[0] == '#') {
                        fprintf(O, "%s\n", t[i].t);
                        i++;
                        continue;
                }
                if (x >= 37) {
                        fprintf(O, "\n");
                        x = W / 2;
                        y += H;
                }
                if (y >= 37) {
                        for (int j = i; j < a;)
                                fprintf(O, "%s", t[j++].t);
                        break;
                }
                if (C[(int)y][(int)x]) {
                        fprintf(O, "%s", t[i].t);
                        x += strlen(t[i++].t) * W;
                } else {
                        fprintf(O, " ");
                        x += W;
                }
                if (i % B <= 5) {
                        fprintf(O, " ");
                        x += W;
                }
        }
        if (y < 37 && B >= 6) {
                fclose(O);
                B--;
                goto r;
        }
        fclose(O);

        // 检查游戏状态
        // int w = 0;
        // for (int i = 0; i < 3; i++) {
        //         if (b[i * 3] == b[i * 3 + 1] &&
        //             b[i * 3 + 1] == b[i * 3 + 2] && b[i * 3] != 0) {
        //                 w = 1;
        //                 break;
        //         }
        //         if (b[i] == b[i + 3] && b[i + 3] == b[i + 6] &&
        //             b[i] != 0) {
        //                 w = 1;
        //                 break;
        //         }
        // }
        // if (w != 1) {
        //         if (b[0] == b[4] && b[4] == b[8] && b[0] != 0) {
        //                 w = 1;
        //         }
        //         if (b[2] == b[4] && b[4] == b[6] && b[2] != 0) {
        //                 w = 1;
        //         }
        // }
        // if (w != 1) {
        //         int a = 1;
        //         for (int i = 0; i < 9; i++) {
        //                 if (b[i] == 0) {
        //                         a = 0;
        //                         break;
        //                 }
        //         }
        //         if (a) w = -1;
        // }

        // 1 表示有玩家获胜，获胜者为当前的p , 0 游戏继续, -1 表示平局
        int w = ({
                int w = 0;
                for (int i = 0; i < 3; i++) {
                        if (b[i * 3] == b[i * 3 + 1] &&
                            b[i * 3 + 1] == b[i * 3 + 2] && b[i * 3])
                                w = 1;
                        if (b[i] == b[i + 3] && b[i + 3] == b[i + 6] && b[i])
                                w = 1;
                }
                if (!w) {
                        if (b[0] == b[4] && b[4] == b[8] && b[0])
                                w = 1;
                        if (b[2] == b[4] && b[4] == b[6] && b[2])
                                w = 1;
                }
                if (!w) {
                        int a = 1;
                        for (int i = 9; i--;)
                                a &= !!b[i];
                        if (a)
                                w = -1;
                }
                w;
        });

        // switch (w) {
        // case 1:
        //         printf("Player %c wins!\n", "OX"[!p]);
        //         free(t);
        //         return 0;
        // case -1:
        //         printf("Draw!\n");
        //         free(t);
        //         return 0;
        // case 0:
        //         break;
        // }

        w ? (printf("Player %c wins!\n", "OX"[!p]), free(t), exit(0))
          : (w == -1 ? (printf("Draw!\n"), free(t), exit(0)) : 0);
        int i;
        printf("Input: ");
        scanf("%d", &i);
        // if (input < 1 || input > 9 || b[input - 1] != 0) {
        //         printf("Invalid move\n");
        //         free(t);
        //         main();
        //         return 0;
        // }
        i < 1 || i > 9 || b[i - 1] ? printf("Invalid move\n"), main() : 0;
        // place_piece
        b[i - 1] = p ? 1 : 2;

        p = !p;
        free(t);
        main();
}
