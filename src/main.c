#include <bios.h>
#include <dos.h>
#include <dpmi.h>
#include <keys.h>
#include "graphics.h"
#include "palette.h"
#include "player.h"

#define GDB_IMPLEMENTATION
#include "gdbstub.h"

void set_video_mode(int mode) {
	__dpmi_regs regs = {0};
	regs.x.ax = mode;
	__dpmi_int(0x10, &regs);
}

void draw(Player *player) {
	draw_rectFull(1, 1, 248, 198, PAL_NEAR_BLACK);
	draw_rect(0, 0, 250, 200, PAL_DARK_TEAL);
	draw_rect(player->bodyParts[0].x * 10, player->bodyParts[0].y * 10, 10, 10, PAL_CREAM);
}

void update(Player *player, int direction) {
	head_to(player, direction);
	move(player);
}

int main(void) {
	gdb_start();// debugger

	// mode 13, 256 colors
	set_video_mode(0x13);
	init_palette();

	clear_screen();
	draw_text(252, 10, "Snake", PAL_CREAM, 1);

	Player snake;
	int running = true;
	int direction = DIRECTION_RIGHT;

	init_player(&snake, 0, 0);

	while (running) {
		while (kbhit()) {
			switch (getxkey()) {
				case K_Escape: {
					running = false;
					break;
				}
				case K_EUp: {
					direction = DIRECTION_UP;
					break;
				}
				case K_EDown: {
					direction = DIRECTION_DOWN;
					break;
				}
				case K_ELeft: {
					direction = DIRECTION_LEFT;
					break;
				}
				case K_ERight: {
					direction = DIRECTION_RIGHT;
					break;
				}
			}
		}
		update(&snake, direction);
		draw(&snake);
		gdb_checkpoint();// debugger
		delay(300);
	}
	return 0;
}