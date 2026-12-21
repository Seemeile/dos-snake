#include <bios.h>
#include <dpmi.h>
#include <sys/farptr.h>
#include <go32.h> /* _dos_ds */
#include <stdlib.h>
#include "font16x16.h"

#define GDB_IMPLEMENTATION
#include "gdbstub.h"

void set_video_mode(int mode) {
	__dpmi_regs regs = {0};
	regs.x.ax = mode;
	__dpmi_int(0x10, &regs);
}

static void fill_rect(int x, int y, int w, int h, unsigned char color) {
	int i, j;
	for (j = 0; j < h; j++)
		for (i = 0; i < w; i++)
			_farpokeb(_dos_ds, 0xa0000 + (x + i) + (y + j) * 320, color);
}

static void draw_char(int x, int y, char c, unsigned char color, int scale) {
	const unsigned short *glyph;
	int row, col;
	if ((unsigned char) c - 32 >= 96)
		c = ' ';
	glyph = font16x16[(unsigned char) c - 32];
	for (row = 0; row < 16; row++) {
		unsigned short bits = glyph[row];
		if (!bits)
			continue;
		for (col = 0; col < 16; col++) {
			if (bits & (0x8000 >> col)) {
				int dx, dy;
				for (dy = 0; dy < scale; dy++)
					for (dx = 0; dx < scale; dx++)
						_farpokeb(_dos_ds,
								  0xa0000 + (x + col * scale + dx) + (y + row * scale + dy) * 320,
								  color);
			}
		}
	}
}

static void draw_text(int x, int y, const char *s, unsigned char color, int scale) {
	const char *p;
	int cx = x;
	for (p = s; *p; p++) {
		draw_char(cx, y, *p, color, scale);
		// Glyph cells are 16 px wide but the ink is at most 10 px wide, so
		// advancing the full cell would leave ~6 px of dead space between
		// characters. 12 keeps a ~2 px gap between the widest glyphs.
		cx += 12 * scale;
	}
}

int main(void) {
	gdb_start();

	// Go mode 0x13!
	set_video_mode(0x13);

	draw_text(250, 10, "Snake", 15, 1);

	// Draw 200 pixels each iteration until a key is pressed
	while (!kbhit()) {
		for (int i = 0; i < 200; i++) {
			int x = rand() % 240;
			int y = rand() % 200;
			int color = rand() % 255;
			_farpokeb(_dos_ds, 0xa0000 + x + y * 320, color);
		}

		// Set a GDB checkpoint, needed to receive interrupt commands
		// from the debugger. You should do this in all your game loops.
		gdb_checkpoint();
	}

	return 0;
}