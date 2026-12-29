// SPDX-License-Identifier: GPL-2.0-only

#ifndef FERRITE_METRICS_H
#define FERRITE_METRICS_H

#include <ferrite/types.h>

int ferrite_pmu_init(void);
void ferrite_pmu_destroy(void);

void ferrite_collect_cpu(struct ferrite_sample *sample);

#endif /* FERRITE_METRICS_H */