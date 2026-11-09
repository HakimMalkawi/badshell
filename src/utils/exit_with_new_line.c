#include <stdio.h>
#include <stdlib.h>

#include "utils.h"

[[noreturn]] void exit_with_new_line(void) {
  printf("\n");
  exit(0);
}
