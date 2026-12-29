// SPDX-License-Identifier: GPL-2.0-only

#include <linux/container_of.h>
#include <linux/ktime.h>
#include <linux/timekeeping.h>
#include <linux/errno.h>
#include <linux/jiffies.h>
#include <linux/workqueue.h>
#include <linux/printk.h>

#include <ferrite/ferrite.h>
#include <ferrite/ring.h>

static void ferrite_work(struct work_struct *work)
{
    struct delayed_work *dwork = to_delayed_work(work);
    struct ferrite_context *ctx;
    struct ferrite_sample *sample;

    ctx = container_of_const(dwork, struct ferrite_context, work);

    sample = ferrite_ring_begin(&ctx->ring);

    sample->timestamp_ns = ktime_get_ns();

    ferrite_ring_commit(&ctx->ring);

    pr_info("Ferrite: head=%u count=%u timestamp=%llu\n",
        ctx->ring.head,
        ctx->ring.count,
        sample->timestamp_ns);

    schedule_delayed_work(dwork, msecs_to_jiffies(ctx->interval_ms));
}

int ferrite_controller_init(struct ferrite_context *ctx)
{
    int ret;
    
    if (!ctx)
        return -EINVAL;
    
    ret = ferrite_ring_init(&ctx->ring, FERRITE_DEFAULT_CAPACITY);
    if (ret)
        return ret;
    
    ctx->interval_ms = FERRITE_DEFAULT_INTERVAL_MS;
    
    INIT_DEFERRABLE_WORK(&ctx->work, ferrite_work);
    
    schedule_delayed_work(&ctx->work, 0);
    
    return 0;
}

void ferrite_controller_destroy(struct ferrite_context *ctx)
{
    cancel_delayed_work_sync(&ctx->work);
    ferrite_ring_destroy(&ctx->ring);
}