#include "player.h"

void init_player(Player *self, int x, int y) {
	self->direction = DIRECTION_RIGHT;
	self->bodyPartsCount = 1;
	self->bodyParts[0].x = x;
	self->bodyParts[0].y = y;
}

void head_to(Player *self, int direction) {
	self->direction = direction;
}

void eat(Player *self) {
	// todo
}

void move(Player *self) {
	for (int i = 0; i < self->bodyPartsCount; i++) {
		// move snake head
		if (i == 0) {
			switch (self->direction) {
				case DIRECTION_UP:
					self->bodyParts[0].y -= 1;
					break;
				case DIRECTION_DOWN:
					self->bodyParts[0].y += 1;
					break;
				case DIRECTION_LEFT:
					self->bodyParts[0].x -= 1;
					break;
				case DIRECTION_RIGHT:
					self->bodyParts[0].x += 1;
					break;
			}
			continue;
		}
		// shift body parts to follow the head
		self->bodyParts[i].x = self->bodyParts[i].x - 1;
		self->bodyParts[i].y = self->bodyParts[i].y - 1;
	}
}