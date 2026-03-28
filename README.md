# SourceAndCross

## 项目简介

SourceAndCross 是一个独特的井字棋实现，源代码文件就是游戏的 UI。

**构建**
```bash
make game
```

然后查看 main.c 如下。
```c
typedef  struct  _iobuf  FILE ; void free(void*);int printf(char*,...);int fprintf(FILE*,char*, ... ) ; void * memcpy(void*,void*,int);void*M(void*t
,void*s,int n ) { memcpy ( t ,s,n);}int isspace(int);char*strchr(char*,int);typedef struct { char  t [ 128 ];}T;void*malloc(int);int strlen(char*);FILE
*fopen                                          (char                                           * ,                                             char  
* )                                             ; int                                           fseek                                           (FILE
*,long                                          ,int        );int                   fclose      (FILE           *);int ftell (FILE *            ); int  
fread                                            ( void      * ,                    int,        int,            FILE *);int scanf (char         *,... 
);void                                          exit    (int);int  b            [ 9  ] = {0}    ;int        p =1;int            main (){        FILE 
*s =                                            fopen   (__FILE__,"r+b"         ); fseek  (     s  ,         0  ,2);            long l =        ftell 
(s);                                            fseek       (s,0,0);char    *c = malloc          ( l    + 1  );fread            (c,1 ,l,s);c    [l]=
'\0'                                            ;fclose     (s); T  * t      = malloc  (        sizeof  (T)*20000 );            int a =0 ;if    (t){
int                                             d =0            ;int  len  = strlen              ( c    );while(                    d <len )    {L:while 
(c[d                                            ]&&isspace      (c[d ]) ) { d  ++ ;             }if(    d >=len)                    break ;if   (c[d
]=='"'                                          ){int               start =d ;char              q  =     c  [ d                      ];d++;while (c[
d]!=                                            '\0'                ){P:if(c[d ]                =='\\'   ) { d +=                   2  ;goto    P;}if
(c[d                                            ]==q            ){d++;break ;}d++;}             int      l  = d                      - start    ;if(
l >=                                            128)            l =127 ;M(t [a].t,c+            start   ,l ) ; t                    [ a  ].t    [l]=
'\0'                                            ;a++        ;goto L;}if(    c[d]=='/'&&(         c      [ d  + 1  ]==           '/'||c[d+1]==   '*')
){if                                            (c[d        ]=='/'&&c  [     d  + 1  ] ==       '/')    {while (c[d]            !='\n'&&c[d]    !='\0'
){d++                                           ;} }     else  if  (             c  [d]=='/'    &&c[        d+1]=='*'){d+=2;while(c[d  ]         != 
'\0'                                             ) {     if(c[d]=='*'           &&c[d+1]=='/'   ){d+=       2;break; } d  ++ ; } }goto L        ;}if
(c[d                                            ]=='#'      ){int                   start       =d;while        (d <len  && c  [ d              ] !=
'\n'                                            )d++        ;int                    l =d        -start          -1;if(l >=128)l =127            ; M  
( t                                              [ a                                            ].t,                                            c+start
,l);                                            t[a]                                            .t[l                                            ]='\0'
;a++;goto  L  ; } if  ( c [d]=='>'||c[d]=='<'||c[d]=='='||c[d] == '!' ) { int  start =d;d ++;if (c[d]=='=')d++;int l =d -start  ; if  ( l  >= 128 )l 
=127;M(t[a].t ,c+start ,l);t[a] .t  [ l  ] = '\0';a++;goto L;}if(c[d]=='+'||c[d]=='-'|| c  [ d  ] == '*'){int start =d;d ++;int l;if (c[d]=='='||c[ 
d  ]                                             ==                                             '-'                                             || c
[d]==                                           '+'||                                           c[d]                                            =='>'
){d++           ;l =2;}else{ l  = d              - start    ;if(                    l >=        128)        l =127                  ;}M(        t[a]
.t,c            +start ,l  ) ; t  [             a  ]        .t[l                    ]='\0'      ;a++        ;goto                   L;}if       (c[d
]=='!'      ||c  [ d            ] == '&'         ||c    [d]=='|'){int           start =d;d++    ;if     (c[d ]=='='             || c  [ d  ]     =='&'
||c[        d]=='|')            d++;int         l =d    -start;if(l             >=128  ) l      = 127    ; M(t[a ].t            ,c+start,l);    t[a]
.t[l    ]='\0' ; a              ++ ; goto  L    ;}if        (c[d]=='\'')    {int s =d;char      q =c        [d] ; d  ++     ; while  (c[        d ]!=
'\0'    ){if(c[d]=='\\'         ){d+=2;continue ; }         if ( c [ d]==   q){d++;break        ;}d++       ;}int l =d-s    ;if ( l  >=         128  
) l      =127 ;M                    (t[a].t,    c+s,            l);t[a].t [l  ] = '\0'           ; a            ++;goto L;}char*Y ="[]{}()|,+-*/&^%~?:;"
;int    m =0;for                    (int si     =0;Y            [ si  ] ; si  ++){if            (c[d            ]==Y[si ]){m =1;break           ;}}if  
( m      ) { t [                    a].t [0]    =c[d                ];t[a].t[1]=                '\0'                ;a  ++ ; d                  ++ ; 
goto    L;}int D                    =isspace    (c[d                ]);if (!D){for              (int                si  = 0  ; Y                [ si 
];si    ++){if(c                    [d]==Y[si   ]){D            =1;break  ; } } } if            (!D)            {int S =d ;while(d <            len)
{int    D =isspace                  (c[d  ]     ) ;             if  ( !D){for(int i             =0 ;            Y[i];i++){if (c[d  ]             == 
Y  [     i  ]){D =1;            break;}}}if(    D)break     ;d++;}int l     = d  - S  ;         if          (l >=128 )l     =127;M(t[a].t       ,c+S
,l);    int  A  = 0              ; if  (l <128  ){if        (isspace (c[    S +l])&&l+1         <128        ){ int  N  =     0 ; for (int       s =0
;Y[s        ];s++){if (c[S +l+1  ] == Y         [ s     ]){N =1;break           ;}}if (!N){t    [a].t   [l] = ' ' ;             l  ++ ;}}}t[    a].t
[l]=        '\0';a++;goto L;}d++; } } free      ( c     );double W =            0.25;double     H =W    *2;int X[9][            9]={{ 0  , 1     , 0  
,0,0            ,0,0,1,0},{1,1,1,0,0            , 0          , 1                    , 1          ,1}        ,{0,                    1,1,        1,0,
1,1,            1,0},{ 0  , 0  , 1 ,            1,1,        1,1,                    0,0}        ,{0,        0,0,                    1,1,         1  
, 0                                              , 0                                            ,0},                                            {0,0
,1,1                                            ,1,1                                            ,1,0                                            ,0},
{ 0  , 1  , 1  ,1,0,1,1,1,0},{1,1,1,0,0 , 0  , 1  , 1  ,1},{0,1,0,0,0 ,0,0 ,1,0 },} ; int  o [ 9  ][9]={{0,0,1,1,1,1 ,1,0 ,0} , { 0  , 1 ,1,0,0,0,1,
1,0},{1,1,1,0, 0  , 0  , 1  ,1,1},{1,1,0,0 ,0,0,0 ,1,1} , { 1  , 1 ,0,0,0,0,0,1,1},{1,1,0,0, 0  , 0  , 0  ,1,1},{1 ,1,1,0,0 ,0,1,1,1 } , { 0 , 1  ,1
,1,1                                            ,1,1                                            ,1,0                                            },{0 
,0,1                                            ,1,                                             1 ,                                             1 , 
1 ,0        ,0},                    };int       C[37                                            ][37            ]={0};for (int i  =             0  ; 
i  <         37                     ;i+=        12){                                            for(            int j =0;j <37;j++){            C[i  
] [     j  ] = 1;C [            j][i]=1 ;}}for  (int                                            i =0        ;i <9; i            ++ ) { if       (b[i
]==1    ){int l =i /            3;int c =i%3    ;int                                            x  =         l * 12             + 2;int         y =c
*12         +2;for (int     i =0;i <9;i         ++)                                             { for    ( int  j  =            0;j <9;j ++)    {C[x
+i][        y+j]=X[ i  ]     [ j ] ;}}}else     if(b                                            [i ]    ==2 ){int l             =i/3;int c =     i % 
3 ;             int  x =l*12+2;int y            =c *                                            12+2    ;for (int                   i =0;i      < 9  
; i              ++ ){for(int j =0;j            <9;j                                            ++){    C[x +i][                    y + j ]     = o  
[i][                j];}}}}int B                =30;                                            r:double x =W/2;                     double      y  
= H                 / 2;FILE *O                 =fopen                                          (__FILE__,"wb");                    for(int     i =0
;i <            a;) { if ( t [ i].t[            0]==                                            '#')    {fprintf                    (O,"%s\n"   ,t[i
].t)            ;i++ ; continue ; }             if (                                            x >=    37){fprintf                 (O,"\n")    ;x =
W /2        ;y +=H;}if (     y  >= 37 )         {for                                            (int    j =i;j <a;)fprintf      (O,"%s",t[j     ++].t  
) ;         break ; } if    (C[(int)y][(        int)                                            x]){    fprintf (O,"%s"         ,t[ i ] .t )     ; x
+=strlen (t[i++].t )            *W;}else {fprintf(O,                                            " ")        ;x  += W  ; } if (i%B <=5){fprintf  (O," "
);x+=   W;}}if(y < 37           && B  >= 6 )    {fclose                                         (O);        B--;goto r;}fclose(O);int w         =({int  
w  =         0 ;                     for         (int                                           i =0            ;i <3;i++){if(b[i*3]            ==b[ 
i *         3 +                     1 ]&&       b[i*                                            3+1]            ==b[i*3+2]&&b[i*3 ]             ) w  
= 1                                             ;if(                                            b[i]                                            ==b[
i+3]                                            &&b[                                            i+3]                                            ==b[
i + 6 ] && b [i])w =1;}if(!w){if(b[0]==b[4 ] && b [ 4 ]==b[8]&&b[0])w =1;if(b[2]==b[ 4 ] && b [ 4]==b[6]&&b[2])w =1;}if(!w){int  a  = 1 ; for (int i 
=9;i--;)a&=!!b[i];if(a)w = - 1 ; } w ;});w?(printf("Player %c wins!\n","OX"[!p]),free(t),exit( 0 ) ) : ( w ==-1?(printf("Draw!\n"),free(t),exit(0)):
0);int i;printf("Input: ");scanf("%d",&i);i <1||i >9||b[i-1]?printf("Invalid move\n"),main():0;b[i-1]=p?1:2;p =!p;free(t);main();}
```

**运行**
```bash
./game.exe
```
