#include "common.h"

/* --------------------------------------------------------------------------
 * 4. SNAKE BYTE - GBC Classic Color Snake
 * Controls: D-Pad Steer, Start/A Begin or Restart
 * -------------------------------------------------------------------------- */
#define STATE_TITLE    0
#define STATE_PLAYING  1
#define STATE_GAMEOVER 2

#define GRID_W 18  /* cols 1..18 */
#define GRID_H 15  /* rows 1..15 */
#define MAX_SNAKE 128

static const uint8_t bkg_tiles[] = {
    /* 0: Light Grass */
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    /* 1: Dark Grass (checker) */
    0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,
    /* 2: Wall Brick */
    0xFF,0xFF,0xC3,0xBD,0xC3,0xBD,0xFF,0xFF,0xFF,0xFF,0x3C,0xDB,0x3C,0xDB,0xFF,0xFF,
    /* 3: Snake Body */
    0x3C,0x3C,0x7E,0x42,0xFF,0x81,0xFF,0x99,0xFF,0x99,0xFF,0x81,0x7E,0x42,0x3C,0x3C,
    /* 4: Snake Head */
    0x3C,0x3C,0x7E,0x42,0xFF,0xA5,0xFF,0xA5,0xFF,0x81,0xFF,0x99,0x7E,0x42,0x3C,0x3C,
    /* 5: Apple */
    0x08,0x08,0x10,0x10,0x3C,0x00,0x7E,0x24,0x7E,0x00,0x7E,0x00,0x3C,0x3C,0x18,0x18,
};

static const palette_color_t bkg_pal[] = {
    /* 0: Checkered Grass */
    RGB(20,28,14), RGB(17,25,11), RGB(8,14,6),   RGB(4,8,4),
    /* 1: Snake (Emerald) */
    RGB(20,28,14), RGB(4,24,10),  RGB(12,31,16), RGB(2,10,4),
    /* 2: Apple (Bright Red) */
    RGB(20,28,14), RGB(31,4,4),   RGB(31,20,20), RGB(6,18,4),
    /* 3: Walls & HUD */
    RGB(31,29,10), RGB(12,16,22), RGB(6,8,14),   RGB(2,3,8),
};

static uint8_t sx[MAX_SNAKE];
static uint8_t sy[MAX_SNAKE];
static uint8_t slen;
static uint8_t apple_x, apple_y;

static void draw_cell(uint8_t gx, uint8_t gy, uint8_t tile, uint8_t pal) {
    VBK_REG = 1; set_bkg_tiles(gx, gy, 1, 1, &pal);
    VBK_REG = 0; set_bkg_tiles(gx, gy, 1, 1, &tile);
}

static void draw_grass_cell(uint8_t gx, uint8_t gy) {
    uint8_t t = ((gx + gy) & 1);
    draw_cell(gx, gy, t, 0);
}

static void build_arena(void) {
    for (uint8_t y = 0; y < 17; y++) {
        for (uint8_t x = 0; x < 20; x++) {
            if (x == 0 || x == 19 || y == 0 || y == 16) {
                draw_cell(x, y, 2, 3);
            } else {
                draw_grass_cell(x, y);
            }
        }
    }
}

static void spawn_apple(void) {
    for (uint8_t tries = 0; tries < 60; tries++) {
        uint8_t ax = 1 + (((uint8_t)rand()) % GRID_W);
        uint8_t ay = 1 + (((uint8_t)rand()) % GRID_H);
        uint8_t ok = 1;
        for (uint8_t i = 0; i < slen; i++) {
            if (sx[i] == ax && sy[i] == ay) { ok = 0; break; }
        }
        if (ok) {
            apple_x = ax; apple_y = ay;
            draw_cell(apple_x, apple_y, 5, 2);
            return;
        }
    }
    apple_x = 10; apple_y = 8;
    draw_cell(apple_x, apple_y, 5, 2);
}

