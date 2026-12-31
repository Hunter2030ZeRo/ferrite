// SPDX-License-Identifier: GPL-2.0-only

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/cpufreq.h>
#include <linux/slab.h>
#include <linux/minmax.h>
#include <linux/workqueue.h>

struct ferrite_policy_data {
    struct cpufreq_policy *policy;
    struct delayed_work dwork;
    unsigned int last_freq;
};

static void ferrite_work_handler(struct work_struct *work)
{
    struct ferrite_policy_data *data = container_of(to_delayed_work(work), struct ferrite_policy_data, dwork);
    struct cpufreq_policy *policy = data->policy;
    unsigned int target_freq;

    target_freq = policy->min;

    target_freq = clamp(target_freq, policy->min, policy->max);

    if (policy->fast_switch_enabled) 
        cpufreq_driver_fast_switch(policy, target_freq);
    else 
        __cpufreq_driver_target(policy, target_freq, CPUFREQ_RELATION_L);
}