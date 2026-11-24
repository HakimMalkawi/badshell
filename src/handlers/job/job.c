#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../../commands/jobs.h"
#include "../handlers.h"

int int_sort(const void *a, const void *b) { return a > b ? 1 : 0; }

void job(args input_args, void (*run)(args input_args, bool is_forked)) {
  int job = fork();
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
    char *jobs_file_path = resolve_path(JOBS_FILE_PATH);
    FILE *jobs_file = fopen(jobs_file_path, "a+");
    rewind(jobs_file);

    char job_numbers_entry[BUFSIZ] = "", job_numbers_entry_dup[BUFSIZ] = "";
    if (fgets(job_numbers_entry, BUFSIZ, jobs_file)) {
      job_numbers_entry[strcspn(job_numbers_entry, "\n")] = '\0';
      sprintf(job_numbers_entry_dup, "%s", job_numbers_entry);
    }

    int job_numbers[1000], job_len = 0;
    char *remaining_job_numbers_str;
    char *job_number_str =
        strtok_r(job_numbers_entry, ",", &remaining_job_numbers_str);
    job_numbers[job_len++] = job_number_str ? atoi(job_number_str) : 0;
    while ((job_number_str = strtok_r(NULL, ",", &remaining_job_numbers_str))) {
      job_numbers[job_len++] = atoi(job_number_str);
    }
    qsort(job_numbers, 1000, sizeof(int), &int_sort);

    int next_available_job_number = 1;
    while (true) {
      for (int index = 0; index <= job_len; index++) {
        if (job_numbers[index] == next_available_job_number) {
          next_available_job_number++;
          index = 0;
        }
      }
      break;
    }
    sprintf(job_numbers_entry_dup + strlen(job_numbers_entry_dup), "%d,\n",
            next_available_job_number);

    char job_entry[BUFSIZ] = "";
    char *job_entries = strdup("");
    while (fgets(job_entry, BUFSIZ, jobs_file)) {
      job_entries =
          realloc(job_entries, strlen(job_entries) + strlen(job_entry) + 1);
      sprintf(job_entries + strlen(job_entries), "%s", job_entry);
    }
    int job_entries_len = strlen(job_entries);
    int previous_job_marker_index = strcspn(job_entries, "-");
    if (previous_job_marker_index != job_entries_len) {
      job_entries[previous_job_marker_index] = ' ';
    }
    int latest_job_marker_index = strcspn(job_entries, "+");
    if (latest_job_marker_index != job_entries_len) {
      job_entries[latest_job_marker_index] = '-';
    }

    fclose(jobs_file);

    char *input_args_str = strdup("");
    for (int index = 0; index < input_args.length; index++) {
      char *current_arg = input_args.values[index];
      int current_arg_len = strlen(current_arg);
      int input_args_len = strlen(input_args_str);
      input_args_str =
          realloc(input_args_str,
                  (input_args_len + current_arg_len + 2) * sizeof(char));
      sprintf(input_args_str + input_args_len, " %s", current_arg);
    }
    char status[24];
    sprintf(status, "%s", "Running");
    memset(status + strlen(status), ' ', sizeof(status) - 1);
    status[sizeof(status) - 1] = '\0';
    char current_job_entry[BUFSIZ] = "";
    sprintf(current_job_entry, "[%d]+  %s%s &\n", next_available_job_number,
            status, input_args_str);
    free(input_args_str);
    job_entries = realloc(job_entries,
                          strlen(job_entries) + strlen(current_job_entry) + 1);
    strcat(job_entries, current_job_entry);

    jobs_file = fopen(jobs_file_path, "w+");
    fwrite(job_numbers_entry_dup, strlen(job_numbers_entry_dup), 1, jobs_file);
    fwrite(job_entries, strlen(job_entries), 1, jobs_file);
    fclose(jobs_file);

    free(jobs_file_path);
    free(job_entries);

    printf("[%d] %d\n", next_available_job_number, job);
    break;
  }
  }
}