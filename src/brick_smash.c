#include "common.h"

/* --------------------------------------------------------------------------
 * 3. BRICK SMASH - GBC Neon Brick Breaker
 * Controls: D-Pad Left/Right Move Paddle, A/Start Launch / Restart
 * -------------------------------------------------------------------------- */
#define STATE_TITLE    0
#define STATE_PLAYING  1
#define STATE_GAMEOVER 2

#define BRICK_ROWS 4
#define BRICK_COLS 8  /* Each brick = 2 tiles wide (cols 2..17) */

static const uint8_t bkg_tiles[] = {
    /* 0: Dark Grid BG */
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    /* 1: Brick Left Half */
    0xFF,0x00,0xFF,0x7F,0xFF,0x7F,0xFF,0x7F,0xFF,0x7F,0xFF,0x7F,0xFF,0xFF,0x00,0xFF,
    /* 2: Brick Right Half */
    0xFF,0x00,0xFE,0xFE,0xFE,0xFE,0xFE,0xFE,0xFE,0xFE,0xFE,0xFE,0xFF,0xFF,0x00,0xFF,
    /* 3: Side Wall */
    0x3C,0x7E,0x3C,0x7E,0x3C,0x7E,0x3C,0x7E,0x3C,0x7E,0x3C,0x7E,0x3C,0x7E,0x3C,0x7E,
};

static const uint8_t spr_tiles[] = {
    /* 0: Paddle Left */
    0x00,0x00,0x3F,0x3F,0x7F,0x40,0xFF,0x80,0xFF,0x80,0x7F,0x7F,0x3F,0x3F,0x00,0x00,
    /* 1: Paddle Mid */
    0x00,0x00,0xFF,0xFF,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0xFF,0xFF,0xFF,0x00,0x00,
    /* 2: Paddle Right */
    0x00,0x00,0xFC,0xFC,0xFE,0x02,0xFF,0x01,0xFF,0x01,0xFE,0xFE,0xFC,0xFC,0x00,0x00,
    /* 3: Ball (6x6) */
    0x00,0x00,0x3C,0x18,0x7E,0x3C,0x7E,0x3C,0x7E,0x3C,0x3C,0x18,0x00,0x00,0x00,0x00,
};

static const palette_color_t bkg_pal[] = {
    /* 0: BG & Pink Bricks */
    RGB(2,2,6),    RGB(31,8,16),  RGB(22,4,10),  RGB(10,12,20),
    /* 1: Orange Bricks */
    RGB(2,2,6),    RGB(31,18,4),  RGB(22,10,2),  RGB(10,12,20),
    /* 2: Lime Bricks */
    RGB(2,2,6),    RGB(8,30,10),  RGB(4,20,6),   RGB(10,12,20),
    /* 3: Cyan Bricks & HUD */
    RGB(8,30,31),  RGB(8,28,31),  RGB(4,18,22),  RGB(2,3,10),
};

static const palette_color_t spr_pal[] = {
    /* 0: Silver/Cyan Paddle */
    RGB(0,0,0), RGB(12,28,31), RGB(31,31,31), RGB(4,10,18),
    /* 1: Glowing Yellow Ball */
    RGB(0,0,0), RGB(31,30,8),  RGB(31,31,31), RGB(31,14,2),
};

static uint8_t bricks[BRICK_ROWS][BRICK_COLS];
static uint8_t bricks_left = 0;

static void reset_bricks(void) {
    bricks_left = BRICK_ROWS * BRICK_COLS;
    for (uint8_t r = 0; r < BRICK_ROWS; r++) {
        uint8_t y = 2 + r;
        for (uint8_t c = 0; c < BRICK_COLS; c++) {
            bricks[r][c] = 1;
            uint8_t x = 2 + c * 2;
            uint8_t t[2] = {1, 2};
            uint8_t a[2] = {r, r};
            VBK_REG = 1; set_bkg_tiles(x, y, 2, 1, a);
            VBK_REG = 0; set_bkg_tiles(x, y, 2, 1, t);
        }
    }
}

static void clear_brick(uint8_t r, uint8_t c) {
    bricks[r][c] = 0;
    bricks_left--;
    uint8_t x = 2 + c * 2;
    uint8_t y = 2 + r;
    uint8_t z[2] = {0, 0};
    VBK_REG = 1; set_bkg_tiles(x, y, 2, 1, z);
    VBK_REG = 0; set_bkg_tiles(x, y, 2, 1, z);
}

