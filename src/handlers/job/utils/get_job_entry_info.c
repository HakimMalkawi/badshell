#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../../../commands/jobs.h"
#include "../job.h"
#include "utils.h"

#define JOB_STATUS_LEN 25
str_data get_job_entry_info(char *status, args input_args) {

  char job_status[JOB_STATUS_LEN];
  int status_len = strlen(status);

  sprintf(job_status, "%s", status);
  memset(job_status + status_len, ' ', (JOB_STATUS_LEN - status_len - 1));
  job_status[JOB_STATUS_LEN - 1] = '\0';

  str_data command_name_and_args = arr_to_str(input_args, " ");

  int job_entry_info_len = JOB_STATUS_LEN - 1 + command_name_and_args.length;
  str_data job_entry_info = {
      .length = job_entry_info_len,
      .name = malloc(job_entry_info_len + 1 * sizeof(char)),
  };
  sprintf(job_entry_info.name, "%s%s", job_status, command_name_and_args.name);

  free(command_name_and_args.name);

  return job_entry_info;
}
#undef JOB_STATUS_LEN