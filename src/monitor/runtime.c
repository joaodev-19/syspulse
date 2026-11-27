#include "internal.h"

#include <stdio.h>
#include <sys/sysinfo.h>

void get_runtime_info(RuntimeInfo *runtime) {
    // A consulta de CPUs é independente de sysinfo().
    int online_cpus = get_nprocs();
    runtime->logical_cpus_online = online_cpus > 0 ? online_cpus : -1;

    struct sysinfo runtime_info;

    if (sysinfo(&runtime_info) != 0) {
        perror("sysinfo runtime");

        runtime->uptime_seconds = -1;
        runtime->task_count = UINT16_MAX;

        for (int i = 0; i < 3; i++) {
            runtime->load_avg[i] = -1.0;
        }

        return;
    }

    runtime->uptime_seconds = runtime_info.uptime;
    runtime->task_count = runtime_info.procs;

    for (int i = 0; i < 3; i++) {
        runtime->load_avg[i] =
            (double)runtime_info.loads[i] / (double)(1UL << SI_LOAD_SHIFT);
    }
}