/* Snap Orchard. Nine hand-tuned branch puzzles. */
#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
#include <string.h>

#define LOGO_SNAP 45
#define LOGO_ORCHARD 69
#define APPLE 111
#define STRIPE 115
#define BUD 119
#define TWIG 123
#define WOOD 124
#define STEM 125
#define JAR 127
#define JAM 128
#define CLOUD 129
#define SUN 133
#define LEAF 137
#define HILL 139
#define FENCE 143
#define GRASS 145
#define FLOWER 147
#define SHINE 149
#define RULE 150
#define POINTER 0
#define SPLAT 1
#define STAR 2
#define MINI 3
#define CORNER 4
#define PETAL 5
#define GROW 6
#define BURST 7

static const uint8_t landscape[] = {
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  /*   0 */
    56,56,68,68,68,68,124,124,68,68,68,68,68,68,0,0,  /* A 1 */
    120,120,68,68,68,68,120,120,68,68,68,68,120,120,0,0,  /* B 2 */
    60,60,64,64,64,64,64,64,64,64,64,64,60,60,0,0,  /* C 3 */
    120,120,68,68,68,68,68,68,68,68,68,68,120,120,0,0,  /* D 4 */
    124,124,64,64,64,64,120,120,64,64,64,64,124,124,0,0,  /* E 5 */
    124,124,64,64,64,64,120,120,64,64,64,64,64,64,0,0,  /* F 6 */
    60,60,64,64,64,64,92,92,68,68,68,68,60,60,0,0,  /* G 7 */
    68,68,68,68,68,68,124,124,68,68,68,68,68,68,0,0,  /* H 8 */
    56,56,16,16,16,16,16,16,16,16,16,16,56,56,0,0,  /* I 9 */
    28,28,8,8,8,8,8,8,8,8,72,72,48,48,0,0,  /* J 10 */
    68,68,72,72,80,80,96,96,80,80,72,72,68,68,0,0,  /* K 11 */
    64,64,64,64,64,64,64,64,64,64,64,64,124,124,0,0,  /* L 12 */
    68,68,108,108,84,84,84,84,68,68,68,68,68,68,0,0,  /* M 13 */
    68,68,100,100,100,100,84,84,76,76,76,76,68,68,0,0,  /* N 14 */
    56,56,68,68,68,68,68,68,68,68,68,68,56,56,0,0,  /* O 15 */
    120,120,68,68,68,68,120,120,64,64,64,64,64,64,0,0,  /* P 16 */
    56,56,68,68,68,68,68,68,84,84,72,72,52,52,0,0,  /* Q 17 */
    120,120,68,68,68,68,120,120,80,80,72,72,68,68,0,0,  /* R 18 */
    60,60,64,64,64,64,56,56,4,4,4,4,120,120,0,0,  /* S 19 */
    124,124,16,16,16,16,16,16,16,16,16,16,16,16,0,0,  /* T 20 */
    68,68,68,68,68,68,68,68,68,68,68,68,56,56,0,0,  /* U 21 */
    68,68,68,68,68,68,68,68,68,68,40,40,16,16,0,0,  /* V 22 */
    68,68,68,68,68,68,84,84,84,84,108,108,68,68,0,0,  /* W 23 */
    68,68,68,68,40,40,16,16,40,40,68,68,68,68,0,0,  /* X 24 */
    68,68,68,68,40,40,16,16,16,16,16,16,16,16,0,0,  /* Y 25 */
    124,124,4,4,8,8,16,16,32,32,64,64,124,124,0,0,  /* Z 26 */
    56,56,68,68,76,76,84,84,100,100,68,68,56,56,0,0,  /* 0 27 */
    16,16,48,48,16,16,16,16,16,16,16,16,56,56,0,0,  /* 1 28 */
    56,56,68,68,4,4,8,8,16,16,32,32,124,124,0,0,  /* 2 29 */
    120,120,4,4,4,4,56,56,4,4,4,4,120,120,0,0,  /* 3 30 */
    8,8,24,24,40,40,72,72,124,124,8,8,8,8,0,0,  /* 4 31 */
    124,124,64,64,64,64,120,120,4,4,4,4,120,120,0,0,  /* 5 32 */
    56,56,64,64,64,64,120,120,68,68,68,68,56,56,0,0,  /* 6 33 */
    124,124,4,4,8,8,16,16,32,32,32,32,32,32,0,0,  /* 7 34 */
    56,56,68,68,68,68,56,56,68,68,68,68,56,56,0,0,  /* 8 35 */
    56,56,68,68,68,68,60,60,4,4,4,4,56,56,0,0,  /* 9 36 */
    4,4,4,4,8,8,16,16,32,32,64,64,64,64,0,0,  /* / 37 */
    16,16,16,16,16,16,16,16,16,16,0,0,16,16,0,0,  /* ! 38 */
    0,0,0,0,0,0,0,0,0,0,48,48,48,48,0,0,  /* . 39 */
    0,0,0,0,0,0,124,124,0,0,0,0,0,0,0,0,  /* - 40 */
    0,0,8,8,16,16,32,32,16,16,8,8,0,0,0,0,  /* < 41 */
    0,0,32,32,16,16,8,8,16,16,32,32,0,0,0,0,  /* > 42 */
    0,0,16,16,16,16,124,124,16,16,16,16,0,0,0,0,  /* + 43 */
    56,56,68,68,4,4,8,8,16,16,0,0,16,16,0,0,  /* ? 44 */
    0,0,15,15,8,15,8,15,120,127,71,127,71,127,71,127,  /* LOGO_SNAP 45 */
    0,0,254,254,2,254,2,254,2,254,254,254,254,254,254,254,  /* LOGO_SNAP 46 */
    0,0,0,0,124,124,68,124,68,124,71,127,65,127,65,127,  /* LOGO_SNAP 47 */
    0,0,0,0,30,30,18,30,18,30,18,30,18,30,18,30,  /* LOGO_SNAP 48 */
    0,0,15,15,8,15,8,15,120,127,71,127,71,127,71,127,  /* LOGO_SNAP 49 */
    0,0,248,248,8,248,8,248,14,254,242,254,242,254,242,254,  /* LOGO_SNAP 50 */
    0,0,0,0,127,127,64,127,64,127,64,127,71,127,71,127,  /* LOGO_SNAP 51 */
    0,0,0,0,248,248,8,248,8,248,14,254,242,254,242,254,  /* LOGO_SNAP 52 */
    68,124,71,127,120,127,127,120,127,127,15,15,15,15,0,0,  /* LOGO_SNAP 53 */
    0,0,248,248,8,248,254,14,242,254,254,242,254,242,30,18,  /* LOGO_SNAP 54 */
    65,127,65,127,65,127,126,71,127,70,127,71,127,71,127,71,  /* LOGO_SNAP 55 */
    18,30,18,30,242,254,62,242,254,50,206,242,254,194,254,194,  /* LOGO_SNAP 56 */
    68,124,71,127,64,127,127,64,127,71,127,71,127,71,124,68,  /* LOGO_SNAP 57 */
    18,30,242,254,2,254,254,2,254,242,254,242,254,242,30,18,  /* LOGO_SNAP 58 */
    71,127,68,124,71,127,120,71,127,64,127,71,127,71,127,71,  /* LOGO_SNAP 59 */
    242,254,18,30,242,254,14,254,254,14,254,254,248,248,248,248,  /* LOGO_SNAP 60 */
    127,127,64,127,127,64,127,64,127,127,127,127,127,127,0,0,  /* LOGO_SNAP 61 */
    254,242,14,254,254,14,254,14,248,248,248,248,248,248,0,0,  /* LOGO_SNAP 62 */
    124,68,124,68,124,68,124,68,124,124,124,124,124,124,0,0,  /* LOGO_SNAP 63 */
    126,66,126,66,126,114,126,114,126,126,30,30,30,30,0,0,  /* LOGO_SNAP 64 */
    124,68,124,68,124,68,124,68,124,124,124,124,124,124,0,0,  /* LOGO_SNAP 65 */
    30,18,30,18,30,18,30,18,30,30,30,30,30,30,0,0,  /* LOGO_SNAP 66 */
    124,68,124,68,124,68,124,68,124,124,124,124,124,124,0,0,  /* LOGO_SNAP 67 */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  /* LOGO_SNAP 68 */
    0,0,15,15,8,15,8,15,120,127,71,127,71,127,71,127,  /* LOGO_ORCHARD 69 */
    0,0,248,248,8,248,8,248,14,254,242,254,242,254,242,254,  /* LOGO_ORCHARD 70 */
    0,0,0,0,127,127,64,127,64,127,64,127,71,127,71,127,  /* LOGO_ORCHARD 71 */
    0,0,0,0,248,248,8,248,8,248,14,254,242,254,242,254,  /* LOGO_ORCHARD 72 */
    0,0,15,15,8,15,8,15,120,127,71,127,71,127,71,127,  /* LOGO_ORCHARD 73 */
    0,0,254,254,2,254,2,254,2,254,254,254,254,254,254,254,  /* LOGO_ORCHARD 74 */
    0,0,0,0,124,124,68,124,68,124,68,124,68,124,68,124,  /* LOGO_ORCHARD 75 */
    0,0,0,0,30,30,18,30,18,30,18,30,18,30,18,30,  /* LOGO_ORCHARD 76 */
    0,0,15,15,8,15,8,15,120,127,71,127,71,127,71,127,  /* LOGO_ORCHARD 77 */
    0,0,248,248,8,248,8,248,14,254,242,254,242,254,242,254,  /* LOGO_ORCHARD 78 */
    0,0,0,0,127,127,64,127,64,127,64,127,71,127,71,127,  /* LOGO_ORCHARD 79 */
    0,0,0,0,248,248,8,248,8,248,14,254,242,254,242,254,  /* LOGO_ORCHARD 80 */
    0,0,127,127,64,127,64,127,64,127,71,127,71,127,71,127,  /* LOGO_ORCHARD 81 */
    0,0,248,248,8,248,8,248,14,254,242,254,242,254,242,254,  /* LOGO_ORCHARD 82 */
    68,124,68,124,68,124,124,68,124,68,124,68,124,68,124,68,  /* LOGO_ORCHARD 83 */
    18,30,18,30,18,30,30,18,30,18,30,18,30,18,30,18,  /* LOGO_ORCHARD 84 */
    71,127,68,124,71,127,120,71,127,64,127,70,127,70,127,70,  /* LOGO_ORCHARD 85 */
    242,254,18,30,242,254,14,254,254,14,254,62,248,56,248,56,  /* LOGO_ORCHARD 86 */
    68,124,68,124,68,124,124,68,124,68,124,68,124,68,124,68,  /* LOGO_ORCHARD 87 */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  /* LOGO_ORCHARD 88 */
    68,124,68,124,71,127,120,71,127,64,127,71,127,71,127,71,  /* LOGO_ORCHARD 89 */
    18,30,18,30,242,254,14,242,254,2,254,242,254,242,254,242,  /* LOGO_ORCHARD 90 */
    68,124,71,127,64,127,127,64,127,71,127,71,127,71,124,68,  /* LOGO_ORCHARD 91 */
    18,30,242,254,2,254,254,2,254,242,254,242,254,242,30,18,  /* LOGO_ORCHARD 92 */
    71,127,68,124,71,127,120,71,127,64,127,70,127,70,127,70,  /* LOGO_ORCHARD 93 */
    242,254,18,30,242,254,14,254,254,14,254,62,248,56,248,56,  /* LOGO_ORCHARD 94 */
    68,124,68,124,68,124,124,68,124,68,124,68,124,68,124,68,  /* LOGO_ORCHARD 95 */
    18,30,18,30,18,30,30,18,30,18,30,18,30,18,30,18,  /* LOGO_ORCHARD 96 */
    127,71,120,127,127,120,127,120,15,15,15,15,15,15,0,0,  /* LOGO_ORCHARD 97 */
    254,242,14,254,254,14,254,14,248,248,248,248,248,248,0,0,  /* LOGO_ORCHARD 98 */
    127,71,127,71,127,71,124,68,124,124,124,124,124,124,0,0,  /* LOGO_ORCHARD 99 */
    200,248,254,206,242,254,126,114,126,126,30,30,30,30,0,0,  /* LOGO_ORCHARD 100 */
    127,71,120,127,127,120,127,120,15,15,15,15,15,15,0,0,  /* LOGO_ORCHARD 101 */
    254,254,2,254,254,2,254,2,254,254,254,254,254,254,0,0,  /* LOGO_ORCHARD 102 */
    124,68,124,68,124,68,124,68,124,124,124,124,124,124,0,0,  /* LOGO_ORCHARD 103 */
    30,18,30,18,30,18,30,18,30,30,30,30,30,30,0,0,  /* LOGO_ORCHARD 104 */
    124,68,124,68,124,68,124,68,124,124,124,124,124,124,0,0,  /* LOGO_ORCHARD 105 */
    30,18,30,18,30,18,30,18,30,30,30,30,30,30,0,0,  /* LOGO_ORCHARD 106 */
    127,71,127,71,127,71,124,68,124,124,124,124,124,124,0,0,  /* LOGO_ORCHARD 107 */
    200,248,254,206,242,254,126,114,126,126,30,30,30,30,0,0,  /* LOGO_ORCHARD 108 */
    127,71,120,71,127,64,127,64,127,127,127,127,127,127,0,0,  /* LOGO_ORCHARD 109 */
    254,242,14,254,254,14,254,14,248,248,248,248,248,248,0,0,  /* LOGO_ORCHARD 110 */
    1,1,2,3,1,1,31,31,62,33,103,88,111,80,127,64,  /* APPLE 111 */
    128,128,140,140,184,184,248,248,124,132,254,2,254,2,254,2,  /* APPLE 112 */
    127,68,127,68,127,65,127,64,63,32,63,32,31,31,0,0,  /* APPLE 113 */
    254,34,254,34,254,130,254,2,252,4,252,4,248,248,0,0,  /* APPLE 114 */
    1,1,1,1,1,1,3,3,12,15,16,31,35,60,47,48,  /* STRIPE 115 */
    128,128,128,128,128,128,192,192,48,240,248,8,204,52,60,196,  /* STRIPE 116 */
    60,35,51,44,63,32,60,35,19,28,15,12,3,3,0,0,  /* STRIPE 117 */
    244,12,196,60,60,196,252,4,248,8,240,48,192,192,0,0,  /* STRIPE 118 */
    1,1,1,1,1,1,1,1,1,1,13,13,11,15,9,15,  /* BUD 119 */
    128,128,128,128,128,128,128,128,128,128,176,176,208,240,144,240,  /* BUD 120 */
    4,7,15,12,11,12,15,8,7,4,3,3,0,0,0,0,  /* BUD 121 */
    32,224,240,48,240,16,240,16,224,32,192,192,0,0,0,0,  /* BUD 122 */
    255,1,7,249,255,1,255,255,255,255,0,0,0,0,0,0,  /* TWIG 123 */
    255,255,255,0,15,240,252,3,255,0,255,192,255,255,0,0,  /* WOOD 124 */
    1,1,1,1,61,61,51,47,31,19,15,15,1,1,1,1,  /* STEM 125 */
    128,128,128,128,158,158,178,174,252,196,248,248,128,128,128,128,  /* STEM 126 */
    126,0,126,126,36,36,66,66,66,66,66,66,126,126,0,0,  /* JAR 127 */
    126,0,126,126,36,60,98,126,98,126,66,126,126,126,0,0,  /* JAM 128 */
    0,0,0,0,0,0,7,0,31,0,63,0,255,0,0,0,  /* CLOUD 129 */
    3,0,15,0,31,0,255,0,255,0,255,0,255,0,0,0,  /* CLOUD 130 */
    240,0,252,0,254,0,255,0,255,0,255,0,255,0,1,0,  /* CLOUD 131 */
    0,0,0,0,0,0,224,0,248,0,254,0,255,0,252,0,  /* CLOUD 132 */
    7,0,31,0,48,15,96,31,64,63,192,63,192,63,192,63,  /* SUN 133 */
    224,0,248,0,12,240,6,248,2,252,3,252,3,252,3,252,  /* SUN 134 */
    192,63,192,63,192,63,64,63,96,31,48,15,31,0,7,0,  /* SUN 135 */
    3,252,3,252,3,252,2,252,6,248,12,240,248,0,224,0,  /* SUN 136 */
    63,63,121,71,243,142,231,152,255,128,127,99,28,28,0,0,  /* LEAF 137 */
    252,252,194,62,227,31,253,3,255,1,254,14,240,240,0,0,  /* LEAF 138 */
    0,0,0,0,0,0,3,0,15,0,31,0,127,0,255,0,  /* HILL 139 */
    0,0,63,0,255,0,255,0,191,64,253,2,255,0,255,0,  /* HILL 140 */
    0,0,224,0,248,0,255,0,191,64,255,0,255,0,255,0,  /* HILL 141 */
    0,0,0,0,0,0,0,0,192,0,240,0,254,0,255,0,  /* HILL 142 */
    255,12,243,30,243,30,243,255,18,255,243,255,243,30,243,30,  /* FENCE 143 */
    255,0,255,0,255,0,255,255,0,255,255,255,255,0,255,0,  /* FENCE 144 */
    255,0,255,0,255,8,255,104,255,17,255,0,255,0,255,255,  /* GRASS 145 */
    255,0,255,2,255,3,255,12,255,0,255,0,255,0,255,255,  /* GRASS 146 */
    255,0,227,28,201,62,227,28,255,8,255,58,255,8,255,255,  /* FLOWER 147 */
    255,0,255,0,255,0,255,4,255,24,255,0,255,0,255,255,  /* FLOWER 148 */
    0,0,0,16,0,16,0,124,0,16,0,16,0,0,0,0,  /* SHINE 149 */
    0,0,0,0,0,0,255,0,0,0,0,0,0,0,0,0,  /* RULE 150 */
};
static const uint8_t objects[] = {
    24,24,36,60,66,126,153,231,255,231,60,36,60,60,0,0,  /* POINTER 0 */
    129,16,66,0,36,0,24,129,24,0,36,0,66,0,129,8,  /* SPLAT 1 */
    0,16,0,16,0,56,16,238,0,56,0,16,0,16,0,0,  /* STAR 2 */
    24,24,8,8,126,126,191,193,191,193,255,129,126,66,60,60,  /* MINI 3 */
    252,252,132,252,188,252,160,224,160,224,224,224,0,0,0,0,  /* CORNER 4 */
    0,0,0,0,0,12,12,16,24,32,0,48,0,0,0,0,  /* PETAL 5 */
    24,24,36,60,102,126,129,255,129,255,102,126,36,60,24,24,  /* GROW 6 */
    102,102,255,153,255,129,126,66,126,66,255,129,255,153,102,102,  /* BURST 7 */
};

