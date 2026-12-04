#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#include "../../commands/jobs.h"
#include "job.h"
#include "utils/utils.h"

void job(args input_args, void (*run)(args input_args, bool is_forked)) {
  pid_t job = fork();
  switch (job) {
  case -1: {
    exit_with_error(
        "Something went wrong when attempting to spawn child process!");
    break;
  }
  case 0: {
    printf("\x1b[2K\x1b[0G");
    run(input_args, true);
    exit(0);
    break;
  }
  default: {
    jobs_data *jobs_data = get_jobs_data();

    int next_available_job_number = 1;
    for (int index = 0; index < jobs_data->numbers.length; index++) {
      if (atoi(jobs_data->numbers.values[index]) == next_available_job_number) {
        next_available_job_number++;
        index = -1;
      }
    }
    jobs_data->numbers.values =
        realloc(jobs_data->numbers.values,
                (jobs_data->numbers.length + 1) * sizeof(char *));
    str_data next_available_job_number_str =
        int_to_str(next_available_job_number);
    jobs_data->numbers.values[jobs_data->numbers.length++] =
        next_available_job_number_str.name;

    for (int index = jobs_data->entries.length - 1; index >= 0; index--) {
      switch (jobs_data->entries.length - 1 - index) {
      case 0: {
        char **latest_job_entry = &jobs_data->entries.values[index];
        int decorator_index = strcspn(*latest_job_entry, "+");
        if (decorator_index != strlen(*latest_job_entry)) {
          (*latest_job_entry)[decorator_index] = '-';
        }
        continue;
      }

      case 1: {
        char **prev_job_entry = &jobs_data->entries.values[index];
        int decorator_index = strcspn(*prev_job_entry, "-");
        if (decorator_index != strlen(*prev_job_entry)) {
          (*prev_job_entry)[decorator_index] = ' ';
        }
        continue;
      }

      default: {
        break;
      }
      }
    }

    str_data pid_str = int_to_str(job);
    char *job_entry_template = "%s~[%s]+  %s&";
    str_data job_entry_info = get_job_entry_info("Running", input_args);
    char *new_job_entry = malloc((pid_str.length + strlen(job_entry_template) +
                                  next_available_job_number_str.length +
                                  job_entry_info.length + 1) *
                                 sizeof(char));
    sprintf(new_job_entry, job_entry_template, pid_str.name,
            next_available_job_number_str.name, job_entry_info.name);
    jobs_data->entries.values =
        realloc(jobs_data->entries.values,
                (jobs_data->entries.length + 1) * sizeof(char *));
    jobs_data->entries.values[jobs_data->entries.length++] = new_job_entry;

    write_jobs(jobs_data);
    printf("[%s] %s\n", next_available_job_number_str.name, pid_str.name);

    free_jobs_data(jobs_data);
    free(pid_str.name);
    free(job_entry_info.name);
  }
  }
}