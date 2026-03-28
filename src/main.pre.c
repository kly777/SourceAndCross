//=== TOKEN PART ===//

typedef struct _iobuf FILE;
void free(void *);
int printf(char *f, ...);
int fprintf(FILE *s,  char *f, ...);
void *memcpy(void *d, const void *r, int s);
int isspace(int c);
char *strchr(const char *s, int v);
typedef struct {
        char t[128];
} T;

void *malloc(int _Size);
unsigned long long strlen(const char *_Str);
typedef int __size_t;
FILE *fopen(const char *_FileName, const char *_Mode);
int fseek(FILE *stream, long offset, int whence);
int fclose(FILE *stream);
int ftell(FILE *stream);
extern __size_t fread(void *, __size_t, __size_t, FILE *);
extern int scanf(const char *restrict _Nonnull, ...);

// 0 表示空位，1 表示玩家 x，2 表示玩家 o
int board[9] = {0};
int player = 1;

int main() {
        /////
        FILE *source = fopen(__FILE__, "r+b");
        fseek(source, 0, 2);
        long file_size = ftell(source);
        fseek(source, 0, 0);
        char *c = malloc(file_size + 1);
        fread(c, 1, file_size, source);
        c[file_size] = '\0';
        fclose(source);

        ////// 内联 tokenize 函数
        T *tokens = malloc(sizeof(T) * 20000);
        int token_count = 0;
        if (tokens) {
                int pos = 0;
                int len = strlen(c);

                while (pos < len) {
                        // skip_whitespace 内联
                        while (c[pos] && isspace(c[pos])) {
                                pos++;
                        }
                        if (pos >= len)
                                break;
                        // 处理字符串
                        if (c[pos] == '"') {
                                int start = pos;
                                // skip_string 内联
                                char q = c[pos];
                                pos++;
                                while (c[pos] != '\0') {
                                        if (c[pos] == '\\') {
                                                pos += 2;
                                                continue;
                                        }
                                        if (c[pos] == q) {
                                                pos++;
                                                break;
                                        }
                                        pos++;
                                }
                                int l = pos - start;
                                // copy_token 内联
                                if (l >= 128) l = 127;
                                memcpy(tokens[token_count].t, c + start, l);
                                tokens[token_count].t[l] = '\0';
                                token_count++;
                                continue;
                        }

                        // 跳过注释 内联
                        if (c[pos] == '/' && (c[pos + 1] == '/' || c[pos + 1] == '*')) {
                                if (c[pos] == '/' && c[pos + 1] == '/') {
                                        while (c[pos] != '\n' && c[pos] != '\0') {
                                                pos++;
                                        }
                                } else if (c[pos] == '/' && c[pos + 1] == '*') {
                                        pos += 2;
                                        while (c[pos] != '\0') {
                                                if (c[pos] == '*' && c[pos + 1] == '/') {
                                                        pos += 2;
                                                        break;
                                                }
                                                pos++;
                                        }
                                }
                                continue;
                        }

                        // 预处理指令
                        if (c[pos] == '#') {
                                int start = pos;
                                while (pos < len && c[pos] != '\n')
                                        pos++;
                                int l = pos - start - 1;
                                if (l >= 128) l = 127;
                                memcpy(tokens[token_count].t, c + start, l);
                                tokens[token_count].t[l] = '\0';
                                token_count++;
                                continue;
                        }

                        // 比较运算符作为一个token
                        if (c[pos] == '>' || c[pos] == '<' || c[pos] == '=' || c[pos] == '!') {
                                int start = pos;
                                pos++;
                                if (c[pos] == '=')
                                        pos++;
                                int l = pos - start;
                                if (l >= 128) l = 127;
                                memcpy(tokens[token_count].t, c + start, l);
                                tokens[token_count].t[l] = '\0';
                                token_count++;
                                continue;
                        }

                        // 自增自减处理 箭头运算符
                        if (c[pos] == '+' || c[pos] == '-' || c[pos] == '*') {
                                int start = pos;
                                pos++;
                                if (c[pos] == '=' || c[pos] == '-' || c[pos] == '+' || c[pos] == '>') {
                                        pos++;
                                        int l = 2;
                                        memcpy(tokens[token_count].t, c + start, l);
                                        tokens[token_count].t[l] = '\0';
                                        token_count++;
                                        continue;
                                } else {
                                        int l = pos - start;
                                        if (l >= 128) l = 127;
                                        memcpy(tokens[token_count].t, c + start, l);
                                        tokens[token_count].t[l] = '\0';
                                        token_count++;
                                        continue;
                                }
                        }

                        // 逻辑运算符处理
                        if (c[pos] == '!' || c[pos] == '&' || c[pos] == '|') {
                                int start = pos;
                                pos++;
                                if (c[pos] == '=' || c[pos] == '&' || c[pos] == '|')
                                        pos++;
                                int l = pos - start;
                                if (l >= 128) l = 127;
                                memcpy(tokens[token_count].t, c + start, l);
                                tokens[token_count].t[l] = '\0';
                                token_count++;
                                continue;
                        }

                        // 处理字符常量
                        if (c[pos] == '\'') {
                                int start = pos;
                                // skip_string 内联
                                char q = c[pos];
                                pos++;
                                while (c[pos] != '\0') {
                                        if (c[pos] == '\\') {
                                                pos += 2;
                                                continue;
                                        }
                                        if (c[pos] == q) {
                                                pos++;
                                                break;
                                        }
                                        pos++;
                                }
                                int l = pos - start;
                                if (l >= 128) l = 127;
                                memcpy(tokens[token_count].t, c + start, l);
                                tokens[token_count].t[l] = '\0';
                                token_count++;
                                continue;
                        }

                        // 处理单字符token - is_sym 内联
                        char *sym_chars = "[]{}()|,+-*/&^%~?:;";
                        int is_sym = 0;
                        for (int si = 0; sym_chars[si]; si++) {
                                if (c[pos] == sym_chars[si]) {
                                        is_sym = 1;
                                        break;
                                }
                        }
                        if (is_sym) {
                                tokens[token_count].t[0] = c[pos];
                                tokens[token_count].t[1] = '\0';
                                token_count++;
                                pos++;
                                continue;
                        }

                        // 处理标识符、数字等 - is_delim 内联
                        int is_delim = isspace(c[pos]);
                        if (!is_delim) {
                                for (int si = 0; sym_chars[si]; si++) {
                                        if (c[pos] == sym_chars[si]) {
                                                is_delim = 1;
                                                break;
                                        }
                                }
                        }
                        if (!is_delim) {
                                int start = pos;
                                while (pos < len) {
                                        int delim_check = isspace(c[pos]);
                                        if (!delim_check) {
                                                for (int si = 0; sym_chars[si]; si++) {
                                                        if (c[pos] == sym_chars[si]) {
                                                                delim_check = 1;
                                                                break;
                                                        }
                                                }
                                        }
                                        if (delim_check) break;
                                        pos++;
                                }
                                int l = pos - start;
                                if (l >= 128) l = 127;
                                memcpy(tokens[token_count].t, c + start, l);
                                int add_space = 0;
                                if (l < 128) {
                                        if (isspace(c[start + l]) && l + 1 < 128) {
                                                int next_is_sym = 0;
                                                for (int si = 0; sym_chars[si]; si++) {
                                                        if (c[start + l + 1] == sym_chars[si]) {
                                                                next_is_sym = 1;
                                                                break;
                                                        }
                                                }
                                                if (!next_is_sym) {
                                                        tokens[token_count].t[l] = ' ';
                                                        l++;
                                                }
                                        }
                                }
                                tokens[token_count].t[l] = '\0';
                                token_count++;
                                continue;
                        }

                        pos++;
                }
        }
        free(c);

        /////
        FILE *output = fopen(__FILE__, "w");
        if (output == 0) {
                printf("Failed to open output file\n");
                free(tokens);
                return 1;
        }

        // 渲染代码并写入文件 - 内联 render_code
        const double WIDTH = 0.25;
        const double HEIGHT = WIDTH * 2;

        int x_shape[9][9] = {
            {0, 1, 0, 0, 0, 0, 0, 1, 0}, {1, 1, 1, 0, 0, 0, 1, 1, 1},
            {0, 1, 1, 1, 0, 1, 1, 1, 0}, {0, 0, 1, 1, 1, 1, 1, 0, 0},
            {0, 0, 0, 1, 1, 1, 0, 0, 0}, {0, 0, 1, 1, 1, 1, 1, 0, 0},
            {0, 1, 1, 1, 0, 1, 1, 1, 0}, {1, 1, 1, 0, 0, 0, 1, 1, 1},
            {0, 1, 0, 0, 0, 0, 0, 1, 0},
        };
        int o_shape[9][9] = {
            {0, 0, 1, 1, 1, 1, 1, 0, 0}, {0, 1, 1, 0, 0, 0, 1, 1, 0},
            {1, 1, 1, 0, 0, 0, 1, 1, 1}, {1, 1, 0, 0, 0, 0, 0, 1, 1},
            {1, 1, 0, 0, 0, 0, 0, 1, 1}, {1, 1, 0, 0, 0, 0, 0, 1, 1},
            {1, 1, 1, 0, 0, 0, 1, 1, 1}, {0, 1, 1, 1, 1, 1, 1, 1, 0},
            {0, 0, 1, 1, 1, 1, 1, 0, 0},
        };
        int canvas[37][37] = {0};

        // draw_frame 内联
        for (int i = 0; i < 37; i += 12) {
                for (int j = 0; j < 37; j++) {
                        canvas[i][j] = 1;
                        canvas[j][i] = 1;
                }
        }

        // draw_glyph 内联
        for (int i = 0; i < 9; i++) {
                if (board[i] == 1) {
                        int line = i / 3;
                        int col = i % 3;
                        int x = line * 12 + 2;
                        int y = col * 12 + 2;
                        for (int gi = 0; gi < 9; gi++) {
                                for (int gj = 0; gj < 9; gj++) {
                                        canvas[x + gi][y + gj] = x_shape[gi][gj];
                                }
                        }
                } else if (board[i] == 2) {
                        int line = i / 3;
                        int col = i % 3;
                        int x = line * 12 + 2;
                        int y = col * 12 + 2;
                        for (int gi = 0; gi < 9; gi++) {
                                for (int gj = 0; gj < 9; gj++) {
                                        canvas[x + gi][y + gj] = o_shape[gi][gj];
                                }
                        }
                }
        }

        double current_x = (double)WIDTH / 2;
        double current_y = (double)HEIGHT / 2;

        for (int i = 0; i < token_count;) {
                if (tokens[i].t[0] == '#') {
                        fprintf(output, "%s\n", tokens[i].t);
                        i++;
                        continue;
                }
                if (current_x >= 37) {
                        fprintf(output, "\n");
                        current_x = (double)WIDTH / 2;
                        current_y += HEIGHT;
                }
                if (current_y >= 37) {
                        for (int j = i; j < token_count; j++) {
                                fprintf(output, "%s", tokens[j].t);
                        }
                        break;
                }
                if (canvas[(int)current_y][(int)current_x]) {
                        fprintf(output, "%s", tokens[i].t);
                        current_x += strlen(tokens[i].t) * WIDTH;
                        i++;
                } else {
                        fprintf(output, " ");
                        current_x += WIDTH;
                }
        }
        fclose(output);

        // 检查游戏状态 - check_win 内联
        int win_status = 0;
        for (int i = 0; i < 3; i++) {
                if (board[i * 3] == board[i * 3 + 1] &&
                    board[i * 3 + 1] == board[i * 3 + 2] && board[i * 3] != 0) {
                        win_status = 1;
                        break;
                }
                if (board[i] == board[i + 3] && board[i + 3] == board[i + 6] &&
                    board[i] != 0) {
                        win_status = 1;
                        break;
                }
        }
        if (win_status != 1) {
                if (board[0] == board[4] && board[4] == board[8] && board[0] != 0) {
                        win_status = 1;
                }
                if (board[2] == board[4] && board[4] == board[6] && board[2] != 0) {
                        win_status = 1;
                }
        }
        if (win_status != 1) {
                int all_full = 1;
                for (int i = 0; i < 9; i++) {
                        if (board[i] == 0) {
                                all_full = 0;
                                break;
                        }
                }
                if (all_full) win_status = -1;
        }

        switch (win_status) {
        case 1:
                printf("Player %c wins!\n", "OX"[!player]);
                free(tokens);
                return 0;
        case -1:
                printf("Draw!\n");
                free(tokens);
                return 0;
        case 0:
                break;
        }

        int input;
        printf("Input: ");
        scanf("%d", &input);
        if (input < 1 || input > 9 || board[input - 1] != 0) {
                printf("Invalid move\n");
                free(tokens);
                main();
                return 0;
        }
        // place_piece 内联
        if (player) {
                board[input - 1] = 1;
        } else {
                board[input - 1] = 2;
        }

        player = !player;
        free(tokens);
        main();
        return 0;
}
