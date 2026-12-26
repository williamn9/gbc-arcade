#include "common.h"

/* --------------------------------------------------------------------------
 * 2. STAR BLASTER - GBC Vertical Space Shooter
 * Controls: D-Pad Move, A/B Fire Laser, Start Begin/Restart
 * -------------------------------------------------------------------------- */
#define STATE_TITLE    0
#define STATE_PLAYING  1
#define STATE_GAMEOVER 2

#define MAX_BULLETS 4
#define MAX_ENEMIES 5

static const uint8_t space_tiles[] = {
    /* 0: Deep Space */
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    /* 1: Small Star */
    0x00,0x00,0x00,0x00,0x08,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    /* 2: Bright Twinkle Star */
    0x00,0x00,0x00,0x10,0x10,0x38,0x00,0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

static const uint8_t spr_tiles[] = {
    /* 0: Player Ship (8x8 sleek fighter) */
    0x18,0x18,0x18,0x18,0x3C,0x24,0x7E,0x5A,0xFF,0xBD,0xFF,0x99,0x66,0x42,0x24,0x00,
    /* 1: Laser Bolt */
    0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x00,0x18,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    /* 2: Alien Fighter */
    0x42,0x00,0x24,0x24,0x7E,0x3C,0xDB,0xFF,0xFF,0xFF,0x7E,0x42,0x24,0x24,0x42,0x00,
    /* 3: Alien Saucer */
    0x18,0x00,0x3C,0x18,0x7E,0x3C,0xFF,0xDB,0xFF,0xFF,0x7E,0x3C,0x24,0x00,0x00,0x00,
};

static const palette_color_t bkg_pal[] = {
    RGB(1,1,4),    RGB(12,14,22), RGB(26,28,31), RGB(31,31,31),
    RGB(1,1,4),    RGB(18,12,24), RGB(28,18,31), RGB(31,31,31),
    RGB(1,1,4),    RGB(8,18,22),  RGB(18,28,31), RGB(31,31,31),
    RGB(10,31,31), RGB(20,24,31), RGB(6,8,16),   RGB(2,2,8),
};

static const palette_color_t spr_pal[] = {
    /* 0: Player Cyan/White Ship */
    RGB(0,0,0), RGB(8,28,31),  RGB(31,31,31), RGB(31,12,4),
    /* 1: Plasma Yellow Laser */
    RGB(0,0,0), RGB(31,30,6),  RGB(31,16,2),  RGB(31,31,31),
    /* 2: Alien Magenta/Pink */
    RGB(0,0,0), RGB(31,6,18),  RGB(31,20,28), RGB(31,30,6),
    /* 3: Alien Lime/Green */
    RGB(0,0,0), RGB(6,30,10),  RGB(22,31,14), RGB(31,8,4),
};

typedef struct { int16_t x, y; uint8_t active; } Bullet;
typedef struct { int16_t x, y; int8_t vx; uint8_t active, kind; } Enemy;

static Bullet bullets[MAX_BULLETS];
static Enemy enemies[MAX_ENEMIES];

static void spawn_enemy(uint8_t i, int16_t sy) {
    enemies[i].x = 12 + (((uint8_t)rand()) % 136);
    enemies[i].y = sy;
    enemies[i].kind = ((uint8_t)rand()) & 1;
    enemies[i].vx = (enemies[i].kind) ? ((((uint8_t)rand()) & 1) ? 1 : -1) : 0;
    enemies[i].active = 1;
    set_sprite_tile(6 + i, 2 + enemies[i].kind);
    set_sprite_prop(6 + i, 2 + enemies[i].kind);
}

void main(void) {
    DISPLAY_OFF;
    SPRITES_8x8;
    set_bkg_palette(0, 4, bkg_pal);
    set_sprite_palette(0, 4, spr_pal);
    set_bkg_data(0, 3, space_tiles);
    load_common_font();
    set_sprite_data(0, 4, spr_tiles);

    /* Starfield background */
    initrand(42);
    uint8_t row_t[20], row_a[20];
    for (uint8_t y = 0; y < 32; y++) {
        for (uint8_t x = 0; x < 20; x++) {
            uint8_t r = (uint8_t)rand();
            if (r < 12)      row_t[x] = 2;
            else if (r < 34) row_t[x] = 1;
            else             row_t[x] = 0;
            row_a[x] = r % 3;
        }
        VBK_REG = 1; set_bkg_tiles(0, y, 20, 1, row_a);
        VBK_REG = 0; set_bkg_tiles(0, y, 20, 1, row_t);
    }

    hud_init_bottom(3);
    set_sprite_tile(0, 0); set_sprite_prop(0, 0);
    for (uint8_t i = 0; i < MAX_BULLETS; i++) {
        set_sprite_tile(1 + i, 1); set_sprite_prop(1 + i, 1);
        move_sprite(1 + i, 0, 0);
        bullets[i].active = 0;
    }
    for (uint8_t i = 0; i < MAX_ENEMIES; i++) {
        move_sprite(6 + i, 0, 0);
        enemies[i].active = 0;
    }

    sound_init();
    SHOW_BKG; SHOW_WIN; SHOW_SPRITES;
    DISPLAY_ON;

    uint8_t state = STATE_TITLE, scroll_y = 0, prev_joy = 0, cooldown = 0, lives = 3, invuln = 0;
    int16_t px = 76, py = 114;
    uint16_t score = 0;
    hud_puts(0, "STAR BLASTER  ST!   ");

    while (1) {
        uint8_t joy = joypad();
        uint8_t pressed = joy & ~prev_joy;
        prev_joy = joy;
        scroll_y -= 1;
        SCY_REG = scroll_y;

        if (state == STATE_TITLE) {
            move_sprite(0, (uint8_t)(px + 8), (uint8_t)(py + 16));
            if (pressed & (J_START | J_A)) {
                initrand(DIV_REG);
                state = STATE_PLAYING; px = 76; py = 114; score = 0; lives = 3; invuln = 0;
                for (uint8_t i = 0; i < MAX_BULLETS; i++) { bullets[i].active = 0; move_sprite(1 + i, 0, 0); }
                for (uint8_t i = 0; i < MAX_ENEMIES; i++) spawn_enemy(i, -12 - (int16_t)i * 28);
                hud_puts(0, "SC:0000      HP:3   ");
                sfx_blip();
            }
        } else if (state == STATE_PLAYING) {
            if (joy & J_LEFT)  px -= 2;
            if (joy & J_RIGHT) px += 2;
            if (joy & J_UP)    py -= 2;
            if (joy & J_DOWN)  py += 2;
            if (px < 4)   px = 4;
            if (px > 148) px = 148;
            if (py < 40)  py = 40;
            if (py > 124) py = 124;

            if (cooldown > 0) cooldown--;
            if ((joy & (J_A | J_B)) && cooldown == 0) {
                for (uint8_t i = 0; i < MAX_BULLETS; i++) {
                    if (!bullets[i].active) {
                        bullets[i].active = 1;
                        bullets[i].x = px;
                        bullets[i].y = py - 6;
                        cooldown = 9;
                        sfx_laser();
                        break;
                    }
                }
            }

            /* Update bullets */
            for (uint8_t i = 0; i < MAX_BULLETS; i++) {
                if (bullets[i].active) {
                    bullets[i].y -= 4;
                    if (bullets[i].y < -8) {
                        bullets[i].active = 0;
                        move_sprite(1 + i, 0, 0);
                    } else {
                        move_sprite(1 + i, (uint8_t)(bullets[i].x + 8), (uint8_t)(bullets[i].y + 16));
                    }
                }
            }

            /* Update enemies */
            if (invuln > 0) invuln--;
            uint8_t fall_spd = 1 + (uint8_t)(score / 300);
            if (fall_spd > 3) fall_spd = 3;

            for (uint8_t i = 0; i < MAX_ENEMIES; i++) {
                enemies[i].y += fall_spd;
                enemies[i].x += enemies[i].vx;
                if (enemies[i].x < 6 || enemies[i].x > 146) enemies[i].vx = -enemies[i].vx;
                if (enemies[i].y > 136) {
                    spawn_enemy(i, -12);
                }

                /* Bullet collisions */
                for (uint8_t b = 0; b < MAX_BULLETS; b++) {
                    if (!bullets[b].active) continue;
                    int16_t dx = bullets[b].x - enemies[i].x; if (dx < 0) dx = -dx;
                    int16_t dy = bullets[b].y - enemies[i].y; if (dy < 0) dy = -dy;
                    if (dx < 8 && dy < 8) {
                        bullets[b].active = 0;
                        move_sprite(1 + b, 0, 0);
                        score += 10;
                        sfx_coin();
                        spawn_enemy(i, -16);
                        break;
                    }
                }

                /* Player collision */
                if (invuln == 0) {
                    int16_t dx = px - enemies[i].x; if (dx < 0) dx = -dx;
                    int16_t dy = py - enemies[i].y; if (dy < 0) dy = -dy;
                    if (dx < 7 && dy < 7) {
                        sfx_crash();
                        spawn_enemy(i, -20);
                        if (lives > 1) {
                            lives--;
                            invuln = 60;
                        } else {
                            lives = 0;
                            state = STATE_GAMEOVER;
                            hud_puts(0, "OVER! SC:0000   ST! ");
                            hud_put_num4(9, score);
                        }
                    }
                }
                move_sprite(6 + i, (uint8_t)(enemies[i].x + 8), (uint8_t)(enemies[i].y + 16));
            }

            if (invuln & 4) move_sprite(0, 0, 0);
            else move_sprite(0, (uint8_t)(px + 8), (uint8_t)(py + 16));

            if (state == STATE_PLAYING) {
                hud_put_num4(3, score);
                hud_put_num1(16, lives);
            }
        } else {
            move_sprite(0, 0, 0);
            if (pressed & (J_START | J_A)) {
                initrand(DIV_REG);
                state = STATE_PLAYING; px = 76; py = 114; score = 0; lives = 3; invuln = 0;
                for (uint8_t i = 0; i < MAX_BULLETS; i++) { bullets[i].active = 0; move_sprite(1 + i, 0, 0); }
                for (uint8_t i = 0; i < MAX_ENEMIES; i++) spawn_enemy(i, -12 - (int16_t)i * 28);
                hud_puts(0, "SC:0000      HP:3   ");
                sfx_blip();
            }
        }
        vsync();
    }
}