#define INK RGB(7,4,11)
#define SKY RGB(18,28,29)
#define PAPER RGB(31,31,27)
#define GOLD RGB(31,24,8)
#define RED RGB(31,8,9)
static const palette_color_t colors[] = {
    INK,GOLD,RED,PAPER,
    SKY,RGB(31,13,7),GOLD,INK,
    SKY,RGB(17,8,7),RGB(27,16,9),INK,
    SKY,RGB(3,19,13),RGB(21,29,8),INK,
    SKY,RED,PAPER,INK,
    SKY,RGB(28,14,2),RGB(31,29,9),INK,
    SKY,RGB(10,22,14),RGB(31,28,17),RGB(4,12,11),
    SKY,PAPER,GOLD,INK
};
static const palette_color_t sky[] = {SKY, RGB(31,26,20),RGB(27,24,31)};

static const palette_color_t obj[] = {
    INK,RED,PAPER,INK,
    INK,PAPER,GOLD,INK,
    INK,RGB(1,19,10),RGB(18,29,8),INK
};

/* Hint numbers count fruit from 1 on the intact branch. */
typedef struct {const char *fruit; uint8_t goal, hint;} Puzzle;
static const Puzzle trees[] = {
    {"121",2,2}, {"2211",3,2}, {"202",3,1},
    {"1222",3,4}, {"21211",4,1}, {"212011",5,3},
    {"1220122",5,2}, {"0210221",6,2}, {"12200210",7,6}
};
#define NTREES 9
#define TITLE 0
#define PLAY 1
#define LOST 2
#define WON 3
#define GUIDE 4
#define END 5
typedef struct {char fruit[10]; uint8_t pos, count;} Branch;
static Branch positions[10];
static uint8_t tree, jars, goal, state, helpReturn, clue, frame, message, effect, ex, splat, jingle;

