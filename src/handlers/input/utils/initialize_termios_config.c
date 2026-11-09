#include <stdbool.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

static struct {
  struct termios config;
  bool has_backup;
} termios_backup = {
    .config = {},
    .has_backup = false,
};

void reset_termios_config(void) {
  tcsetattr(STDIN_FILENO, TCSANOW, &termios_backup.config);
}

void initialize_termios_config(struct termios *current_termios_config) {
  if (!termios_backup.has_backup) {
    tcgetattr(STDIN_FILENO, &termios_backup.config);
    termios_backup.has_backup = true;
  }

  *current_termios_config = termios_backup.config;
  atexit(&reset_termios_config);
  cfmakeraw(current_termios_config);
  current_termios_config->c_oflag |= OPOST | ONLCR;
  tcsetattr(STDIN_FILENO, TCSANOW, current_termios_config);
}