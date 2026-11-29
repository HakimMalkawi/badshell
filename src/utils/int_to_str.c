#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"

str_data int_to_str(int number) {
  str_data int_str = {
      .length = 0,
      .name = malloc(BUFSIZ * sizeof(char)),
  };
  sprintf(int_str.name, "%d", number);
  int_str.length = strlen(int_str.name);
  int_str.name = realloc(int_str.name, int_str.length * sizeof(char));

  return int_str;
}