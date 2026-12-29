// SPDX-License-Identifier: GPL-2.0-only

#include <linux/cpu.h>
#include <linux/cpumask.h>
#include <linux/kernel_stat.h>
#include <linux/perf_event.h>
#include <linux/err.h>
#include <linux/slab.h>

#include <ferrite/metrics.h>
#include <ferrite/types.h>

struct ferrite_cpu_pmu {
    struct perf_event *instructions;
    struct perf_event *cycles;
};

void ferrite_collect_cpu(struct ferrite_sample *sample)
{
    unsigned int cpu;

    cpus_read_lock();

    for_each_online_cpu(cpu) {
        struct kernel_cpustat stat;
        struct ferrite_cpu_sample *dst;

        dst = &sample->cpu_samples[cpu];
        
        kcpustat_cpu_fetch(&stat, cpu);

        dst->busy_ns = stat.cpustat[CPUTIME_USER] + 
                       stat.cpustat[CPUTIME_NICE] +
                       stat.cpustat[CPUTIME_SYSTEM] +
                       stat.cpustat[CPUTIME_IRQ] +
                       stat.cpustat[CPUTIME_SOFTIRQ];

        dst->idle_ns = stat.cpustat[CPUTIME_IDLE];
        dst->iowait_ns = stat.cpustat[CPUTIME_IOWAIT];

        dst->valid |= FERRITE_CPU_TIME_MASK;
    }

    cpus_read_unlock();
}

