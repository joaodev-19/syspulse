#ifndef MONITOR_H
#define MONITOR_H

#include <stdint.h>
#include <arpa/inet.h>

#define MAX_STR 128
#define MAX_INTERFACES 10
#define MAX_IFACE_NAME 32

typedef enum {
    SWAP_UNAVAILABLE,
    SWAP_DISABLED,
    SWAP_ENABLED,
} SwapStatus;

// 1. Static data (collected once on the initialization)
typedef struct {
    char os[MAX_STR];
    char architecture[100];
    char kernel[100];
    char hostname[100];
    char distro[MAX_STR];
} OsInfo;

// 2. Dynamic data (updated in runtime)
typedef struct {
    long uptime_seconds;
    uint16_t task_count;
    double load_avg[3]; // 1, 5 and 15 min
    int logical_cpus_online;
}   RuntimeInfo; 

// 3. Network interface struct
typedef struct {
    char name[MAX_IFACE_NAME];
    char ip[INET_ADDRSTRLEN];
} NetworkInterface;

// 4. System memory
typedef struct {
    uint64_t total_ram;
    uint64_t free_ram;
    uint64_t available_ram;
    double ram_usage_percent;

    uint64_t total_swap;
    uint64_t free_swap;
    double swap_usage_percent;
    SwapStatus swap_status;
} MemoryInfo;

// 5. System disk
typedef struct {
    uint64_t total_disk_bytes;
    uint64_t free_disk_bytes;
    uint64_t available_disk_bytes;
    double disk_usage_percent;
} DiskInfo;

// 6. CPU struct
typedef struct {
    long physical_cores;
    char manufacturer[MAX_STR];
    char model[MAX_STR];
} CpuInfo;

// 7. System data wrapper
typedef struct {
    OsInfo os_info;
    RuntimeInfo runtime_info;
    MemoryInfo memory_info;
    DiskInfo disk_info;
    CpuInfo cpu_info;
    NetworkInterface interfaces[MAX_INTERFACES];
    int interface_count;
} SystemInfo;

void get_static_system_info(SystemInfo *info);
void get_dynamic_system_info(SystemInfo *info);

#endif
