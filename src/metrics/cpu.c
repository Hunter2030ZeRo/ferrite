// SPDX-License-Identifier: GPL-2.0-only

#include <linux/percpu.h>
#include <ferrite/types.h>

static DEFINE_PER_CPU(struct ferrite_cpu_sample, cpu_sample);