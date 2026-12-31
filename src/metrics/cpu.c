// SPDX-License-Identifier: GPL-2.0-only

#include <linux/cpu.h>
#include <linux/cpuhotplug.h>
#include <linux/cpumask.h>
#include <linux/kernel_stat.h>
#include <linux/percpu.h>
#include <linux/perf_event.h>
#include <linux/printk.h>
#include <linux/err.h>
#include <linux/errno.h>
#include <linux/math64.h>

#include <ferrite/metrics.h>
#include <ferrite/types.h>

struct ferrite_cpu_pmu {
    struct perf_event *instructions;
    struct perf_event *cycles;
};

static DEFINE_PER_CPU(struct ferrite_cpu_pmu, ferrite_pmu);
static int ferrite_hp_state = -1;

static struct perf_event *ferrite_pmu_create(unsigned int cpu, u64 config)
{
    struct perf_event_attr attr = {
        .type = PERF_TYPE_HARDWARE, 
        .size = sizeof(attr), 
        .config = config,
    };

    return perf_event_create_kernel_counter(&attr, cpu, NULL, NULL, NULL);
}

static bool ferrite_pmu_read(struct perf_event *event, u64 *value)
{
    u64 enabled, running;
    u64 count;

    if (!event)
        return false;

    count = perf_event_read_value(event, &enabled, &running);

    if (!running)
        return false;
    
    *value = mul_u64_u64_div_u64(count, enabled, running);

    return true;
}

static int ferrite_pmu_online(unsigned int cpu)
{
    struct ferrite_cpu_pmu *pmu;
    struct perf_event *instructions, *cycles;

    pmu = per_cpu_ptr(&ferrite_pmu, cpu);

    instructions = ferrite_pmu_create(cpu, PERF_COUNT_HW_INSTRUCTIONS);
    if (IS_ERR(instructions)) {
        pr_warn("ferrite: CPU%u instructions unavailable : %pe\n", cpu, instructions);
        return 0;
    }

    cycles = ferrite_pmu_create(cpu, PERF_COUNT_HW_CPU_CYCLES);

    if (IS_ERR(cycles)) {
        pr_warn("ferrite: CPU%u cycles unavailable : %pe\n", cpu, cycles);
        perf_event_release_kernel(instructions);
        return 0;
    }

    pmu->instructions = instructions;
    pmu->cycles = cycles;

    return 0;
}

static int ferrite_pmu_offline(unsigned int cpu)
{
    struct ferrite_cpu_pmu *pmu;

    pmu = per_cpu_ptr(&ferrite_pmu, cpu);

    if (pmu->cycles) 
        perf_event_release_kernel(pmu->cycles);

    if (pmu->instructions)
        perf_event_release_kernel(pmu->instructions);

    *pmu = (struct ferrite_cpu_pmu){ 0 };

    return 0;
}

int ferrite_pmu_init(void)
{
    int state;

    if (ferrite_hp_state >= 0) 
        return -EBUSY;

    state = cpuhp_setup_state(CPUHP_AP_ONLINE_DYN,
                              "ferrite/pmu:online",
                              ferrite_pmu_online,
                              ferrite_pmu_offline);

    if (state < 0)
        return state;

    ferrite_hp_state = state;

    return 0;
}

void ferrite_pmu_destroy(void)
{
    if (ferrite_hp_state < 0)
        return;

    cpuhp_remove_state(ferrite_hp_state);
    ferrite_hp_state = -1;
}

void ferrite_collect_cpu(struct ferrite_sample *sample)
{
    unsigned int cpu;

    cpus_read_lock();

    for_each_online_cpu(cpu) {
        struct kernel_cpustat stat;
        struct ferrite_cpu_pmu *pmu;
        struct ferrite_cpu_sample *dst;

        dst = &sample->cpu_samples[cpu];
        pmu = per_cpu_ptr(&ferrite_pmu, cpu);
        
        kcpustat_cpu_fetch(&stat, cpu);

        dst->busy_ns = stat.cpustat[CPUTIME_USER] + 
                       stat.cpustat[CPUTIME_NICE] +
                       stat.cpustat[CPUTIME_SYSTEM] +
                       stat.cpustat[CPUTIME_IRQ] +
                       stat.cpustat[CPUTIME_SOFTIRQ];

        dst->idle_ns = stat.cpustat[CPUTIME_IDLE];
        dst->iowait_ns = stat.cpustat[CPUTIME_IOWAIT];

        dst->valid |= FERRITE_CPU_TIME_MASK;

        if (ferrite_pmu_read(pmu->instructions, &dst->instructions))
            dst->valid |= FERRITE_CPU_INSTRUCTIONS;

        if (ferrite_pmu_read(pmu->cycles, &dst->cycles))
            dst->valid |= FERRITE_CPU_CYCLES;
    }

    cpus_read_unlock();
}

