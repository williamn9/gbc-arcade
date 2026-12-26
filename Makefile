LCC = /Users/williamon9/gbdk/bin/lcc
CFLAGS = -Wm-yC -Isrc

ROMS = roms/turbo_run.gbc \
       roms/star_blaster.gbc \
       roms/brick_smash.gbc \
       roms/snake_byte.gbc \
       roms/sky_hopper.gbc \
       roms/meteor_dodge.gbc

all: roms $(ROMS)

roms:
	mkdir -p roms

roms/turbo_run.gbc: src/turbo_run.c src/common.h
	$(LCC) $(CFLAGS) -Wm-yn"TURBO RUN" -o $@ src/turbo_run.c

roms/star_blaster.gbc: src/star_blaster.c src/common.h
	$(LCC) $(CFLAGS) -Wm-yn"STAR BLASTER" -o $@ src/star_blaster.c

roms/brick_smash.gbc: src/brick_smash.c src/common.h
	$(LCC) $(CFLAGS) -Wm-yn"BRICK SMASH" -o $@ src/brick_smash.c

roms/snake_byte.gbc: src/snake_byte.c src/common.h
	$(LCC) $(CFLAGS) -Wm-yn"SNAKE BYTE" -o $@ src/snake_byte.c

roms/sky_hopper.gbc: src/sky_hopper.c src/common.h
	$(LCC) $(CFLAGS) -Wm-yn"SKY HOPPER" -o $@ src/sky_hopper.c

roms/meteor_dodge.gbc: src/meteor_dodge.c src/common.h
	$(LCC) $(CFLAGS) -Wm-yn"METEOR DODGE" -o $@ src/meteor_dodge.c

clean:
	rm -f roms/*.gbc roms/*.o roms/*.lst roms/*.map roms/*.noi roms/*.ihx roms/*.sym roms/*.cdb roms/*.adb roms/*.asm

.PHONY: all clean
