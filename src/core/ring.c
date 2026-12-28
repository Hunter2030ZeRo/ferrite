// SPDX-License-Identifier: GPL-2.0-only

#include <linux/cpumask.h>
#include <linux/errno.h>
#include <linux/log2.h>
#include <linux/overflow.h>
#include <linux/slab.h>
#include <ferrite/ring.h>

int ferrite_ring_init(struct ferrite_ring *ring, u32 capacity) {
    struct ferrite_ring tmp = {
        .capacity = capacity, 
        .nr_cpus = nr_cpu_ids
    };
    size_t slots;
    u32 i;
    
    if (!ring || !is_power_of_2(capacity)) 
        return -EINVAL;
    
    if (check_mul_overflow((size_t)capacity, (size_t)tmp.nr_cpus, &slots)) 
        return -EOVERFLOW;
    
    tmp.samples = kvcalloc(capacity, sizeof(*tmp.samples), GFP_KERNEL);
    
    if (!tmp.samples) 
        return -ENOMEM;
    
    tmp.cpu_storage = kvcalloc(slots, sizeof(*tmp.cpu_storage), GFP_KERNEL);
    
    if (!tmp.cpu_storage) {
        kvfree(tmp.samples);
        return -ENOMEM;
    }
    
    for (i = 0; i < capacity; i++) 
        tmp.samples[i].cpu_samples = tmp.cpu_storage + (size_t)i * tmp.nr_cpus;
    
    *ring = tmp;
    return 0;
}

void ferrite_ring_destroy(struct ferrite_ring *ring) {
    if (!ring)
        return;
    
    kvfree(ring->cpu_storage);
    kvfree(ring->samples);
    
    *ring = (struct ferrite_ring){ 0 };
}

void ferrite_ring_reset(struct ferrite_ring *ring) {
    ring->head = 0;
    ring->count = 0;
}

struct ferrite_sample *ferrite_ring_begin(struct ferrite_ring *ring) {
    struct ferrite_sample *sample = &ring->samples[ring->head];
    struct ferrite_cpu_sample *row = sample->cpu_samples;
    
    *sample = (struct ferrite_sample){
        .cpu_samples = row
    };
    
    memset(row, 0, sizeof(*row) * ring->nr_cpus);
    
    return sample;
}

void ferrite_ring_commit(struct ferrite_ring *ring) {
    ring->head = (ring->head + 1) & (ring->capacity - 1);
    
    if (ring->count < ring->capacity) 
        ring->count++;
}

const struct ferrite_sample *ferrite_ring_get(const struct ferrite_ring *ring, u32 age) {
    u32 index;
    
    if (age >= ring->count) 
        return NULL;
    
    index = (ring->head - 1 - age) & (ring->capacity - 1);
    
    return &ring->samples[index];
}