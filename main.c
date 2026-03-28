#include <limits.h>
#include <math.h>
typedef struct _iobuf FILE;extern void free(void*);inline int printf(const char*const _Format,...);inline int fprintf(FILE*const _Stream,const char*
const _Format,...);void*memcpy(void*_Dst,const void*_Src,size_t _Size);int isspace(int _C);char*strchr(const char*_Str,int _Val);typedef struct{char 
t[128                                           ];}Token                                        ;int                                            is_sym 
(char                                           c){return                                       strchr                                          ("[]{}()|,+-*/&^%~?:;"
,c)!=                                           0;}int                                          is_space                                        (int 
c){return                                       isspace                                         (c )                                            ;}int 
is_delim                                        (char                                           c){return                                       is_space 
(c)||                                           is_sym                                          (c);                                            }void 
skip_comment                                    (char                                           *c,int                                          *p){
if(c                                            [*p]                                            =='/'                                           &&c[
*p+1                                            ]=='/'                                          ){while                                         (c[*
p]!=                                            '\n'                                            &&c[                                            *p]!=
'\0'                                            ){(*                                            p)++                                            ;}}else 
if(c                                            [*p]                                            =='/'                                           &&c[
*p+1                                            ]=='*'                                          ){(*                                            p)+=
2;while                                         (c [                                            *p]!=                                           '\0'
){if                                            (c[*                                            p]==                                            '*'&&
c[*p                                            +1]==                                           '/')                                            {(*p
)+=2                                            ;break                                          ;}(*                                            p)++
;}}}                                            void                                            skip_string                                     (char 
*c,int                                          *p){                                            char                                            q =c
[*p]                                            ;(*p                                            )++;                                            while
(c[*                                            p ]!=                                           '\0'                                            ){if
(c[*                                            p ]==                                           '\\'                                            ){(*
p)+=2;continue;}if(c[*p ]==q ){(*p)++;break ;}(*p)++;}}void skip_whitespace(char*c ,int*p){while (c[*p]&&is_space(c[*p])){(*p)++;}}void copy_token (
Token *d,char*s,int t,_Bool add_space ){if (t >=128){t =128-1;}memcpy (d->t,s,t);if(add_space ){if(is_space(s[t])&&!is_sym (s[t+1])){d ->t[t]=' ';t 
++;}                                            }d->                                            t[t]                                            ='\0'
;}void                                          *malloc                                         (size_t                                         _Size
);unsigned                                      long                                            long                                            strlen 
(const                                          char                                            *_Str                                           );Token
*tokenize                                       (char                                           *c,int                                          *token_count
){Token                                         *tokens                                         =malloc                                         (sizeof
(Token                                          )*20000                                         );if                                            (!tokens
)return                                         0;int                                           pos                                             =0;*
token_count                                     =0;int                                          len                                             =strlen 
(c);                                            while                                           (pos                                            <len
){skip_whitespace                               (c,&                                            pos)                                            ;if(
pos                                             >=len                                           )break                                          ;if(
c [pos                                          ]=='"'                                          ){int                                           start 
=pos                                            ;skip_string                                    (c,&                                            pos)
;int                                            l =pos                                          -start                                          ;copy_token 
(&tokens                                        [*token_count                                   ],c+                                            start
,l ,                                            0);(                                            *token_count                                    )++;
continue                                        ;}if                                            (c[pos                                          ]=='/'
&&(c                                            [pos                                            +1]==                                           '/'||
c[pos                                           +1]==                                           '*')                                            ){skip_comment
(c,&                                            pos)                                            ;continue                                       ;}if
(c[pos                                          ]=='#'                                          ){int                                           start 
=pos;while(pos <len &&c[pos]!='\n')pos ++;copy_token (&tokens [*token_count],c+start,pos-start -1,0 );(*token_count )++;continue ;}if (c[pos ]=='>'||
c[pos]=='<'||c[pos]=='='||c[pos ]=='!'){int start =pos ;pos ++;if (c[pos ]=='=')pos++;int l =pos-start ;copy_token(&tokens [*token_count ],c+start ,
l,0                                             );(*                                            token_count                                     )++;
continue                                        ;}if                                            (c[pos                                          ]=='+'
||c[                                            pos]                                            =='-'                                           ||c[
pos]                                            =='*'                                           ){int                                           start 
=pos                                            ;pos                                            ++;if                                           (c[pos
]=='='                                          ||c[                                            pos]                                            =='-'
||c[                                            pos]                                            =='+'                                           ||c[
pos]                                            =='>'                                           ){pos                                           ++;int 
l =2                                            ;copy_token                                     (&tokens                                        [*token_count
],c+                                            start                                           ,l,0                                            );(*
token_count                                     )++;                                            continue                                        ;}else
{int                                            l =pos                                          -start                                          ;copy_token
(&tokens                                        [*token_count                                   ],c+                                            start
,l,0                                            );(*                                            token_count                                     )++;
continue                                        ;}}if                                           (c[pos                                          ]=='!'
||c[                                            pos]                                            =='&'                                           ||c[
pos]                                            =='|'                                           ){int                                           start 
=pos                                            ;pos                                            ++;if                                           (c[pos 
]=='='                                          ||c[                                            pos]                                            =='&'
||c[                                            pos]                                            =='|'                                           )pos 
++;int                                          l =pos                                          -start                                          ;copy_token 
(&tokens                                        [*token_count                                   ],c+                                            start 
,l,0 );(*token_count )++;continue ;}if (c[pos ]=='\''){int start =pos ;skip_string (c,&pos);int l =pos -start ;copy_token (&tokens [*token_count ],c
+start ,l,0 );(*token_count )++;continue ;}if (is_sym (c[pos ])){tokens [*token_count ].t[0]=c [pos ];tokens [*token_count ].t[1]='\0';(*token_count 
)++;pos++;continue ;}if (!is_delim (c[pos ])){int start =pos ;while (pos <len &&!is_delim (c[pos])){pos++;}int l =pos-start;copy_token(&tokens[*token_count],c+start,l,1);(*token_count)++;continue;}pos++;}return tokens;}int board [9]={0};int check_win(){for(int i =0;i <3;i++){if(board[i*3]==board[i*3+1]&&board[i*3+1]==board[i*3+2]&&board[i*3]!=0){return 1;}if(board [i]==board [i+3 ]&&board [i+3 ]==board [i+6 ]&&board [i]!=0){return 1;}}if(board [0]==board [4]&&board [4]==board [8]&&board [0]!=0){return 1;}if (board [2]==board [4]&&board [4]==board [6]&&board [2]!=0){return 1;}for (int i =0 ;i <9;i++){if (board [i]==0){return 0;}}return -1;}void place_piece (int board [],int i,int p){if (p){board [i]=1;}else {board [i]=2;}}void draw_frame (int b[][37]){for (int i =0 ;i <37;i +=12 ){for (int j =0 ;j <37;j ++){b[i][j]=1;b[j][i ]=1;}}}void draw_glyph (int canvas [][37 ],int graph[][9],int line,int col){int x =line*12+2;int y =col*12+2;for(int i =0;i <9;i++){for(int j =0;j <9;j++){canvas[x+i][y+j]=graph[i][j];}}}const double WIDTH =0.25;const double HEIGHT =WIDTH*2;void render_code(FILE*target_file,Token*tokens,int token_count,int board[]){int x_shape[9][9]={{0,1,0,0,0,0,0,1,0},{1,1,1,0,0,0,1,1,1},{0,1,1,1,0,1,1,1,0},{0,0,1,1,1,1,1,0,0},{0,0,0,1,1,1,0,0,0},{0,0,1,1,1,1,1,0,0},{0,1,1,1,0,1,1,1,0},{1,1,1,0,0,0,1,1,1},{0,1,0,0,0,0,0,1,0},};int o_shape[9][9]={{0,0,1,1,1,1,1,0,0},{0,1,1,0,0,0,1,1,0},{1,1,1,0,0,0,1,1,1},{1,1,0,0,0,0,0,1,1},{1,1,0,0,0,0,0,1,1},{1,1,0,0,0,0,0,1,1},{1,1,1,0,0,0,1,1,1},{0,1,1,1,1,1,1,1,0},{0,0,1,1,1,1,1,0,0},};int canvas[37][37]={0};draw_frame(canvas);for(int i =0;i <9;i++){if(board[i]==1){draw_glyph(canvas,x_shape,i/3,i%3);}else if(board[i]==2){draw_glyph(canvas,o_shape,i/3,i%3);}}double current_x =(double)WIDTH/2;double current_y =(double)HEIGHT/2;for(int i =0;i <token_count;){if(tokens[i].t[0]=='#'){fprintf(target_file,"%s\n",tokens[i].t);i++;continue;}if(current_x >=37){fprintf(target_file,"\n");current_x =(double)WIDTH/2;current_y+=HEIGHT;}if(current_y >=37){for(int j =i;j <token_count;j++){fprintf(target_file,"%s",tokens[j].t);}break;}if(canvas[(int)current_y][(int)current_x]){fprintf(target_file,"%s",tokens[i].t);current_x+=strlen(tokens[i].t)*WIDTH;i++;}else{fprintf(target_file," ");current_x+=WIDTH;}}}typedef int __size_t;FILE*fopen(const char*_FileName,const char*_Mode);int fseek(FILE*f,int offset,int whence);int fclose(FILE*f);int ftell(FILE*f);extern __size_t fread(void*,__size_t,__size_t,FILE*);extern int scanf(const char*restrict _Nonnull,...);int player =1;int main(){FILE*source =fopen(__FILE__,"r+b");fseek(source,0,2);long file_size =ftell(source);fseek(source,0,0);char*c =malloc(file_size+1);fread(c,1,file_size,source);c[file_size]='\0';fclose(source);int token_count;Token*tokens =tokenize(c,&token_count);free(c);FILE*output =fopen(__FILE__,"w");if(output ==0){printf("Failed to open output file\n");free(tokens);return 1;}render_code(output,tokens,token_count,board);fclose(output);switch(check_win()){case 1:printf("Player %c wins!\n","OX"[!player]);return 0;case-1:printf("Draw!\n");return 0;case 0:break;}int input;printf("Input: ");scanf("%d",&input);if(input <1||input >9||board[input-1]!=0){printf("Invalid move\n");main();}place_piece(board,input-1,player);player =!player;main();}