static uint8_t map[18][20], pal[18][20];
static const char charset[]=" ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789/!.-<>+?";

static void chirp(uint16_t note, uint8_t envelope) {
    NR21_REG=0x80;
    NR22_REG=envelope;
    NR23_REG=(uint8_t)note;
    NR24_REG=0x80u | (note>>8);
}

static void area(uint8_t x,uint8_t y,uint8_t w,uint8_t h,uint8_t tile,uint8_t p) {
    uint8_t j;
    while(h--){
        for(j=0;j<w;j++){
            map[y][x+j]=tile++;
            pal[y][x+j]=p;
        }
        y++;
    }
}
static void row(uint8_t y,uint8_t p) {
    memset(map[y],0,20);
    memset(pal[y],p,20);
}
static void label(uint8_t x,uint8_t y,const char *s,uint8_t p) {
    uint8_t i;
    while(*s && x<20) {
        i=0;
        while(charset[i] && charset[i]!=*s)i++;
        map[y][x]=i;
        pal[y][x++]=p;
        s++;
    }
}
static void center(uint8_t y,const char *s,uint8_t p) {
    label((20-strlen(s))>>1,y,s,p);
}
static void flush(uint8_t y,uint8_t h) {
    set_bkg_attributes(0,y,20,h,pal[y]);
    set_bkg_tiles(0,y,20,h,map[y]);
}
static void scenery(void) {
    uint8_t i;
    for(i=0;i<15;i++)row(i,7);
    for(;i<18;i++)row(i,0);
    for(i=0;i<20;i+=4)area(i,11,4,1,HILL,6);
    for(i=0;i<20;i+=2) {
        area(i,12,2,1,FENCE,6);
        area(i,13,2,1,(i%6==0)?FLOWER:GRASS,6);
    }
    row(14,0);
}
static void branch(uint8_t y) {
    uint8_t i;
    for(i=0;i<20;i++){
        area(i,y,1,1,WOOD,2);
        if(i%5==0 || i%5==3)area(i,y-1,2,1,LEAF,3);
    }
}
static void hang(uint8_t x,uint8_t y,char c) {
    area(x,y,2,1,STEM,3);
    if(c=='2')area(x,y+1,2,2,APPLE,4);
    else if(c=='1')area(x,y+1,2,2,STRIPE,5);
    else area(x,y+1,2,2,BUD,3);
}
static void home(void) {
    uint8_t i;
    scenery();
    area(6,0,8,3,LOGO_SNAP,1);
    area(3,3,14,3,LOGO_ORCHARD,4);
    area(0,1,4,1,CLOUD,7);
    area(16,0,2,2,SUN,7);
    area(16,2,4,1,CLOUD,7);
    area(4,0,1,1,SHINE,7);
    area(14,1,1,1,SHINE,7);
    branch(7);
    for(i=0;i<6;i++)hang(1+i*3,8,"210212"[i]);
    if(state==END) {
        center(14,"ALL 9 TREES CLEAR!",0);
        center(16,"A  PLAY AGAIN",0);
    } else {
        center(14,"A / START   PLAY",0);
        center(16,"SELECT   GUIDE",0);
    }
}
static void guide(void) {
    scenery();
    row(0,0);row(1,0);
    center(0,"FIELD GUIDE",0);
    hang(2,2,'0');hang(9,2,'1');hang(16,2,'2');
    label(1,5,"BUD  > STRIPE > RED",7);
    center(7,"PICK RED FOR JAM",7);
    center(8,"BOTH SIDES GROW",7);
    center(9,"RED NEIGHBORS POP!",7);
    if(clue) {
        center(14,"FIRST PICK HINT",0);
        label(2,15,"0 FROM THE LEFT",0);
        map[15][2]=27+trees[tree].hint;
    } else {
        center(14,"UP/DOWN  SKIP TO RED",0);
        center(15,"START  FIRST HINT",0);
    }
    center(17,"B  BACK",0);
}
static void hud(void) {
    uint8_t i;
    row(0,0);row(1,0);
    label(1,0,"TREE 1/9",0);
    map[0][6]=28+tree;
    label(12,0,"JAM 0/0",0);
    map[0][16]=27+jars;
    map[0][18]=27+goal;
    for(i=0;i<goal;i++)map[1][19-goal+i]=i<jars?JAM:JAR;
    for(i=0;i<NTREES;i++)map[1][1+i]=i<tree?JAM:(i==tree?JAR:RULE);
}
static void words(void) {
    Branch *b=&positions[jars];
    row(9,7);row(10,7);row(14,0);row(15,0);row(16,0);row(17,0);
    if(state==WON) {
        center(9,"JARS FULL!",7);
        center(10,"PERFECT HARVEST",7);
        center(15,tree==8?"A  FINISH":"A  NEXT TREE",0);
    } else if(state==LOST) {
        center(9,"NO RED APPLES!",7);
        center(10,"TRY A NEW ORDER",7);
        center(14,"B  UNDO    A  RETRY",0);
        center(16,"SELECT  GUIDE",0);
    } else {
        char *f=b->fruit;
        uint8_t p=b->pos;
        if(f[p]=='2') {
            if ((p && f[p-1]=='2') || f[p+1]=='2') {
                center(9,"PICK RED FOR JAM",7);
                center(10,"RED NEIGHBORS POP!",7);
            } else {
                center(9,"PICK RED FOR JAM",7);
                if(b->count>1)center(10,"NEIGHBORS GROW",7);
                else center(10,"LAST APPLE!",7);
            }
        } else {
            center(9,message?"NOT RIPE!":(f[p]=='1'?"STRIPED APPLE":"GREEN BUD"),7);
            center(10,f[p]=='1'?"GROW ONCE FOR RED":"GROW TWICE FOR RED",7);
        }
        center(14,"<> MOVE    A PICK",0);
        center(15,"B UNDO  START RESET",0);
        center(17,"SELECT  GUIDE",0);
    }
}
static void fruit(void) {
    uint8_t i;
    Branch *b=&positions[jars];
    for(i=5;i<=7;i++)row(i,7);
    for(i=0;i<b->count;i++)hang(10-b->count+2*i,5,b->fruit[i]);
}
static void draw(void) {
    uint8_t i;
    DISPLAY_OFF;
    for(i=0;i<40;i++)hide_sprite(i);
    effect=0;
    for(i=1;i<8;i++)set_bkg_palette_entry(i,0,sky[tree/3]);
    if(state==TITLE||state==END)home();
    else if(state==GUIDE)guide();
    else {
        scenery();hud();
        area(0,2,4,1,CLOUD,7);
        area(14,2,4,1,CLOUD,7);
        area(9,2,1,1,SHINE,7);
        branch(4);
        fruit();words();
    }
    flush(0,18);
    DISPLAY_ON;
}
static uint8_t seek(Branch *b,int8_t delta,uint8_t red) {
    uint8_t i, p=b->pos;
    for(i=0;i<b->count;i++) {
        if(delta<0)p=p?p-1:b->count-1;
        else if(++p>=b->count)p=0;
        if(!red || b->fruit[p]=='2') {
            b->pos=p;
            return 1;
        }
    }
    return 0;
}
static void begin_tree(void) {
    Branch *b=positions;
    jars=0;message=0;state=PLAY;jingle=0;
    strcpy(b->fruit,trees[tree].fruit);
    goal=trees[tree].goal;
    b->count=strlen(b->fruit);
    b->pos=b->count-1;
    seek(b,1,1);
    draw();
    chirp(1550,0x92);
}
static void update(void) {
    hud();fruit();words();
    flush(0,2); flush(5,3);flush(9,2);flush(14,4);
}
static void pick(void) {
    Branch *b=&positions[jars], *n=b+1;
    uint8_t i,p=b->pos;
    if(b->fruit[p]!='2'){
        message=1;chirp(600,0x92);words();flush(9,2);
        return;
    }
    ex=(10-b->count+2*p)*8+12;
    splat=0;
    n->count=0;
    for(i=0;i<b->count;i++){
        char c=b->fruit[i];
        if(i==p)continue;
        if(i+1==p || i==p+1) {
            if(c=='2'){
                splat|=(i<p)?1:2;
                continue;
            }
            c++;
        }
        n->fruit[n->count++]=c;
    }
    n->fruit[n->count]=0;
    jars++;
    if(jars==goal)state=WON;
    else {
        if((splat&1)&&p)p--;
        n->pos=p?p-1:n->count-1;
        if(!seek(n,1,1))state=LOST;
    }
    effect=20;
    chirp(1530+jars*40,0xa2);
    if(state==WON || state==LOST)jingle=28;
    update();
}
static void handle(uint8_t k) {
    if(state==GUIDE) {
        if(k&J_START) {clue=!clue;draw();}
        else if(k&(J_B|J_SELECT|J_A)){state=helpReturn;draw();}
        return;
    }
    if((k&J_SELECT)&&state!=END) {
        helpReturn=state;clue=0;state=GUIDE;draw();return;
    }
    if(state==TITLE || state==END) {
        if(k&(J_START|J_A)){tree=0;begin_tree();}
    } else if(state==WON) {
        if(k&(J_A|J_START)){
            if(tree==8){state=END;draw();}
            else {tree++;begin_tree();}
        }
    } else if((k&J_START)||(state==LOST&&(k&J_A)))begin_tree();
    else if(k&J_B) {
        if(jars){
            jars--;state=PLAY;message=effect=jingle=0;
            chirp(1280,0x92);update();
        }else chirp(400,0x61);
    } else if(state==PLAY) {
        if(k&(J_LEFT|J_RIGHT|J_UP|J_DOWN)) {
            seek(&positions[jars],(k&(J_LEFT|J_UP))?-1:1,k&(J_UP|J_DOWN));
            message=0;chirp(1777,0x51);words();flush(9,2);
        } else if(k&J_A)pick();
    }
}
static void sprite(uint8_t i,uint8_t x,uint8_t y,uint8_t t,uint8_t p) {
    set_sprite_tile(i,t);
    set_sprite_prop(i,p);
    move_sprite(i,x,y);
}
static void animate(void) {
    uint8_t x,i,dest;
    Branch *b=&positions[jars];
    for(i=0;i<14;i++)hide_sprite(i);
    if(state==PLAY){
        uint8_t p=b->pos;
        x=(10-b->count+2*b->pos)*8+8;
        sprite(0,x+4,80+((frame>>4)&1),POINTER,1);
        sprite(1,x,63,CORNER,0);
        sprite(2,x+8,63,CORNER,S_FLIPX);
        sprite(3,x,72,CORNER,S_FLIPY);
        sprite(4,x+8,72,CORNER,S_FLIPX|S_FLIPY);
        if(b->fruit[p]=='2') {
            if(p>0) {
                if(b->fruit[p-1]=='2')sprite(6,x-12,80,BURST,0);
                else sprite(6,x-12,80,GROW,2);
            }
            if(p+1<b->count) {
                if(b->fruit[p+1]=='2')sprite(7,x+20,80,BURST,0);
                else sprite(7,x+20,80,GROW,2);
            }
        }
    }
    if(effect){
        --effect;
        x=20-effect;
        dest=(19-goal+jars)*8;
        sprite(5,ex+(((int16_t)dest-(int16_t)ex)*x)/20,24+(effect*2),MINI,0);
        if(effect>9 && (splat&1))sprite(6,ex-16,67-(x>>1),SPLAT,0);
        if(effect>9 && (splat&2))sprite(7,ex+16,67-(x>>1),SPLAT,0);
        sprite(8,ex-x,62-(x>>1),STAR,1);
        sprite(9,ex+x,63+x,STAR,1);
        if(effect==14)chirp(splat?960:1880,0x72);
    }
    if(jingle && state!=GUIDE){
        --jingle;
        if(jingle==18||jingle==10||jingle==2)
            chirp(state==LOST?700+36*jingle:1910-12*jingle,0xb3);
    }
    for(i=0;i<4;i++){
        x=frame+i*67;
        if(state==WON) sprite(10+i,22+i*35+((x>>3)&15),35+((x+i*13)%44),STAR,1);
        else sprite(10+i,(i&1)?150+((x>>3)&15):8+((x>>3)&15),32+((x+i*31)&63),state==END?STAR:PETAL,1+(i&1));
    }
}
void main(void) {
    uint8_t held=0,k;
    DISPLAY_OFF;
    NR52_REG=0x80;NR50_REG=0x77;NR51_REG=0xff;
    set_bkg_palette(0,8,colors);set_sprite_palette(0,3,obj);
    set_bkg_data(0,sizeof(landscape)/16,landscape);
    set_sprite_data(0,sizeof(objects)/16,objects);
    SHOW_BKG;SHOW_SPRITES;
    state=TITLE;tree=0;goal=2;
    draw();
    while(1){
        vsync();
        frame++;
        k=joypad();
        if(k&~held)handle(k&~held);
        held=k;
        animate();
    }
}
