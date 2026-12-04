#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../../../commands/jobs.h"
#include "../job.h"
#include "utils.h"

void reap_jobs(bool print_all) {
  jobs_data *jobs_data = get_jobs_data();

  for (int index = 0; index < jobs_data->entries.length; index++) {
    char **job_entry = &jobs_data->entries.values[index];
    if (*job_entry == NULL) {
      continue;
    }

    int job_pid_len = strcspn(*job_entry, "~");
    char *job_pid_str = strndup(*job_entry, job_pid_len);

    int status;
    int wait_res = waitpid(atoll(job_pid_str), &status, WNOHANG);
    if (wait_res > 0 || (wait_res == -1 && errno == ECHILD)) {
      if (wait_res == -1 || WIFEXITED(status) || WIFSIGNALED(status)) {
        char *job_entry_dup = strdup(*job_entry);
        int job_entry_status_start_idx = strcspn(job_entry_dup, "R");
        int job_entry_status_end_idx = strcspn(job_entry_dup, "g");
        memset(job_entry_dup + job_entry_status_start_idx, ' ',
               (job_entry_status_end_idx - job_entry_status_start_idx) + 1);
        sprintf(job_entry_dup + job_entry_status_start_idx, "%s", "Done");
        job_entry_dup[strlen(job_entry_dup)] = ' ';
        job_entry_dup[strcspn(job_entry_dup, "&")] = '\0';
        printf("%s\n", job_entry_dup + strcspn(job_entry_dup, "~") + 1);
        free(job_entry_dup);

        (*job_entry)[strcspn(*job_entry, "+-")] = ' ';

        (*job_entry)[strcspn(*job_entry, "]")] = '\0';
        char *job_number_str = *job_entry + job_pid_len + 2;
        for (int index = 0; index < jobs_data->numbers.length; index++) {
          char **job_number = &jobs_data->numbers.values[index];
          if (*job_number == NULL) {
            continue;
          }

          if (!strcmp(job_number_str, *job_number)) {
            free(*job_number);
            *job_number = NULL;
          }
        }
        free(*job_entry);
        *job_entry = NULL;
      }
    } else if (print_all) {
      printf("%s\n", *job_entry + strcspn(*job_entry, "~") + 1);
    }

    free(job_pid_str);
  }

  int job_decorator_index = 1;
  char job_decorators[2] = "-+";
  for (int index = jobs_data->entries.length - 1; index >= 0; index--) {
    if (job_decorator_index < 0) {
      break;
    }

    char **job_entry = &jobs_data->entries.values[index];
    if (*job_entry == NULL) {
      continue;
    }

    (*job_entry)[strcspn(*job_entry, "]") + 1] =
        job_decorators[job_decorator_index--];
  }

  write_jobs(jobs_data);
  free_jobs_data(jobs_data);
}