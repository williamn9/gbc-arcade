#include "common.h"

/* --------------------------------------------------------------------------
 * 1. TURBO RUN - GBC Highway Arcade Racer
 * -------------------------------------------------------------------------- */
#define TILE_GRASS       0
#define TILE_TREE        1
#define TILE_CURB_RED    2
#define TILE_CURB_WHT    3
#define TILE_ROAD        4
#define TILE_ROAD_DASH   5

#define STATE_TITLE    0
#define STATE_PLAYING  1
#define STATE_GAMEOVER 2

#define ROAD_MIN_X 34
#define ROAD_MAX_X 110
#define PLAYER_Y   108
#define NUM_TRAFFIC 3

static const uint8_t bkg_tiles[] = {
    /* 0: Grass */
    0x00,0x00,0x00,0x00,0x10,0x00,0x00,0x00,0x00,0x00,0x02,0x00,0x00,0x00,0x00,0x00,
    /* 1: Tree */
    0x3C,0x18,0x7E,0x3C,0xFF,0x7E,0xFF,0x7E,0x7E,0x3C,0x3C,0x18,0x18,0x18,0x18,0x18,
    /* 2: Red Curb */
    0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,
    /* 3: White Curb */
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    /* 4: Asphalt */
    0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,
    /* 5: Asphalt with lane dash */
    0x00,0x7F,0x00,0x7F,0x00,0x7F,0x00,0x7F,0x00,0x7F,0x00,0x7F,0x00,0xFF,0x00,0xFF,
};

static const uint8_t car_tiles[] = {
    0x07,0x07,0x0F,0x08,0x1F,0x10,0x3F,0x30,0x3F,0x30,0x3F,0x33,0x1F,0x17,0x1F,0x17,
    0xE0,0xE0,0xF0,0x10,0xF8,0x08,0xFC,0x0C,0xFC,0x0C,0xFC,0xCC,0xF8,0xE8,0xF8,0xE8,
    0x1F,0x13,0x1F,0x10,0x3F,0x30,0x3F,0x30,0x3F,0x30,0x1F,0x10,0x0F,0x0B,0x07,0x07,
    0xF8,0xC8,0xF8,0x08,0xFC,0x0C,0xFC,0x0C,0xFC,0x0C,0xF8,0x08,0xF0,0xD0,0xE0,0xE0,
};

static const palette_color_t bkg_pal[] = {
    RGB(10,22,8),  RGB(6,16,5),   RGB(3,10,3),   RGB(2,5,2),
    RGB(31,31,31), RGB(28,4,4),   RGB(18,2,2),   RGB(4,4,4),
    RGB(31,27,6),  RGB(14,14,16), RGB(9,9,11),   RGB(4,4,5),
    RGB(31,29,8),  RGB(20,20,28), RGB(8,10,18),  RGB(2,3,8),
};

static const palette_color_t spr_pal[] = {
    RGB(0,0,0), RGB(30,4,4),  RGB(24,30,31), RGB(2,2,3),
    RGB(0,0,0), RGB(6,14,30), RGB(26,29,31), RGB(2,2,3),
    RGB(0,0,0), RGB(31,24,2), RGB(24,29,31), RGB(2,2,3),
    RGB(0,0,0), RGB(5,25,10), RGB(26,31,28), RGB(2,2,3),
};

static void setup_car(uint8_t base, uint8_t pal) {
    for (uint8_t i = 0; i < 4; i++) {
        set_sprite_tile(base + i, i);
        set_sprite_prop(base + i, pal);
    }
}

static void move_car(uint8_t base, int16_t sx, int16_t sy) {
    if (sy < -16 || sy > 136) {
        for (uint8_t i = 0; i < 4; i++) move_sprite(base + i, 0, 0);
        return;
    }
    uint8_t ox = (uint8_t)(sx + 8);
    uint8_t oy = (uint8_t)(sy + 16);
    move_sprite(base + 0, ox,     oy);
    move_sprite(base + 1, ox + 8, oy);
    move_sprite(base + 2, ox,     oy + 8);
    move_sprite(base + 3, ox + 8, oy + 8);
}

typedef struct { int16_t x; int16_t y; uint8_t pal; } TrafficCar;
static const uint8_t lane_x[3] = { 40, 72, 104 };
static TrafficCar traffic[NUM_TRAFFIC];

static void spawn_traffic(uint8_t idx, int16_t sy) {
    traffic[idx].x = lane_x[((uint8_t)rand()) % 3];
    traffic[idx].y = sy;
    traffic[idx].pal = 1 + (idx % 3);
    setup_car(4 + idx * 4, traffic[idx].pal);
}

