#include "monitor.h"

#include <stdio.h>
#include <string.h>
#include <ifaddrs.h>    // Para getifaddrs() e freeifaddrs()
#include <arpa/inet.h>  // Para inet_ntop() (converte IP binário para texto)
#include <netinet/in.h> // Para estruturas IPv4 (sockaddr_in)
#include <sys/utsname.h>
#include <sys/sysinfo.h> // Para memória do sistema (ram, swap, armazenamento)

void get_distro(SystemInfo *info) {
    char row[256];

    FILE *fp = fopen("/etc/os-release", "r");
    if (fp == NULL) {
        perror("os-release");
        snprintf(info->os_info.distro, sizeof(info->os_info.distro), "Desconhecida");
        return;
    }

    while (fgets(row, sizeof(row), fp) != NULL) {
        if (strncmp(row, "PRETTY_NAME=", 12) == 0) {
            char *distro = row + 12;

            if (*distro == '"') {
                distro++;
            }

            distro[strcspn(distro, "\"\n")] = '\0';
            snprintf(info->os_info.distro, sizeof(info->os_info.distro), "%s", distro);
            break;
        }
    }

    fclose(fp);
}

void get_system_data(SystemInfo *info) {
    struct utsname systemData;

    if (uname(&systemData) != 0) {
        perror("uname");

        snprintf(info->os_info.os, sizeof(info->os_info.os), "Desconhecida");
        snprintf(info->os_info.architecture, sizeof(info->os_info.architecture), "Desconhecida");
        snprintf(info->os_info.kernel, sizeof(info->os_info.kernel), "Desconhecido");
        snprintf(info->os_info.hostname, sizeof(info->os_info.hostname), "Desconhecido");
        return;
    }

    snprintf(info->os_info.os, sizeof(info->os_info.os), "%s", systemData.sysname);
    snprintf(info->os_info.architecture, sizeof(info->os_info.architecture), "%s", systemData.machine);
    snprintf(info->os_info.kernel, sizeof(info->os_info.kernel), "%s", systemData.release);
    snprintf(info->os_info.hostname, sizeof(info->os_info.hostname), "%s", systemData.nodename);
}

void get_interfaces(SystemInfo *info) {
    struct ifaddrs *ifaddr, *ifa;
    info->interface_count = 0;

    if (getifaddrs(&ifaddr) == -1){
        perror("getifaddrs");
        return;
    }

   for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next) {
    if (ifa->ifa_addr == NULL) continue;

    if (ifa->ifa_addr->sa_family == AF_INET) {
        if (strcmp(ifa->ifa_name, "lo") == 0) continue;

        if (info->interface_count >= MAX_INTERFACES) break;

        int idx = info->interface_count;
        struct sockaddr_in *addr = (struct sockaddr_in *)ifa->ifa_addr;

        snprintf(info->interfaces[idx].name, sizeof(info->interfaces[idx].name), "%s", ifa->ifa_name);

        inet_ntop(AF_INET, &addr->sin_addr, info->interfaces[idx].ip, sizeof(info->interfaces[idx].ip));
        
        info->interface_count++;
    }
   }

   freeifaddrs(ifaddr);
}

long long get_available_ram_bytes() {
    FILE *fp = fopen("/proc/meminfo", "r");
    if (!fp) return -1;

    char line[256];
    long long mem_available = -1;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "MemAvailable: %llu kB", (unsigned long long *)&mem_available) == 1) {
            break;
        }
    }

    fclose(fp);
    return (uint64_t)mem_available * 1024ULL;
}

double get_available_ram_percent(const SystemInfo *info) {
    if (!info || info->memory_info.total_ram == 0) {
        return 0.0;
    }

    return ((double)info->memory_info.available_ram / (double)info->memory_info.total_ram) * 100.0;
}

double get_available_swap_percent(const SystemInfo *info) {
    if (!info || info->memory_info.total_swap == 0) {
        return -1.0;
    }

    return ((double)info->memory_info.free_swap / (double)info->memory_info.total_swap) * 100.0;
}

void get_memory_info(SystemInfo *info) {
    struct sysinfo sys_info;

    if (sysinfo(&sys_info) != 0) {
        perror("sysinfo");
        return;
    }

    info->memory_info.total_ram = 
        (uint64_t)sys_info.totalram * sys_info.mem_unit;

    info->memory_info.free_ram = 
        (uint64_t)sys_info.freeram * sys_info.mem_unit;

    info->memory_info.available_ram = get_available_ram_bytes();

    info->memory_info.total_swap =
        (uint64_t)sys_info.totalswap * sys_info.mem_unit;

    info->memory_info.free_swap =
        (uint64_t)sys_info.freeswap * sys_info.mem_unit;

    get_available_ram_percent(info);
    get_available_swap_percent(info);
}

void get_all_system_info(SystemInfo *info) {
    get_distro(info);
    get_system_data(info);
    get_memory_info(info);
    get_interfaces(info);
}
