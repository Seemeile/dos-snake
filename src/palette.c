#include <pc.h> /* outportb */
#include "palette.h"

static const unsigned char palette_rgb[PALETTE_NUM_COLORS][3] = {
		{0xff, 0xf5, 0xde}, /* #fff5de */
		{0xe0, 0xeb, 0x8d}, /* #e0eb8d */
		{0xba, 0xd4, 0x51}, /* #bad451 */
		{0x54, 0x9c, 0x5d}, /* #549c5d */
		{0x50, 0x7a, 0x74}, /* #507a74 */
		{0x3d, 0x57, 0x5c}, /* #3d575c */
		{0x2f, 0x38, 0x47}, /* #2f3847 */
		{0x1b, 0x10, 0x1f}, /* #1b101f */
};

void set_palette_entry(int index, unsigned char r, unsigned char g, unsigned char b) {
	outportb(0x3c8, index);  /* DAC write index register */
	outportb(0x3c9, r >> 2); /* standard VGA DAC is 6 bits per channel */
	outportb(0x3c9, g >> 2);
	outportb(0x3c9, b >> 2);
}

void init_palette(void) {
	int i;
	for (i = 0; i < PALETTE_NUM_COLORS; i++) {
		set_palette_entry(i, palette_rgb[i][0], palette_rgb[i][1], palette_rgb[i][2]);
	}
}
