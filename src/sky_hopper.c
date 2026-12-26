#include "common.h"

/* --------------------------------------------------------------------------
 * 5. SKY HOPPER - GBC Endless Flappy Arcade
 * Controls: A / Up = Flap, Start = Begin / Restart
 * -------------------------------------------------------------------------- */
#define STATE_TITLE    0
#define STATE_PLAYING  1
#define STATE_GAMEOVER 2

#define BIRD_X 40
#define NUM_PIPES 2
#define GAP_H 44

static const uint8_t bkg_tiles[] = {
    /* 0: Sky */
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    /* 1: Cloud */
    0x00,0x00,0x1C,0x00,0x3E,0x00,0x7F,0x00,0xFF,0x00,0x7E,0x3C,0x00,0x00,0x00,0x00,
    /* 2: Ground Grass */
    0xFF,0x00,0xAA,0x55,0xFF,0xFF,0xAA,0xFF,0x55,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
};

static const uint8_t spr_tiles[] = {
    /* 0: Bird Wing Up */
    0x00,0x00,0x1E,0x1E,0x3F,0x21,0x7F,0x59,0xFF,0x91,0x7F,0x6E,0x3E,0x3C,0x00,0x00,
    /* 1: Bird Wing Down */
    0x00,0x00,0x1E,0x1E,0x3F,0x21,0x7F,0x49,0xFF,0x9D,0x7F,0x76,0x3E,0x3C,0x00,0x00,
    /* 2: Pipe Segment (8x8 green tube) */
    0xFF,0xC3,0xFF,0xC3,0xFF,0xC3,0xFF,0xC3,0xFF,0xC3,0xFF,0xC3,0xFF,0xC3,0xFF,0xC3,
    /* 3: Pipe Cap */
    0xFF,0xFF,0xFF,0x81,0xFF,0x81,0xFF,0x81,0xFF,0x81,0xFF,0x81,0xFF,0xFF,0x00,0x00,
};

static const palette_color_t bkg_pal[] = {
    /* 0: Sky & Clouds */
    RGB(12,24,31), RGB(31,31,31), RGB(24,28,31), RGB(6,16,26),
    /* 1: Ground */
    RGB(8,26,6),   RGB(22,18,8),  RGB(14,10,4),  RGB(4,14,4),
    /* 2: Unused */
    RGB(0,0,0), RGB(0,0,0), RGB(0,0,0), RGB(0,0,0),
    /* 3: HUD */
    RGB(31,30,10), RGB(20,24,31), RGB(6,10,18),  RGB(2,4,10),
};

static const palette_color_t spr_pal[] = {
    /* 0: Yellow/Orange Bird */
    RGB(0,0,0), RGB(31,26,4),  RGB(31,10,2),  RGB(2,2,2),
    /* 1: Green Pipe */
    RGB(0,0,0), RGB(14,30,10), RGB(4,20,6),   RGB(2,8,2),
};

typedef struct {
    int16_t x;
    int16_t gap_y; /* Top of gap (20..76) */
    uint8_t scored;
} Pipe;

static Pipe pipes[NUM_PIPES];

/* Draw a pipe using 14 sprites (7 top + 7 bottom max, stacked vertically) */
static void draw_pipe(uint8_t idx) {
    uint8_t base = 1 + idx * 14;
    int16_t px = pipes[idx].x;
    if (px < -8 || px > 160) {
        for (uint8_t i = 0; i < 14; i++) move_sprite(base + i, 0, 0);
        return;
    }
    uint8_t ox = (uint8_t)(px + 8);
    int16_t top_end = pipes[idx].gap_y;
    int16_t bot_start = pipes[idx].gap_y + GAP_H;

    uint8_t s = 0;
    /* Top pipe segments going upward from gap_y - 8 */
    for (int16_t y = top_end - 8; y >= -8 && s < 7; y -= 8) {
        set_sprite_tile(base + s, (s == 0) ? 3 : 2);
        set_sprite_prop(base + s, 1);
        move_sprite(base + s, ox, (uint8_t)(y + 16));
        s++;
    }
    while (s < 7) { move_sprite(base + s, 0, 0); s++; }

    /* Bottom pipe segments going downward from bot_start */
    uint8_t b = 0;
    for (int16_t y = bot_start; y < 128 && b < 7; y += 8) {
        set_sprite_tile(base + 7 + b, (b == 0) ? 3 : 2);
        set_sprite_prop(base + 7 + b, 1);
        move_sprite(base + 7 + b, ox, (uint8_t)(y + 16));
        b++;
    }
    while (b < 7) { move_sprite(base + 7 + b, 0, 0); b++; }
}

static void reset_pipes(void) {
    for (uint8_t i = 0; i < NUM_PIPES; i++) {
        pipes[i].x = 160 + (int16_t)i * 88;
        pipes[i].gap_y = 22 + (((uint8_t)rand()) % 48);
        pipes[i].scored = 0;
        draw_pipe(i);
    }
}

