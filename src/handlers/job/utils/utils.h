#pragma once

#include <stdbool.h>

#include "../../../utils/utils.h"
#include "../job.h"

void free_jobs_data(jobs_data *jobs_data);
str_data get_job_entry_info(char *status, args input_args);
jobs_data *get_jobs_data(void);
void reap_jobs(bool print_all);
void write_jobs(jobs_data *jobs_data);