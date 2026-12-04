#include <stdio.h>
#include <stdlib.h>

#include "../handlers/job/utils/utils.h"
#include "commands.h"
#include "jobs.h"

__attribute__((constructor)) void reset_jobs(void) {
  char *jobs_file_path = resolve_path(JOBS_FILE_PATH);
  fclose(fopen(jobs_file_path, "w+"));
  free(jobs_file_path);
}

void handle_jobs_command(void) {
  reap_jobs(true);
  return;
}