static void start_game(void) {
    build_arena();
    slen = 4;
    for (uint8_t i = 0; i < slen; i++) {
        sx[i] = 8 - i;
        sy[i] = 8;
        draw_cell(sx[i], sy[i], (i == 0) ? 4 : 3, 1);
    }
    spawn_apple();
}

void main(void) {
    DISPLAY_OFF;
    set_bkg_palette(0, 4, bkg_pal);
    set_bkg_data(0, 6, bkg_tiles);
    load_common_font();
    build_arena();
    hud_init_bottom(3);
    sound_init();
    SHOW_BKG; SHOW_WIN;
    DISPLAY_ON;

    uint8_t state = STATE_TITLE, prev_joy = 0;
    int8_t dx = 1, dy = 0, ndx = 1, ndy = 0;
    uint8_t tick = 0;
    uint16_t score = 0;

    hud_puts(0, "SNAKE BYTE    ST!   ");

    while (1) {
        uint8_t joy = joypad();
        uint8_t pressed = joy & ~prev_joy;
        prev_joy = joy;

        if (state == STATE_TITLE) {
            if (pressed & (J_START | J_A)) {
                initrand(DIV_REG);
                state = STATE_PLAYING;
                dx = 1; dy = 0; ndx = 1; ndy = 0;
                score = 0; tick = 0;
                start_game();
                hud_puts(0, "SC:0000     LEN:004 ");
                sfx_blip();
            }
        } else if (state == STATE_PLAYING) {
            if ((joy & J_UP)    && dy == 0) { ndx = 0;  ndy = -1; }
            if ((joy & J_DOWN)  && dy == 0) { ndx = 0;  ndy = 1;  }
            if ((joy & J_LEFT)  && dx == 0) { ndx = -1; ndy = 0;  }
            if ((joy & J_RIGHT) && dx == 0) { ndx = 1;  ndy = 0;  }

            uint8_t step_delay = (slen < 20) ? (9 - (slen >> 2)) : 4;
            tick++;
            if (tick >= step_delay) {
                tick = 0;
                dx = ndx; dy = ndy;
                uint8_t nx = (uint8_t)(sx[0] + dx);
                uint8_t ny = (uint8_t)(sy[0] + dy);

                /* Check wall or self collision */
                uint8_t dead = (nx == 0 || nx == 19 || ny == 0 || ny == 16);
                for (uint8_t i = 0; i < slen - 1 && !dead; i++) {
                    if (sx[i] == nx && sy[i] == ny) dead = 1;
                }

                if (dead) {
                    state = STATE_GAMEOVER;
                    sfx_crash();
                    hud_puts(0, "OVER! SC:0000   ST! ");
                    hud_put_num4(9, score);
                } else {
                    uint8_t ate = (nx == apple_x && ny == apple_y);
                    uint8_t tail_x = sx[slen - 1];
                    uint8_t tail_y = sy[slen - 1];

                    if (ate && slen < MAX_SNAKE) {
                        slen++;
                    } else {
                        draw_grass_cell(tail_x, tail_y);
                    }

                    /* Shift body */
                    for (uint8_t i = slen - 1; i > 0; i--) {
                        sx[i] = sx[i - 1];
                        sy[i] = sy[i - 1];
                    }
                    sx[0] = nx; sy[0] = ny;

                    draw_cell(sx[1], sy[1], 3, 1);
                    draw_cell(sx[0], sy[0], 4, 1);

                    if (ate) {
                        score += 10;
                        sfx_coin();
                        spawn_apple();
                    }
                    hud_put_num4(3, score);
                    hud_put_num3(16, slen);
                }
            }
        } else {
            if (pressed & (J_START | J_A)) {
                initrand(DIV_REG);
                state = STATE_PLAYING;
                dx = 1; dy = 0; ndx = 1; ndy = 0;
                score = 0; tick = 0;
                start_game();
                hud_puts(0, "SC:0000     LEN:004 ");
                sfx_blip();
            }
        }
        vsync();
    }
}
