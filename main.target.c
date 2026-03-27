#include <math.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#define MAX_TOKEN_LEN 128
typedef struct {char text [MAX_TOKEN_LEN ]; }Token; static _Bool is_single_char (char c ){static const char single_chars []="[]{}()|,+-*/&^%~?:"; return 
strchr (single_chars ,c )!=NULL; }static inline _Bool is_delimiter (char c ){return isspace (c )||is_single_char (c ); }void skip_comment (const char 
*code                                           ,int                                            *pos                                            ){if 
(code                                           [*pos                                           ]=='/'                                          &&code 
[*pos       +1 ]                    =='/'       ){while         (code [*pos ]!='\n'&&           code                                            [*pos 
]!='\0'     ){(*                    pos         )++;            }}else if (code [*pos           ]=='/'                                          &&code 
[*pos   +1 ]=='*'){(            *pos )+=2; while (code      [*pos ]!=           '\0'){if        (code                                           [*pos 
]=='*'  &&code [*pos            +1 ]=='/'){(    *pos        )+=2; break;        }(*pos )        ++;                                             }}}void 
skip_string (const char     *code ,int *        pos     ){char quote            =code [*pos     ]; (                                            *pos 
)++;        while (code     [*pos ]!='\0'       ){if    (code [*pos             ]=='\\'){(*pos  )+=2;                                           continue; 
}if     (code   [*pos ]==quote ){(*pos  )++;    break;  }(*pos )                    ++; }}static void                                           skip_whitespace 
(const  char    *code ,int *pos ){while (code   [*pos   ]&&isspace                  (code [*    pos                                             ])){
(*pos           )++; }}static       void        copy_token (Token                   *dest ,const char                                           *src 
,int            token_len ,_Bool    need_blank  ){if    (token_len                  >=MAX_TOKEN_LEN                                             ){token_len 
=MAX_TOKEN_LEN  -1; }memcpy (dest ->    text    ,src    ,token_len                  ); if (need_blank                                           ){dest 
->text  [token_len ]=' '; token_len     ++;     }dest   ->text [                    token_len   ]='\0'                                          ; }Token 
*tokenize_all (const        char *code ,        int     *token_count            ){Token *tokens =malloc                                         (sizeof 
(Token      )*10000         ); if (!tokens      )return NULL; int pos           =0; *token_count =0;                                            int 
len     =strlen (code           ); while (pos   <len        ){skip_whitespace (code ,&pos       ); if                                           (pos 
>=len   )break; if (            code [pos ]==   '"'||       code [pos ]=='\''){int start        =pos;                                           skip_string 
(code       ,&pos                   ); int      token_len       =pos -start; copy_token         (&tokens                                        [*token_count 
],code      +start                  ,token_len  ,0 )            ; (*token_count )++;            continue;                                       }if 
(code                                           [pos                                            ]=='/'                                          &&(code 
[pos                                            +1 ]                                            =='/'                                           ||code 
[pos +1 ]=='*')){skip_comment (code ,&pos ); continue; }if (code [pos ]=='#'){int start =pos; while (pos <len &&code [pos ]!='\n')pos ++; copy_token 
(&tokens [*token_count ],code +start ,pos -start -1 ,0 ); (*token_count )++; continue; }if (code [pos ]=='>'||code [pos ]=='<'||code [pos ]=='='||code 
[pos                                            ]=='!'                                          ){int                                           start 
=pos;                                           pos                                             ++;                                             if (
code                                            [pos                                            ]=='='                                          )pos 
++;                                             int                                             token_len                                       =pos 
-start;                                         copy_token                                      (&tokens                                        [*token_count 
],code                                          +start                                          ,token_len                                      ,0 )
; (*                                            token_count                                     )++;                                            continue; 
}if                                             (code                                           [pos                                            ]=='+'
||code                                          [pos                                            ]=='-'                                          ||code 
[pos                                            ]=='*'                                          ){int                                           start 
=pos;                                           pos                                             ++;                                             if (
code                                            [pos                                            ]=='='                                          ||code 
[pos                                            ]=='-'                                          ||code                                          [pos 
]=='+'                                          ||code                                          [pos                                            ]=='>'
){pos                                           ++;                                             int                                             token_len 
=2;                                             copy_token                                      (&tokens                                        [*token_count 
],code                                          +start                                          ,token_len                                      ,0 )
; (*                                            token_count                                     )++;                                            continue; 
}else                                           {int                                            token_len                                       =pos 
-start;                                         copy_token                                      (&tokens                                        [*token_count 
],code                                          +start                                          ,token_len                                      ,0 )
; (*                                            token_count                                     )++;                                            continue; 
}}if (code [pos ]=='!'||code [pos ]=='&'||code [pos ]=='|'){int start =pos; pos ++; if (code [pos ]=='='||code [pos ]=='&'||code [pos ]=='|')pos ++; 
int token_len =pos -start; copy_token (&tokens [*token_count ],code +start ,token_len ,0 ); (*token_count )++; continue; }if (code [pos ]=='\''){int 
start                                           =pos;                                           skip_string                                     (code 
,&pos                                           ); int                                          token_len                                       =pos 
-start;                                         copy_token                                      (&tokens                                        [*token_count 
],code                                          +start                                          ,token_len                                      ,0 )
; (*                                            token_count                                     )++;                                            continue; 
}if                                             (is_single_char                                 (code                                           [pos 
])){                                            tokens                                          [*token_count                                   ].text 
[0 ]                                            =code                                           [pos                                            ]; tokens 
[*token_count                                   ].text                                          [1 ]                                            ='\0'
; (*                                            token_count                                     )++;                                            pos 
++;                                             continue;                                       }if                                             (!is_delimiter 
(code                                           [pos                                            ])){                                            int 
start                                           =pos;                                           while                                           (pos 
<len                                            &&!is_delimiter                                 (code                                           [pos 
])){                                            pos                                             ++;                                             }int 
token_len                                       =pos                                            -start;                                         copy_token 
(&tokens                                        [*token_count                                   ],code                                          +start 
,token_len                                      ,1 )                                            ; (*                                            token_count 
)++;                                            continue;                                       }pos                                            ++; 
}return                                         tokens;                                         }int                                            front 
[3 ]                                            [3 ]                                            ={0                                             }; int 
back                                            [3 ]                                            [3 ]                                            ={0 
}; char x_or_o (int i ){return "EXO"[i ]; }void render (){for (int i =0; i <3; i ++){for (int j =0; j <3; j ++){printf ("%c ",x_or_o (front [i ][j ]
)); }printf ("\n"); }}_Bool check_win (){for (int i =0; i <3; i ++){if (front [i ][0 ]==front [i ][1 ]&&front [i ][1 ]==front [i ][2 ]&&front [i ][0 
]!=0 ){return 1; }if (front [0 ][i ]==front [1 ][i ]&&front [1 ][i ]==front [2 ][i ]&&front [0 ][i ]!=0 ){return 1; }}if (front [0 ][0 ]==front [1 ][1 ]&&front [1 ][1 ]==front [2 ][2 ]&&front [0 ][0 ]!=0 ){return 1; }if (front [0 ][2 ]==front [1 ][1 ]&&front [1 ][1 ]==front [2 ][0 ]&&front [0 ][2 ]!=0 ){return 1; }return 0; }void set (int input ,int player ){if (player ){front [input /3 ][input %3 ]=1; }else {front [input /3 ][input %3 ]=2; }}void drawFrame (_Bool board [][37 ]){for (int i =0; i <37; i +=12 ){for (int j =0; j <37; j ++){board [i ][j ]=1; board [j ][i ]=1; }}}void drawGraph (_Bool board [][37 ],_Bool graph [][9 ],int line ,int col ){int startX =line *12 +2; int startY =col *12 +2; for (int i =0; i <9; i ++){for (int j =0; j <9; j ++){board [startX +i ][startY +j ]=graph [i ][j ]; }}}const double WIDTH =0.25; const double HEIGHT =WIDTH *2; void display (Token *tokens ,int token_count ){_Bool cross [9 ][9 ]={{0 ,1 ,0 ,0 ,0 ,0 ,0 ,1 ,0 },{1 ,1 ,1 ,0 ,0 ,0 ,1 ,1 ,1 },{0 ,1 ,1 ,1 ,0 ,1 ,1 ,1 ,0 },{1 ,0 ,1 ,1 ,1 ,1 ,1 ,0 ,1 },{0 ,0 ,1 ,1 ,1 ,0 ,0 ,1 ,0 },{1 ,0 ,1 ,1 ,1 ,1 ,1 ,0 ,1 },{0 ,1 ,1 ,0 ,0 ,1 ,1 ,1 ,0 },{1 ,1 ,1 ,0 ,0 ,0 ,1 ,1 ,1 },{0 ,1 ,0 ,0 ,0 ,0 ,0 ,1 ,0 },}; _Bool circle [9 ][9 ]={{0 ,0 ,1 ,1 ,1 ,1 ,1 ,0 ,0 },{0 ,1 ,1 ,0 ,0 ,0 ,1 ,1 ,0 },{1 ,1 ,1 ,0 ,0 ,0 ,1 ,1 ,1 },{1 ,1 ,0 ,0 ,0 ,0 ,0 ,1 ,1 },{1 ,1 ,0 ,0 ,0 ,0 ,0 ,1 ,1 },{1 ,1 ,0 ,0 ,0 ,0 ,0 ,1 ,1 },{1 ,1 ,1 ,0 ,0 ,0 ,1 ,1 ,1 },{0 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,0 },{0 ,0 ,1 ,1 ,1 ,1 ,1 ,0 ,0 },}; _Bool board [37 ][37 ]={0 }; drawFrame (board ); drawGraph (board ,cross ,0 ,0 ); drawGraph (board ,circle ,0 ,1 ); double current_x =(double )WIDTH /2; double current_y =(double )HEIGHT /2; FILE *target_file =fopen ("main.target.c","w"); if (target_file ==NULL ){printf ("文件打开失败！\n"); return; }for (int i =0; i <token_count; ){if (tokens [i ].text [0 ]=='#'){fprintf (target_file ,"%s\n",tokens [i ].text ); i ++; continue; }if (board [(int )current_y ][(int )current_x ]){fprintf (target_file ,"%s",tokens [i ].text ); current_x +=strlen (tokens [i ].text )*WIDTH; i ++; }else {fprintf (target_file ," "); current_x +=WIDTH; }if (current_x >=37 ){fprintf (target_file ,"\n"); current_x =(double )WIDTH /2; current_y +=HEIGHT; }if (current_y >=37 ){for (int j =0; j <token_count -i; j ++){fprintf (target_file ,"%s",tokens [i +j ].text ); }break; }}fclose (target_file ); }int main (){FILE *file; errno_t err =fopen_s (&file ,"./main.cp.c","rb"); if (err !=0 ){printf ("Failed to open file\n"); return 1; }fseek (file ,0 ,SEEK_END ); long file_size =ftell (file ); fseek (file ,0 ,SEEK_SET ); char *code =malloc (file_size +1 ); fread (code ,1 ,file_size ,file ); code [file_size ]='\0'; fclose (file ); int token_count; Token *tokens =tokenize_all (code ,&token_count ); for (int i =0; i <token_count; i ++){printf ("%s\n",tokens [i ].text ); }display (tokens ,token_count ); free (tokens ); free (code ); return 0; }