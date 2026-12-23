#pragma once

enum {
	DIRECTION_UP = 0,
	DIRECTION_DOWN = 1,
	DIRECTION_LEFT = 2,
	DIRECTION_RIGHT = 3
};

#define MAX_BODY_PARTS 256

typedef struct {
	int x;
	int y;
} Position;

typedef struct {
	Position bodyParts[MAX_BODY_PARTS];// [0] = head
	int bodyPartsCount;
	int direction;
} Player;

void init_player(Player *self, int x, int y);
void head_to(Player *self, int direction);
void eat(Player *self);
void move(Player *self);