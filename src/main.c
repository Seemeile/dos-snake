#include <bios.h>
#include <dos.h>
#include <dpmi.h>
#include <stdlib.h>
#include <keys.h>
#include "graphics.h"
#include "palette.h"

#define GDB_IMPLEMENTATION
#include "gdbstub.h"

void set_video_mode(int mode) {
	__dpmi_regs regs = {0};
	regs.x.ax = mode;
	__dpmi_int(0x10, &regs);
}

void update(void) {
	draw_rect(30, 3, 30, 30, rand() % PALETTE_NUM_COLORS);
}

int main(void) {
	gdb_start();// debugger

	// mode 13, 256 colors
	set_video_mode(0x13);
	init_palette();

	draw_rectFull(0, 0, 320, 200, PAL_NEAR_BLACK);
	draw_text(252, 10, "Snake", PAL_CREAM, 1);
	draw_rect(0, 0, 250, 200, PAL_DARK_TEAL);

	int running = true;

	while (running) {
		while (kbhit()) {
			int key = getxkey();
			switch (key) {
				case K_Escape: {
					running = false;
					break;
				}
				case K_Up: {
					/* todo */
					break;
				}
				case K_Down: {
					/* todo */
					break;
				}
				case K_Left: {
					/* todo */
					break;
				}
				case K_Right: {
					/* todo */
					break;
				}
			}
		}
		update();
		gdb_checkpoint();// debugger
		delay(300);
	}
	return 0;
}