#include "terminal.h"
#include <stdio.h>

static void show_bytes(const char *label, uint64_t bytes)
{
    if (bytes == UINT64_MAX) {
        printf("  %-24s N/A\n", label);
        return;
    }

    const double GIB = 1024.0 * 1024.0 * 1024.0;
    printf("  %-24s %.2f GiB\n", label, (double)bytes / GIB);
}

static void show_percent(const char *label, double percent)
{
    if (percent < 0.0) {
        printf("  %-24s N/A\n", label);
        return;
    }

    printf("  %-24s %.1f%%\n", label, percent);
}

static void show_text(const char *label, const char *value)
{
    printf("  %-24s %s\n", label, value[0] ? value : "N/A");
}

void show_cpu_info(const CpuInfo *cpu)
{
    puts("\nCPU");
    show_text("Fabricante:", cpu->manufacturer);
    show_text("Modelo:", cpu->model);

    if (cpu->physical_cores <= 0) {
        printf("  %-24s N/A\n", "Núcleos físicos:");
    } else {
        printf("  %-24s %ld\n", "Núcleos físicos:", cpu->physical_cores);
    }
}

void show_memory_info(const MemoryInfo *memory)
{
    puts("\nMemória");
    show_bytes("RAM total:", memory->total_ram);
    show_bytes("RAM livre:", memory->free_ram);
    show_bytes("RAM disponível:", memory->available_ram);
    show_percent("Uso de RAM:", memory->ram_usage_percent);
    show_bytes("Swap total:", memory->total_swap);
    show_bytes("Swap livre:", memory->free_swap);
    show_percent("Uso de swap:", memory->swap_usage_percent);
}

void show_runtime_info(const RuntimeInfo *runtime)
{
    puts("\nExecução");
    if (runtime->uptime_seconds < 0) {
        puts("  Tempo ligado:            N/A");
    } else {
        printf("  Tempo ligado:            %ld segundos (%.2f horas)\n",
               runtime->uptime_seconds, (double)runtime->uptime_seconds / 3600.0);
    }

    if (runtime->task_count == UINT16_MAX) {
        puts("  Contador de tarefas:     N/A");
    } else {
        printf("  Contador de tarefas:     %u\n", (unsigned)runtime->task_count);
    }

    if (runtime->logical_cpus_online <= 0) {
        puts("  CPUs lógicas online:     N/A");
    } else {
        printf("  CPUs lógicas online:     %d\n", runtime->logical_cpus_online);
    }

    const int minutes[] = {1, 5, 15};
    for (int i = 0; i < 3; i++) {
        printf("  Carga média (%2d min):    ", minutes[i]);
        if (runtime->load_avg[i] < 0.0) {
            puts("N/A");
        } else {
            printf("%.2f\n", runtime->load_avg[i]);
        }
    }
}

void show_disk_info(const DiskInfo *disk)
{
    puts("\nDisco (sistema de arquivos do executável)");
    show_bytes("Total:", disk->total_disk_bytes);
    show_bytes("Livre:", disk->free_disk_bytes);
    show_bytes("Disponível:", disk->available_disk_bytes);
    show_percent("Ocupado + reservado:", disk->disk_usage_percent);
}

void show_network_info(const SystemInfo *info)
{
    puts("\nRede (IPv4, sem loopback)");
    if (info->interface_count == 0) {
        puts("  Nenhum endereço coletado.");
        return;
    }

    for (int i = 0; i < info->interface_count; i++) {
        printf("  %-24s %s\n", info->interfaces[i].name,
               info->interfaces[i].ip[0] ? info->interfaces[i].ip : "N/A");
    }
}

void show_system_info(const SystemInfo *info)
{
    puts("=== SysPulse ===\n\nSistema");
    show_text("Sistema:", info->os_info.os);
    show_text("Distribuição:", info->os_info.distro);
    show_text("Hostname:", info->os_info.hostname);
    show_text("Arquitetura:", info->os_info.architecture);
    show_text("Kernel:", info->os_info.kernel);

    show_cpu_info(&info->cpu_info);
    show_runtime_info(&info->runtime_info);
    show_memory_info(&info->memory_info);
    show_disk_info(&info->disk_info);
    show_network_info(info);
}
