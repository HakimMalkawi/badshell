#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "../../../commands/jobs.h"
#include "../job.h"
#include "utils.h"

void write_jobs(jobs_data *jobs_data) {
  str_data job_numbers_str = arr_to_str(jobs_data->numbers, ",");
  job_numbers_str.name =
      realloc(job_numbers_str.name, (++job_numbers_str.length) + 1);
  job_numbers_str.name[job_numbers_str.length - 1] = '\n';
  job_numbers_str.name[job_numbers_str.length] = '\0';
  str_data job_entries_str = arr_to_str(jobs_data->entries, "\n");

  char *resolved_jobs_file_path = resolve_path(JOBS_FILE_PATH);
  FILE *job_file = fopen(resolved_jobs_file_path, "w+");
  fwrite(job_numbers_str.name, job_numbers_str.length, 1, job_file);
  fwrite(job_entries_str.name, job_entries_str.length, 1, job_file);

  free(job_numbers_str.name);
  free(job_entries_str.name);
  free(resolved_jobs_file_path);
  fclose(job_file);
}