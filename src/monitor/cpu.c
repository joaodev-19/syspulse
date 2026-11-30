#include "internal.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cpuid.h>
#include <unistd.h>
#include <stdbool.h>

typedef struct {
    int package_id;
    int core_id;
} CoreIdentifier;

static bool core_exists(const CoreIdentifier *arr, size_t count, const CoreIdentifier *cpu_info) {
    for (size_t i = 0; i < count; i++) {
        if (arr[i].core_id == cpu_info->core_id && 
            arr[i].package_id == cpu_info->package_id) {
            return true;
        }
    }
    return false;
}

static int read_int_sysfs(const char *path, int *value) {
    FILE *fp = fopen(path, "r");
    if (!fp) return -1;

    int ret = fscanf(fp, "%d", value);
    fclose(fp);
    return (ret == 1) ? 0 : -1;
}

static void get_physical_cores(CpuInfo *cpu_info) {
    long num_cpus = sysconf(_SC_NPROCESSORS_CONF);

    if (num_cpus < 1) {
        perror("sysconf");
        cpu_info->physical_cores = -1;
        return;
    } 

    CoreIdentifier *cores = calloc((size_t)num_cpus, sizeof(CoreIdentifier));
    if (cores == NULL) {
        perror("calloc");
        cpu_info->physical_cores = -1;
        return;
    }

    char path[256];
    size_t count = 0;

    for (long cpu = 0; cpu < num_cpus; cpu++) {

        CoreIdentifier current_core = {
            .core_id = -1,
            .package_id = -1
        };

        snprintf(path, sizeof(path), "/sys/devices/system/cpu/cpu%ld/topology/core_id", cpu);

        if (read_int_sysfs(path, &current_core.core_id) != 0) continue;

        snprintf(path, sizeof(path), "/sys/devices/system/cpu/cpu%ld/topology/physical_package_id", cpu);

        if (read_int_sysfs(path, &current_core.package_id) != 0) continue;

        if (!core_exists(cores, count, &current_core)) {
            cores[count] = current_core;
            count++;
        }
    }

    cpu_info->physical_cores = (long)count;
    free(cores);
}

void get_cpu_static_info(CpuInfo *cpu_info) {
    get_physical_cores(cpu_info);

    unsigned int eax, ebx, ecx, edx;
    char manufacturer[13];

    __cpuid(0, eax, ebx, ecx, edx);

    memcpy(manufacturer, &ebx, 4);
    memcpy(manufacturer + 4, &edx, 4);
    memcpy(manufacturer + 8, &ecx, 4);
    manufacturer[12] = '\0';

    snprintf(cpu_info->manufacturer, sizeof(cpu_info->manufacturer), "%s", manufacturer);

    unsigned int regs[12];

    unsigned int max_ext, unused;
    __cpuid(0x80000000, max_ext, unused, unused, unused);

    if (max_ext >= 0x80000004) {
        __cpuid(0x80000002, regs[0], regs[1], regs[2], regs[3]);
        __cpuid(0x80000003, regs[4], regs[5], regs[6], regs[7]);
        __cpuid(0x80000004, regs[8], regs[9], regs[10], regs[11]);

        snprintf(cpu_info->model, sizeof(cpu_info->model), "%.48s", (char *)regs);
    } else {
        snprintf(cpu_info->model, sizeof(cpu_info->model), "%s", "Desconhecido");      
    }
}