void main(void) {
    DISPLAY_OFF;
    SPRITES_8x8;
    set_bkg_palette(0, 4, bkg_pal);
    set_sprite_palette(0, 2, spr_pal);
    set_bkg_data(0, 4, bkg_tiles);
    load_common_font();
    set_sprite_data(0, 4, spr_tiles);

    /* Clear screen + side walls */
    uint8_t row_t[20], row_a[20];
    for (uint8_t y = 0; y < 18; y++) {
        for (uint8_t x = 0; x < 20; x++) {
            if (x == 0 || x == 19) { row_t[x] = 3; row_a[x] = 3; }
            else                   { row_t[x] = 0; row_a[x] = 0; }
        }
        VBK_REG = 1; set_bkg_tiles(0, y, 20, 1, row_a);
        VBK_REG = 0; set_bkg_tiles(0, y, 20, 1, row_t);
    }
    reset_bricks();
    hud_init_bottom(3);

    /* Paddle (3 sprites = 24px) & Ball (sprite 3) */
    set_sprite_tile(0, 0); set_sprite_prop(0, 0);
    set_sprite_tile(1, 1); set_sprite_prop(1, 0);
    set_sprite_tile(2, 2); set_sprite_prop(2, 0);
    set_sprite_tile(3, 3); set_sprite_prop(3, 1);

    sound_init();
    SHOW_BKG; SHOW_WIN; SHOW_SPRITES;
    DISPLAY_ON;

    uint8_t state = STATE_TITLE, prev_joy = 0, lives = 3;
    int16_t pad_x = 68;
    int16_t bx = 77, by = 110;
    int8_t vx = 1, vy = -2;
    uint16_t score = 0;
    hud_puts(0, "BRICK SMASH   ST!   ");

    while (1) {
        uint8_t joy = joypad();
        uint8_t pressed = joy & ~prev_joy;
        prev_joy = joy;

        if (state == STATE_TITLE) {
            move_sprite(0, (uint8_t)(pad_x + 8), 120 + 16);
            move_sprite(1, (uint8_t)(pad_x + 16), 120 + 16);
            move_sprite(2, (uint8_t)(pad_x + 24), 120 + 16);
            move_sprite(3, (uint8_t)(pad_x + 17), 112 + 16);
            if (pressed & (J_START | J_A)) {
                state = STATE_PLAYING; score = 0; lives = 3;
                pad_x = 68; bx = 77; by = 110; vx = 1; vy = -2;
                reset_bricks();
                hud_puts(0, "SC:0000     BALL:3  ");
                sfx_blip();
            }
        } else if (state == STATE_PLAYING) {
            if (joy & J_LEFT)  pad_x -= 3;
            if (joy & J_RIGHT) pad_x += 3;
            if (pad_x < 8)   pad_x = 8;
            if (pad_x > 128) pad_x = 128;

            bx += vx;
            by += vy;

            /* Wall bounces */
            if (bx <= 8)   { bx = 8;   vx = -vx; sfx_bounce(); }
            if (bx >= 146) { bx = 146; vx = -vx; sfx_bounce(); }
            if (by <= 2)   { by = 2;   vy = -vy; sfx_bounce(); }

            /* Paddle bounce */
            if (vy > 0 && by >= 114 && by <= 122 && (bx + 6) >= pad_x && bx <= (pad_x + 24)) {
                by = 114;
                vy = -2;
                int16_t hit_pos = (bx + 3) - (pad_x + 12);
                if (hit_pos < -5)      vx = -2;
                else if (hit_pos < 0)  vx = -1;
                else if (hit_pos <= 5) vx = 1;
                else                   vx = 2;
                sfx_bounce();
            }

            /* Brick collision */
            int16_t cx = bx + 3;
            int16_t cy = by + 3;
            if (cy >= 16 && cy < 48 && cx >= 16 && cx < 144) {
                uint8_t r = (uint8_t)((cy - 16) >> 3);
                uint8_t c = (uint8_t)((cx - 16) >> 4);
                if (r < BRICK_ROWS && c < BRICK_COLS && bricks[r][c]) {
                    clear_brick(r, c);
                    vy = -vy;
                    score += 10;
                    sfx_coin();
                    if (bricks_left == 0) {
                        score += 100;
                        reset_bricks();
                        bx = pad_x + 9; by = 110; vy = -2;
                        sfx_blip();
                    }
                }
            }

            /* Missed ball */
            if (by > 134) {
                sfx_crash();
                if (lives > 1) {
                    lives--;
                    bx = pad_x + 9; by = 110; vx = 1; vy = -2;
                } else {
                    lives = 0;
                    state = STATE_GAMEOVER;
                    hud_puts(0, "OVER! SC:0000   ST! ");
                    hud_put_num4(9, score);
                }
            }

            move_sprite(0, (uint8_t)(pad_x + 8),  120 + 16);
            move_sprite(1, (uint8_t)(pad_x + 16), 120 + 16);
            move_sprite(2, (uint8_t)(pad_x + 24), 120 + 16);
            move_sprite(3, (uint8_t)(bx + 8),     (uint8_t)(by + 16));

            if (state == STATE_PLAYING) {
                hud_put_num4(3, score);
                hud_put_num1(17, lives);
            }
        } else {
            move_sprite(3, 0, 0);
            if (pressed & (J_START | J_A)) {
                state = STATE_PLAYING; score = 0; lives = 3;
                pad_x = 68; bx = 77; by = 110; vx = 1; vy = -2;
                reset_bricks();
                hud_puts(0, "SC:0000     BALL:3  ");
                sfx_blip();
            }
        }
        vsync();
    }
}
