#include "monitor.h"

#include <stdio.h>
#include <string.h>
#include <ifaddrs.h>    // Para getifaddrs() e freeifaddrs()
#include <arpa/inet.h>  // Para inet_ntop() (converte IP binário para texto)
#include <netinet/in.h> // Para estruturas IPv4 (sockaddr_in)
#include <sys/utsname.h>
#include <sys/sysinfo.h> // Para memória do sistema (ram, swap)
#include <sys/statvfs.h> // Para memória de armazenamento

void get_distro(OsInfo *os)
{
    char row[256];

    FILE *fp = fopen("/etc/os-release", "r");
    if (fp == NULL)
    {
        perror("os-release");
        snprintf(os->distro, sizeof(os->distro), "Desconhecida");
        return;
    }

    while (fgets(row, sizeof(row), fp) != NULL)
    {
        if (strncmp(row, "PRETTY_NAME=", 12) == 0)
        {
            char *distro = row + 12;

            if (*distro == '"')
            {
                distro++;
            }

            distro[strcspn(distro, "\"\n")] = '\0';
            snprintf(os->distro, sizeof(os->distro), "%s", distro);
            break;
        }
    }

    fclose(fp);
}

void get_system_data(OsInfo *os)
{
    struct utsname systemData;

    get_distro(os);

    if (uname(&systemData) != 0)
    {
        perror("uname");

        snprintf(os->os, sizeof(os->os), "Desconhecida");
        snprintf(os->architecture, sizeof(os->architecture), "Desconhecida");
        snprintf(os->kernel, sizeof(os->kernel), "Desconhecido");
        snprintf(os->hostname, sizeof(os->hostname), "Desconhecido");
        return;
    }

    snprintf(os->os, sizeof(os->os), "%s", systemData.sysname);
    snprintf(os->architecture, sizeof(os->architecture), "%s", systemData.machine);
    snprintf(os->kernel, sizeof(os->kernel), "%s", systemData.release);
    snprintf(os->hostname, sizeof(os->hostname), "%s", systemData.nodename);
}

void get_interfaces(SystemInfo *info)
{
    struct ifaddrs *ifaddr, *ifa;
    info->interface_count = 0;

    if (getifaddrs(&ifaddr) == -1)
    {
        perror("getifaddrs");
        return;
    }

    for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next)
    {
        if (ifa->ifa_addr == NULL)
            continue;

        if (ifa->ifa_addr->sa_family == AF_INET)
        {
            if (strcmp(ifa->ifa_name, "lo") == 0)
                continue;

            if (info->interface_count >= MAX_INTERFACES)
                break;

            int idx = info->interface_count;
            struct sockaddr_in *addr = (struct sockaddr_in *)ifa->ifa_addr;

            snprintf(info->interfaces[idx].name, sizeof(info->interfaces[idx].name), "%s", ifa->ifa_name);

            inet_ntop(AF_INET, &addr->sin_addr, info->interfaces[idx].ip, sizeof(info->interfaces[idx].ip));

            info->interface_count++;
        }
    }

    freeifaddrs(ifaddr);
}

uint64_t get_available_ram_bytes()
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

double get_ram_usage_percent(const MemoryInfo *memory)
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

double get_swap_usage_percent(const MemoryInfo *memory)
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
}

double get_available_disk_usage_percent(const DiskInfo *disk)
{
    if (!disk ||
        disk->total_disk_bytes == 0 ||
        disk->available_disk_bytes == UINT64_MAX ||
        disk->available_disk_bytes > disk->total_disk_bytes)
    {
        return -1.0;
    }

    return 100.0 *
           (double)(disk->total_disk_bytes - disk->available_disk_bytes) /
           (double)disk->total_disk_bytes;
}

void get_disk_info(DiskInfo *disk)
{
    struct statvfs sys_disk;

    if (statvfs("/proc/self/exe", &sys_disk) != 0)
    {
        perror("statvfs");

        disk->total_disk_bytes = UINT64_MAX;
        disk->free_disk_bytes = UINT64_MAX;
        disk->available_disk_bytes = UINT64_MAX;
        disk->disk_usage_percent = -1.0;

        return;
    }

    disk->total_disk_bytes = (uint64_t)sys_disk.f_blocks * sys_disk.f_frsize;
    disk->free_disk_bytes = (uint64_t)sys_disk.f_bfree * sys_disk.f_frsize;
    disk->available_disk_bytes = (uint64_t)sys_disk.f_bavail * sys_disk.f_frsize;
    disk->disk_usage_percent = get_available_disk_usage_percent(disk);
}

void get_runtime_info(RuntimeInfo *runtime) {
    // A consulta de CPUs é independente de sysinfo().
    int online_cpus = get_nprocs();
    runtime->cpu_cores_online = online_cpus > 0 ? online_cpus : -1;

    struct sysinfo runtime_info;

    if (sysinfo(&runtime_info) != 0) {
        perror("sysinfo runtime");

        runtime->uptime_seconds = -1;
        runtime->process_count = UINT16_MAX;

        for (int i = 0; i < 3; i++) {
            runtime->load_avg[i] = -1.0;
        }

        return;
    }

    runtime->uptime_seconds = runtime_info.uptime;
    runtime->process_count = runtime_info.procs;

    for (int i = 0; i < 3; i++) {
        runtime->load_avg[i] =
            (double)runtime_info.loads[i] / (double)(1UL << SI_LOAD_SHIFT);
    }
}

void get_all_system_info(SystemInfo *info)
{
    get_system_data(&info->os_info);
    get_memory_info(&info->memory_info);
    get_disk_info(&info->disk_info);
    get_runtime_info(&info->runtime_info);
    get_interfaces(info);
}
