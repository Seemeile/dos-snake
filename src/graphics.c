#include <sys/farptr.h>
#include <go32.h>   /* _dos_ds */
#include <string.h> /* memset */
#include "font16x16.h"
#include "graphics.h"
#include "palette.h"

void clear_screen() {
	draw_rectFull(0, 0, 320, 200, PAL_NEAR_BLACK);
}

void draw_rect(int x, int y, int w, int h, unsigned char color) {
	int i, j;
	for (j = 0; j < h; j++) {
		for (i = 0; i < w; i++) {
			if (j == 0 || i == 0 || j == h - 1 || i == w - 1) {
				_farpokeb(_dos_ds, 0xa0000 + (x + i) + (y + j) * 320, color);
			}
		}
	}
}

void draw_rectFull(int x, int y, int w, int h, unsigned char color) {
	static unsigned char row[320];
	int j;
	memset(row, color, w);
	for (j = 0; j < h; j++) {
		// copy row buffer color to framebuffer target address at once
		dosmemput(row, w, 0xa0000 + x + (y + j) * 320);
	}
}

void draw_char(int x, int y, char c, unsigned char color, int scale) {
	const unsigned short *glyph;
	int row, col;
	if ((unsigned char) c - 32 >= 96) {
		c = ' ';
	}
	glyph = font16x16[(unsigned char) c - 32];
	for (row = 0; row < 16; row++) {
		unsigned short bits = glyph[row];
		if (!bits) {
			continue;
		}
		for (col = 0; col < 16; col++) {
			if (bits & (0x8000 >> col)) {
				int dx, dy;
				for (dy = 0; dy < scale; dy++) {
					for (dx = 0; dx < scale; dx++) {
						_farpokeb(_dos_ds,
								  0xa0000 + (x + col * scale + dx) + (y + row * scale + dy) * 320,
								  color);
					}
				}
			}
		}
	}
}

void draw_text(int x, int y, const char *s, unsigned char color, int scale) {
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