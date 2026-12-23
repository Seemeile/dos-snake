#pragma once

#define PALETTE_NUM_COLORS 8

enum {
	PAL_CREAM = 0,        /* #fff5de */
	PAL_LIGHT_GREEN = 1,  /* #e0eb8d */
	PAL_YELLOW_GREEN = 2, /* #bad451 */
	PAL_GREEN = 3,        /* #549c5d */
	PAL_TEAL = 4,         /* #507a74 */
	PAL_DARK_TEAL = 5,    /* #3d575c */
	PAL_DARK_SLATE = 6,   /* #2f3847 */
	PAL_NEAR_BLACK = 7,   /* #1b101f */
};

/* Writes one entry into the VGA DAC. r/g/b are 0..255 */
void set_palette_entry(int index, unsigned char r, unsigned char g, unsigned char b);

/* Loads the palette into DAC entries 0..7 */
void init_palette(void);