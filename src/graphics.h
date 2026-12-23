#pragma once

void clear_screen();
void draw_rect(int x, int y, int w, int h, unsigned char color);
void draw_rectFull(int x, int y, int w, int h, unsigned char color);
void draw_char(int x, int y, char c, unsigned char color, int scale);
void draw_text(int x, int y, const char *s, unsigned char color, int scale);