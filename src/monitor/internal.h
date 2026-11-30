#ifndef SYSPULSE_MONITOR_INTERNAL_H
#define SYSPULSE_MONITOR_INTERNAL_H

#include "monitor.h"

void get_system_data(OsInfo *os);
void get_memory_info(MemoryInfo *memory);
void get_disk_info(DiskInfo *disk);
void get_runtime_info(RuntimeInfo *runtime);
void get_interfaces(SystemInfo *info);
void get_cpu_static_info(CpuInfo *cpu_info);

#endif