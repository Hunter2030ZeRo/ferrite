// SPDX-License-Identifier: GPL-2.0-only

#ifndef FERRITE_TYPES_H
#define FERRITE_TYPES_H

#include <linux/types.h>

struct ferrite_cpu_sample {
	u64 busy_ns;
	u64 idle_ns;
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