#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../../../commands/jobs.h"
#include "../job.h"
#include "utils.h"

jobs_data *get_jobs_data(void) {
  jobs_data *jobs_data_res = calloc(1, sizeof(jobs_data));

  char *resolved_jobs_file_path = resolve_path(JOBS_FILE_PATH);
  FILE *jobs_file = fopen(resolved_jobs_file_path, "a+");
  rewind(jobs_file);

  char job_numbers_str[BUFSIZ];
  if (!fgets(job_numbers_str, BUFSIZ, jobs_file)) {
    free(resolved_jobs_file_path);
    fclose(jobs_file);
    return jobs_data_res;
  };
  job_numbers_str[strcspn(job_numbers_str, "\n")] = '\0';

  char *current_job_number, *remaining_job_numbers;
  if ((current_job_number =
           strtok_r(job_numbers_str, ",", &remaining_job_numbers))) {
    jobs_data_res->numbers.values =
        realloc(jobs_data_res->numbers.values,
                (jobs_data_res->numbers.length + 1) * sizeof(char *));
    jobs_data_res->numbers.values[jobs_data_res->numbers.length++] =
        strdup(current_job_number);

    while ((current_job_number = strtok_r(NULL, ",", &remaining_job_numbers))) {
      jobs_data_res->numbers.values =
          realloc(jobs_data_res->numbers.values,
                  (jobs_data_res->numbers.length + 1) * sizeof(char *));
      jobs_data_res->numbers.values[jobs_data_res->numbers.length++] =
          strdup(current_job_number);
    }
  }

  char job_entry_str[BUFSIZ];
  while (fgets(job_entry_str, BUFSIZ, jobs_file)) {
    job_entry_str[strcspn(job_entry_str, "\n")] = '\0';
    jobs_data_res->entries.values =
        realloc(jobs_data_res->entries.values,
                (jobs_data_res->entries.length + 1) * sizeof(char *));
    jobs_data_res->entries.values[jobs_data_res->entries.length++] =
        strdup(job_entry_str);
  }

  if (jobs_data_res->numbers.length != jobs_data_res->entries.length) {
    rewind(jobs_file);
    ftruncate(fileno(jobs_file), 0);

    free_jobs_data(jobs_data_res);
    jobs_data_res = calloc(1, sizeof(jobs_data));

    printf("Error! Job numbers and job entries length do not match.");
  }

  free(resolved_jobs_file_path);
  fclose(jobs_file);
  return jobs_data_res;
}