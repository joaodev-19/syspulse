#include "internal.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cpuid.h>
#include <unistd.h>
#include <stdbool.h>
#include <ctype.h>
#include <dirent.h>
#include <errno.h>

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

static bool is_cpu_entry(const char *d_name) {
    if (strncmp(d_name, "cpu", 3) != 0) {
        return false;
    }

    if (d_name[3] == '\0') {
        return false;
    }

    for (int i = 3; d_name[i] != '\0'; i++) {
        if (!isdigit((unsigned char)d_name[i])) {
            return false;
        }
    }

    return true;
}

static int read_int_sysfs(const char *path, int *value) {
    FILE *fp = fopen(path, "r");
    if (!fp) return -1;

    int ret = fscanf(fp, "%d", value);
    fclose(fp);
    return (ret == 1) ? 0 : -1;
}

static void get_physical_cores(CpuInfo *cpu_info) {
    const char path[] = "/sys/devices/system/cpu/";
    DIR *dir = opendir(path);

    if (dir == NULL) {
        perror("opendir");
        cpu_info->physical_cores = -1;
        return;
    }

    char core_path[512];
    char package_path[512];

    struct dirent *entry;

    long num_cpus = sysconf(_SC_NPROCESSORS_CONF);

    if (num_cpus < 1) {
        perror("sysconf");
        cpu_info->physical_cores = -1;
        closedir(dir);
        return;
    } 

    CoreIdentifier *cores = calloc((size_t)num_cpus, sizeof(CoreIdentifier));
    if (cores == NULL) {
        perror("calloc");
        cpu_info->physical_cores = -1;
        closedir(dir);
        return;
    }

    size_t count = 0;
    bool valid = true;

    while (true) {
        errno = 0;
        entry = readdir(dir);
        
        if (entry == NULL) {
            if (errno != 0){
                perror("readdir");
                valid = false;
            }
            break;
        }

        if (is_cpu_entry(entry->d_name)) {
            CoreIdentifier current_core = {
                .core_id = -1,
                .package_id = -1
            };

            snprintf(core_path, sizeof(core_path), "/sys/devices/system/cpu/%s/topology/core_id", entry->d_name);
            if (read_int_sysfs(core_path, &current_core.core_id) != 0 ||
                current_core.core_id < 0) {
                valid = false;
                break;
            }

            snprintf(package_path, sizeof(package_path), "/sys/devices/system/cpu/%s/topology/physical_package_id", entry->d_name);
            if (read_int_sysfs(package_path, &current_core.package_id) != 0 ||
                current_core.package_id < 0) {
                valid = false;
                break;
            }

            if (!core_exists(cores, count, &current_core)) {
                if (count >= (size_t)num_cpus) {
                    fprintf(stderr, "Capacidade do array de núcleos excedida.\n");
                    valid = false;
                    break;
                }
                cores[count] = current_core;
                count++;
            }
        }    
    }

        
    free(cores);
    
    if (closedir(dir) != 0) {
        perror("closedir");
        valid = false;
    }
        
    cpu_info->physical_cores = (valid && count > 0) ? (long)count : -1;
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