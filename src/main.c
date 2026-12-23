#include <bios.h>
#include <dos.h>
#include <dpmi.h>
#include <stdlib.h>
#include <keys.h>
#include "graphics.h"

#define GDB_IMPLEMENTATION
#include "gdbstub.h"

void set_video_mode(int mode) {
	__dpmi_regs regs = {0};
	regs.x.ax = mode;
	__dpmi_int(0x10, &regs);
}

void update(void) {
	draw_rect(30, 3, 30, 30, rand() % 256);
}

int main(void) {
	gdb_start();// debugger

	// Go mode 0x13!
	set_video_mode(0x13);

	draw_text(250, 10, "Snake", 15, 1);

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