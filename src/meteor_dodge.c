#include "common.h"

/* --------------------------------------------------------------------------
 * 6. METEOR DODGE - GBC Cyber Arena Survival & Coin Dash
 * Controls: D-Pad 8-Way Move, A Dash Boost, Start Begin/Restart
 * -------------------------------------------------------------------------- */
#define STATE_TITLE    0
#define STATE_PLAYING  1
#define STATE_GAMEOVER 2

#define NUM_METEORS 4

static const uint8_t bkg_tiles[] = {
    /* 0: Cyber Grid Tile */
    0xFF,0x00,0x80,0x00,0x80,0x00,0x80,0x00,0x80,0x00,0x80,0x00,0x80,0x00,0x80,0x00,
    /* 1: Arena Border */
    0xFF,0xFF,0x81,0xFF,0xBD,0xC3,0xA5,0xDB,0xA5,0xDB,0xBD,0xC3,0x81,0xFF,0xFF,0xFF,
};

static const uint8_t spr_tiles[] = {
    /* 0: Cyber Runner Bot */
    0x3C,0x3C,0x7E,0x42,0xFF,0xA5,0xFF,0x81,0x7E,0x5A,0x3C,0x3C,0x66,0x42,0x42,0x00,
    /* 1: Spinning Gold Coin */
    0x18,0x18,0x3C,0x24,0x7E,0x5A,0x7E,0x5A,0x7E,0x5A,0x7E,0x5A,0x3C,0x24,0x18,0x18,
    /* 2: Fire Meteor */
    0x18,0x00,0x3C,0x18,0x7E,0x3C,0xFF,0x66,0xFF,0x7E,0x7E,0x3C,0x3C,0x18,0x18,0x00,
};

static const palette_color_t bkg_pal[] = {
    /* 0: Cyber Grid (Deep Indigo + Faint Purple Grid) */
    RGB(2,2,6),    RGB(6,4,14),   RGB(12,8,24),  RGB(20,10,31),
    /* 1: Border */
    RGB(4,20,28),  RGB(12,28,31), RGB(2,8,14),   RGB(1,2,6),
    /* 2: Unused */
    RGB(0,0,0), RGB(0,0,0), RGB(0,0,0), RGB(0,0,0),
    /* 3: HUD */
    RGB(31,28,6),  RGB(18,22,31), RGB(6,8,16),   RGB(2,2,8),
};

static const palette_color_t spr_pal[] = {
    /* 0: Cyan Cyber Runner */
    RGB(0,0,0), RGB(6,30,31),  RGB(31,31,31), RGB(2,8,16),
    /* 1: Gold Coin */
    RGB(0,0,0), RGB(31,26,2),  RGB(31,31,18), RGB(22,12,0),
    /* 2: Fire Meteor */
    RGB(0,0,0), RGB(31,8,2),   RGB(31,26,4),  RGB(16,2,2),
};

typedef struct { int16_t x, y; int8_t vx, vy; } Meteor;
static Meteor meteors[NUM_METEORS];

static void reset_meteors(void) {
    static const int16_t sx[4] = { 16, 136, 16, 136 };
    static const int16_t sy[4] = { 16, 16, 112, 112 };
    static const int8_t  vx[4] = { 1, -1, 2, -1 };
    static const int8_t  vy[4] = { 1, 2, -1, -2 };
    for (uint8_t i = 0; i < NUM_METEORS; i++) {
        meteors[i].x = sx[i]; meteors[i].y = sy[i];
        meteors[i].vx = vx[i]; meteors[i].vy = vy[i];
    }
}

