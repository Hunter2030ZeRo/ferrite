// SPDX-License-Identifier: GPL-2.0-only

#include <linux/errno.h>
#include <linux/jiffies.h>
#include <linux/workqueue.h>
#include <linux/printk.h>

#include <ferrite/ferrite.h>
#include <ferrite/ring.h>

static void ferrite_work(struct work_struct *work)
{
    pr_info("Ferrite: work executed\n");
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