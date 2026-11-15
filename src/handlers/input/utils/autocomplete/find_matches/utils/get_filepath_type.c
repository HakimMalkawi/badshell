#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include "utils.h"

int get_filepath_type(const char *filepath) {
  int result;
  int open_filepath = open(filepath, O_RDONLY);
  struct stat file_type;
  result = fstat(open_filepath, &file_type);
  if (result > -1) {
    result = S_ISDIR(file_type.st_mode) ? 1 : 0;
  }

  close(open_filepath);
  return result;
}