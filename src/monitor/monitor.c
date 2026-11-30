#include "internal.h"

void get_static_system_info(SystemInfo *info) {
    get_system_data(&info->os_info);
    get_cpu_static_info(&info->cpu_info);
}

void get_dynamic_system_info(SystemInfo *info)
{
    get_memory_info(&info->memory_info);
    get_disk_info(&info->disk_info);
    get_runtime_info(&info->runtime_info);
    get_interfaces(info);
}
