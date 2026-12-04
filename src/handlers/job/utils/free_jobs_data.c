#include <stdlib.h>
#include <unistd.h>

#include "../job.h"
#include "utils.h"

void free_jobs_data(jobs_data *jobs_data) {
  free_args(&jobs_data->numbers);
  free_args(&jobs_data->entries);

  free(jobs_data);
}
