#include <dirent.h>
#include <stdlib.h>

void free_dirent_struct(struct dirent **dirent_struct, int entry_count) {
  if (entry_count > -1) {
    while (entry_count--) {
      free(dirent_struct[entry_count]);
    }
    free(dirent_struct);
  }
}