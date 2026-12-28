// SPDX-License-Identifier: GPL-2.0-only

#ifndef FERRITE_RING_H
#define FERRITE_RING_H

#include <linux/types.h>

#include <ferrite/types.h>

struct ferrite_ring {
	struct ferrite_sample *samples;
	struct ferrite_cpu_sample *cpu_storage;

	u32 capacity;
	u32 count;
	u32 head;
	u32 nr_cpus;
};

int ferrite_ring_init(struct ferrite_ring *ring, u32 capacity);

void ferrite_ring_destroy(struct ferrite_ring *ring);

void ferrite_ring_reset(struct ferrite_ring *ring);

struct ferrite_sample *ferrite_ring_begin(struct ferrite_ring *ring);

void ferrite_ring_commit(struct ferrite_ring *ring);

const struct ferrite_sample *ferrite_ring_get(const struct ferrite_ring *ring,
					      u32 age);

#endif /* FERRITE_RING_H */
