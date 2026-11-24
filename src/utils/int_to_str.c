#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"

str_data int_to_str(int number) {
  char *int_str = calloc(BUFSIZ, sizeof(char));
  sprintf(int_str, "%d", number);

  return (str_data){
      .length = strlen(int_str),
      .name = int_str,
  };
}