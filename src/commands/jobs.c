#include <stdio.h>
#include <stdlib.h>

#include "commands.h"
#include "jobs.h"

__attribute__((constructor)) void reset_jobs(void) {
  char *jobs_file_path = resolve_path(JOBS_FILE_PATH);
  fclose(fopen(jobs_file_path, "w+"));
  free(jobs_file_path);
}

void handle_jobs_command(void) {
  char *jobs_file_path = resolve_path(JOBS_FILE_PATH);
  FILE *jobs_file = fopen(jobs_file_path, "r");
  char job_entry[BUFSIZ];
  fgets(job_entry, BUFSIZ, jobs_file);
  while (fgets(job_entry, BUFSIZ, jobs_file)) {
    printf("%s", job_entry);
  }
  fclose(jobs_file);
  free(jobs_file_path);

  return;
}