void main(void) {
    DISPLAY_OFF;
    SPRITES_8x8;
    set_bkg_palette(0, 4, bkg_pal);
    set_sprite_palette(0, 3, spr_pal);
    set_bkg_data(0, 2, bkg_tiles);
    load_common_font();
    set_sprite_data(0, 3, spr_tiles);

    uint8_t row_t[20], row_a[20];
    for (uint8_t y = 0; y < 17; y++) {
        for (uint8_t x = 0; x < 20; x++) {
            if (x == 0 || x == 19 || y == 0 || y == 16) {
                row_t[x] = 1; row_a[x] = 1;
            } else {
                row_t[x] = 0; row_a[x] = 0;
            }
        }
        VBK_REG = 1; set_bkg_tiles(0, y, 20, 1, row_a);
        VBK_REG = 0; set_bkg_tiles(0, y, 20, 1, row_t);
    }

    hud_init_bottom(3);
    set_sprite_tile(0, 0); set_sprite_prop(0, 0); /* Player */
    set_sprite_tile(1, 1); set_sprite_prop(1, 1); /* Coin */
    for (uint8_t i = 0; i < NUM_METEORS; i++) {
        set_sprite_tile(2 + i, 2);
        set_sprite_prop(2 + i, 2);
        move_sprite(2 + i, 0, 0);
    }
    move_sprite(1, 0, 0);

    sound_init();
    SHOW_BKG; SHOW_WIN; SHOW_SPRITES;
    DISPLAY_ON;

    uint8_t state = STATE_TITLE, prev_joy = 0, frame = 0;
    int16_t px = 76, py = 64;
    int16_t cx = 110, cy = 48;
    uint16_t score = 0;
    hud_puts(0, "METEOR DODGE  ST!   ");

    while (1) {
        uint8_t joy = joypad();
        uint8_t pressed = joy & ~prev_joy;
        prev_joy = joy;
        frame++;

        if (state == STATE_TITLE) {
            move_sprite(0, (uint8_t)(px + 8), (uint8_t)(py + 16));
            if (pressed & (J_START | J_A)) {
                initrand(DIV_REG);
                state = STATE_PLAYING; px = 76; py = 64; score = 0;
                cx = 20 + (((uint8_t)rand()) % 120);
                cy = 20 + (((uint8_t)rand()) % 92);
                reset_meteors();
                hud_puts(0, "SC:0000    DASH:A   ");
                sfx_blip();
            }
        } else if (state == STATE_PLAYING) {
            uint8_t spd = (joy & J_A) ? 3 : 2;
            if (joy & J_LEFT)  px -= spd;
            if (joy & J_RIGHT) px += spd;
            if (joy & J_UP)    py -= spd;
            if (joy & J_DOWN)  py += spd;
            if (px < 8)   px = 8;
            if (px > 144) px = 144;
            if (py < 8)   py = 8;
            if (py > 120) py = 120;

            /* Coin pickup */
            int16_t cdx = px - cx; if (cdx < 0) cdx = -cdx;
            int16_t cdy = py - cy; if (cdy < 0) cdy = -cdy;
            if (cdx < 8 && cdy < 8) {
                score += 10;
                sfx_coin();
                cx = 16 + (((uint8_t)rand()) % 124);
                cy = 16 + (((uint8_t)rand()) % 96);
            }

            /* Update meteors */
            uint8_t active_m = (score < 30) ? 2 : ((score < 80) ? 3 : 4);
            uint8_t dead = 0;
            for (uint8_t i = 0; i < NUM_METEORS; i++) {
                if (i >= active_m) {
                    move_sprite(2 + i, 0, 0);
                    continue;
                }
                meteors[i].x += meteors[i].vx;
                meteors[i].y += meteors[i].vy;
                if (meteors[i].x <= 8 || meteors[i].x >= 144) meteors[i].vx = -meteors[i].vx;
                if (meteors[i].y <= 8 || meteors[i].y >= 120) meteors[i].vy = -meteors[i].vy;
                move_sprite(2 + i, (uint8_t)(meteors[i].x + 8), (uint8_t)(meteors[i].y + 16));

                int16_t mdx = px - meteors[i].x; if (mdx < 0) mdx = -mdx;
                int16_t mdy = py - meteors[i].y; if (mdy < 0) mdy = -mdy;
                if (mdx < 6 && mdy < 6) dead = 1;
            }

            move_sprite(0, (uint8_t)(px + 8), (uint8_t)(py + 16));
            move_sprite(1, (uint8_t)(cx + 8), (uint8_t)(cy + 16 + ((frame & 8) ? 1 : 0)));
            hud_put_num4(3, score);

            if (dead) {
                state = STATE_GAMEOVER;
                sfx_crash();
                hud_puts(0, "HIT!  SC:0000   ST! ");
                hud_put_num4(9, score);
            }
        } else {
            if (frame & 8) move_sprite(0, (uint8_t)(px + 8), (uint8_t)(py + 16));
            else move_sprite(0, 0, 0);
            if (pressed & (J_START | J_A)) {
                initrand(DIV_REG);
                state = STATE_PLAYING; px = 76; py = 64; score = 0;
                cx = 20 + (((uint8_t)rand()) % 120);
                cy = 20 + (((uint8_t)rand()) % 92);
                reset_meteors();
                hud_puts(0, "SC:0000    DASH:A   ");
                sfx_blip();
            }
        }
        vsync();
    }
}
