#include <stdbool.h>
#include "../../utils/utils.h"

typedef struct {
  args numbers;
  args entries;
} jobs_data;

void free_jobs_data(jobs_data *jobs_data);
jobs_data *get_jobs_data(void);
str_data get_job_entry_info(char *status, args input_args);
void job(args input_args, void (*run)(args input_args, bool is_forked));
void reap_jobs(bool print_all);
void write_jobs(jobs_data *jobs_data);