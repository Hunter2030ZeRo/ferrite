// SPDX-License-Identifier: GPL-2.0-only

#ifndef FERRITE_TYPES_H
#define FERRITE_TYPES_H

#include <linux/types.h>
#include <linux/bits.h>

#define FERRITE_CPU_BUSY BIT(0)
#define FERRITE_CPU_IDLE BIT(1)
#define FERRITE_CPU_INSTRUCTIONS BIT(2)
#define FERRITE_CPU_CYCLES BIT(3)
#define FERRITE_CPU_IOWAIT BIT(4)

#define FERRITE_CPU_TIME_MASK \
	(FERRITE_CPU_BUSY | FERRITE_CPU_IDLE | FERRITE_CPU_IOWAIT)

#define FERRITE_CPU_PMU_MASK (FERRITE_CPU_INSTRUCTIONS | FERRITE_CPU_CYCLES)

struct ferrite_cpu_sample {
	u64 busy_ns;
	u64 idle_ns;
    u64 iowait_ns;
	u64 instructions;
	u64 cycles;
	u32 valid;
};

struct ferrite_package_sample {
	u64 energy_uj;
	s32 temperature_mc;
	u32 valid;
};

struct ferrite_sample {
	u64 timestamp_ns;
	struct ferrite_package_sample package;
	struct ferrite_cpu_sample *cpu_samples;
	u32 nr_running;
};

#endif /* FERRITE_TYPES_H */