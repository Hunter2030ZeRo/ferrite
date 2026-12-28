// SPDX-License-Identifier: GPL-2.0-only

#ifndef FERRITE_H
#define FERRITE_H

#include <linux/types.h>
#include <linux/workqueue.h>

#include <ferrite/ring.h>

#define FERRITE_DEFAULT_CAPACITY 128U
#define FERRITE_DEFAULT_INTERVAL_MS 250U

struct ferrite_context {
	struct ferrite_ring ring;
	struct delayed_work work;
	u32 interval_ms;
};

int ferrite_controller_init(struct ferrite_context *ctx);

void ferrite_controller_destroy(struct ferrite_context *ctx);

#endif /* FERRITE_H */