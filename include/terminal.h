#ifndef TERMINAL_H
#define TERMINAL_H

#include "monitor.h"

void show_system_info(const SystemInfo *info);
void show_cpu_info(const CpuInfo *cpu);
void show_memory_info(const MemoryInfo *memory);
void show_runtime_info(const RuntimeInfo *runtime);
void show_disk_info(const DiskInfo *disk);
void show_network_info(const SystemInfo *info);

#endif
