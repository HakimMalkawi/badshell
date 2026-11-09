#pragma once

#include <stdio.h>

typedef const enum {
  ENTER = 13,
  NEWLINE = 10,
  BACKSPACE = 127,
  TAB = 9,
  CTRL_C = 3,
  CMD_LEFT = 1,
  CMD_RIGHT = 5,
  ESCAPE_INTRODUCER = 27,
} key_codes;

typedef const enum {
  ARROW_INTRODUCER = 91,
  UP = 65,
  DOWN = 66,
  RIGHT = 67,
  LEFT = 68,
} arrow_codes;

typedef const enum {
  OPT_LEFT = 98,
  OPT_RIGHT = 102,
} jump_navigation_codes;

typedef struct {
  char buffer[BUFSIZ];
  size_t length;
  char current_char;
  unsigned int cursor_position;
} input_data;