void main(void) {
    DISPLAY_OFF;
    SPRITES_8x8;
    set_bkg_palette(0, 4, bkg_pal);
    set_sprite_palette(0, 2, spr_pal);
    set_bkg_data(0, 3, bkg_tiles);
    load_common_font();
    set_sprite_data(0, 4, spr_tiles);

    /* Sky + clouds + ground */
    uint8_t row_t[32], row_a[32];
    for (uint8_t y = 0; y < 18; y++) {
        for (uint8_t x = 0; x < 32; x++) {
            if (y == 16) {
                row_t[x] = 2; row_a[x] = 1;
            } else if ((y == 3 || y == 6) && ((x & 7) == (y & 3))) {
                row_t[x] = 1; row_a[x] = 0;
            } else {
                row_t[x] = 0; row_a[x] = 0;
            }
        }
        VBK_REG = 1; set_bkg_tiles(0, y, 32, 1, row_a);
        VBK_REG = 0; set_bkg_tiles(0, y, 32, 1, row_t);
    }

    hud_init_bottom(3);
    set_sprite_tile(0, 0); set_sprite_prop(0, 0);
    for (uint8_t i = 1; i < 32; i++) move_sprite(i, 0, 0);

    sound_init();
    SHOW_BKG; SHOW_WIN; SHOW_SPRITES;
    DISPLAY_ON;

    uint8_t state = STATE_TITLE, prev_joy = 0, scroll_x = 0, frame = 0;
    int16_t bird_y_fp = 56 << 4; /* 4-bit fixed point */
    int16_t vel_y = 0;
    uint16_t score = 0;
    hud_puts(0, "SKY HOPPER    ST!   ");

    while (1) {
        uint8_t joy = joypad();
        uint8_t pressed = joy & ~prev_joy;
        prev_joy = joy;
        frame++;

        if (state == STATE_TITLE) {
            scroll_x += 1; SCX_REG = scroll_x;
            int16_t by = 56 + (((frame >> 3) & 1) ? 2 : -2);
            set_sprite_tile(0, (frame & 8) ? 0 : 1);
            move_sprite(0, BIRD_X + 8, (uint8_t)(by + 16));
            if (pressed & (J_START | J_A | J_UP)) {
                initrand(DIV_REG);
                state = STATE_PLAYING;
                bird_y_fp = 56 << 4;
                vel_y = -34;
                score = 0;
                reset_pipes();
                hud_puts(0, "SCORE:0000          ");
                sfx_blip();
            }
        } else if (state == STATE_PLAYING) {
            scroll_x += 1; SCX_REG = scroll_x;

            if (pressed & (J_A | J_B | J_UP)) {
                vel_y = -34;
                sfx_bounce();
            }

            vel_y += 2; /* Gravity */
            if (vel_y > 42) vel_y = 42;
            bird_y_fp += vel_y;
            int16_t by = bird_y_fp >> 4;

            if (by < 2) { by = 2; bird_y_fp = 2 << 4; vel_y = 0; }

            uint8_t dead = (by >= 120);
            uint8_t pspd = (score >= 15) ? 2 : 1;

            for (uint8_t i = 0; i < NUM_PIPES; i++) {
                pipes[i].x -= pspd;
                if (pipes[i].x < -8) {
                    pipes[i].x = 164;
                    pipes[i].gap_y = 20 + (((uint8_t)rand()) % 52);
                    pipes[i].scored = 0;
                }
                if (!pipes[i].scored && pipes[i].x < BIRD_X - 4) {
                    pipes[i].scored = 1;
                    score++;
                    sfx_coin();
                }
                /* Collision with pipe */
                if ((BIRD_X + 6) > pipes[i].x && (BIRD_X + 1) < (pipes[i].x + 8)) {
                    if (by < pipes[i].gap_y || (by + 7) > (pipes[i].gap_y + GAP_H)) {
                        dead = 1;
                    }
                }
                draw_pipe(i);
            }

            set_sprite_tile(0, (vel_y < 0) ? 1 : 0);
            move_sprite(0, BIRD_X + 8, (uint8_t)(by + 16));
            hud_put_num4(6, score);

            if (dead) {
                state = STATE_GAMEOVER;
                sfx_crash();
                hud_puts(0, "CRASH! SC:0000  ST! ");
                hud_put_num4(10, score);
            }
        } else {
            if (pressed & (J_START | J_A)) {
                initrand(DIV_REG);
                state = STATE_PLAYING;
                bird_y_fp = 56 << 4;
                vel_y = -34;
                score = 0;
                reset_pipes();
                hud_puts(0, "SCORE:0000          ");
                sfx_blip();
            }
        }
        vsync();
    }
}