void main(void) {
    DISPLAY_OFF;
    SPRITES_8x8;
    set_bkg_palette(0, 4, bkg_pal);
    set_sprite_palette(0, 4, spr_pal);
    set_bkg_data(0, 6, bkg_tiles);
    load_common_font();
    set_sprite_data(0, 4, car_tiles);

    uint8_t row_t[20], row_a[20];
    for (uint8_t y = 0; y < 32; y++) {
        uint8_t rc = ((y >> 1) & 1);
        uint8_t ds = ((y & 3) < 2);
        for (uint8_t x = 0; x < 20; x++) {
            if (x < 3 || x > 16) {
                row_t[x] = ((y % 4 == 1) && ((x == 1 && (y & 4)) || (x == 18 && !(y & 4)))) ? TILE_TREE : TILE_GRASS;
                row_a[x] = 0;
            } else if (x == 3 || x == 16) {
                row_t[x] = rc ? TILE_CURB_RED : TILE_CURB_WHT;
                row_a[x] = 1;
            } else {
                row_t[x] = ((x == 8 || x == 12) && ds) ? TILE_ROAD_DASH : TILE_ROAD;
                row_a[x] = 2;
            }
        }
        VBK_REG = 1; set_bkg_tiles(0, y, 20, 1, row_a);
        VBK_REG = 0; set_bkg_tiles(0, y, 20, 1, row_t);
    }

    hud_init_bottom(3);
    setup_car(0, 0);
    sound_init();
    SHOW_BKG; SHOW_WIN; SHOW_SPRITES;
    DISPLAY_ON;

    uint8_t state = STATE_TITLE, scroll_y = 0, frame = 0, prev_joy = 0, blink = 0;
    int16_t px = 72;
    uint16_t score = 0;
    for (uint8_t i = 0; i < NUM_TRAFFIC; i++) move_car(4 + i * 4, 0, -32);
    hud_puts(0, "TURBO RUN  PRESS ST ");

    while (1) {
        uint8_t joy = joypad();
        uint8_t pressed = joy & ~prev_joy;
        prev_joy = joy;
        frame++;

        if (state == STATE_TITLE) {
            scroll_y -= 2; SCY_REG = scroll_y;
            move_car(0, px, PLAYER_Y);
            if (pressed & (J_START | J_A)) {
                initrand(DIV_REG);
                state = STATE_PLAYING; px = 72; score = 0;
                for (uint8_t i = 0; i < NUM_TRAFFIC; i++) spawn_traffic(i, -24 - (int16_t)i * 56);
                hud_puts(0, "SC:0000     SPD:120 ");
                sfx_blip();
            }
        } else if (state == STATE_PLAYING) {
            uint8_t spd = 3 + (uint8_t)(score / 250);
            if (spd > 6) spd = 6;
            if (joy & (J_A | J_UP))   spd += 2;
            if (joy & (J_B | J_DOWN)) { if (spd > 2) spd -= 1; }
            if (joy & J_LEFT)  px -= 2;
            if (joy & J_RIGHT) px += 2;
            if (px < ROAD_MIN_X) px = ROAD_MIN_X;
            if (px > ROAD_MAX_X) px = ROAD_MAX_X;

            scroll_y -= spd; SCY_REG = scroll_y;
            if ((frame & 3) == 0) score += (spd >> 1);

            uint8_t hit = 0;
            for (uint8_t i = 0; i < NUM_TRAFFIC; i++) {
                traffic[i].y += (int16_t)(spd - 1);
                if (traffic[i].y > 140) {
                    score += 10; sfx_coin();
                    int16_t min_y = 0;
                    for (uint8_t j = 0; j < NUM_TRAFFIC; j++)
                        if (j != i && traffic[j].y < min_y) min_y = traffic[j].y;
                    int16_t ny = min_y - 52 - (((uint8_t)rand()) & 15);
                    if (ny > -24) ny = -24;
                    spawn_traffic(i, ny);
                }
                move_car(4 + i * 4, traffic[i].x, traffic[i].y);
                int16_t dx = px - traffic[i].x; if (dx < 0) dx = -dx;
                int16_t dy = PLAYER_Y - traffic[i].y; if (dy < 0) dy = -dy;
                if (dx < 12 && dy < 13) hit = 1;
            }
            move_car(0, px, PLAYER_Y);
            hud_put_num4(3, score);
            hud_put_num3(16, (uint16_t)spd * 35);

            if (hit) {
                state = STATE_GAMEOVER; blink = 0; sfx_crash();
                hud_puts(0, "CRASH! SC:0000  ST! ");
                hud_put_num4(10, score);
            }
        } else {
            blink++;
            move_car(0, px, (blink & 8) ? PLAYER_Y : -32);
            if (pressed & (J_START | J_A)) {
                initrand(DIV_REG);
                state = STATE_PLAYING; px = 72; score = 0;
                for (uint8_t i = 0; i < NUM_TRAFFIC; i++) spawn_traffic(i, -24 - (int16_t)i * 56);
                hud_puts(0, "SC:0000     SPD:120 ");
                sfx_blip();
            }
        }
        vsync();
    }
}
