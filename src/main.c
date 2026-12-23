#include <bios.h>
#include <dpmi.h>
#include "graphics.h"

#define GDB_IMPLEMENTATION
#include "gdbstub.h"

void set_video_mode(int mode) {
	__dpmi_regs regs = {0};
	regs.x.ax = mode;
	__dpmi_int(0x10, &regs);
}


int main(void) {
	gdb_start();

	// Go mode 0x13!
	set_video_mode(0x13);

	draw_text(250, 10, "Snake", 15, 1);

	// Draw 200 pixels each iteration until a key is pressed
	while (!kbhit()) {
		draw_rect(30, 3, 30, 30, 3);

		// Set a GDB checkpoint, needed to receive interrupt commands
		// from the debugger. You should do this in all your game loops.
		gdb_checkpoint();
	}

	return 0;
}