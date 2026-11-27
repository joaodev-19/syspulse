#include "internal.h"

#include <stdio.h>
#include <sys/sysinfo.h>

static uint64_t get_available_ram_bytes(void)
{
    FILE *fp = fopen("/proc/meminfo", "r");
    if (!fp)
        return UINT64_MAX;

    char line[256];
    unsigned long long available_kib;
    uint64_t result = UINT64_MAX;

    while (fgets(line, sizeof(line), fp))
    {
        if (sscanf(line, "MemAvailable: %llu kB", &available_kib) == 1)
        {
            if (available_kib <= UINT64_MAX / 1024ULL)
            {
                result = (uint64_t)available_kib * 1024ULL;
            }
            break;
        }
    }

    fclose(fp);
    return result;
}

static double get_ram_usage_percent(const MemoryInfo *memory)
{
    if (!memory ||
        memory->total_ram == 0 ||
        memory->available_ram == UINT64_MAX ||
        memory->available_ram > memory->total_ram)
    {
        return -1.0;
    }

    return 100.0 *
           (double)(memory->total_ram - memory->available_ram) /
           (double)memory->total_ram;
}

static double get_swap_usage_percent(const MemoryInfo *memory)
{
    if (!memory ||
        memory->total_swap == 0 ||
        memory->free_swap > memory->total_swap)
    {   
        return -1.0;
    }

    return 100.0 *
           (double)(memory->total_swap - memory->free_swap) /
           (double)memory->total_swap;
}

void get_memory_info(MemoryInfo *memory)
{
    // Initialization
    memory->ram_usage_percent = -1.0;
    memory->swap_usage_percent = -1.0;

    struct sysinfo sys_info;

    if (sysinfo(&sys_info) != 0)
    {
        perror("sysinfo memory");

        memory->total_ram = UINT64_MAX;
        memory->free_ram = UINT64_MAX;
        memory->available_ram = UINT64_MAX;
        memory->total_swap = UINT64_MAX;
        memory->free_swap = UINT64_MAX;
        memory->swap_status = SWAP_UNAVAILABLE;

        return;
    }

    memory->total_ram =
        (uint64_t)sys_info.totalram * sys_info.mem_unit;

    memory->free_ram =
        (uint64_t)sys_info.freeram * sys_info.mem_unit;

    memory->available_ram = get_available_ram_bytes();

    memory->total_swap =
        (uint64_t)sys_info.totalswap * sys_info.mem_unit;

    memory->free_swap =
        (uint64_t)sys_info.freeswap * sys_info.mem_unit;

    memory->ram_usage_percent = get_ram_usage_percent(memory);
    memory->swap_usage_percent = get_swap_usage_percent(memory);

    if (memory->total_swap == 0) {
        memory->swap_status = SWAP_DISABLED;
    } else {
        memory->swap_status = SWAP_ENABLED;
    }
}
