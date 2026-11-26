#include <unistd.h>
#include "monitor.h"

#include "terminal.h"
#include <stdio.h>


struct sysinfo info;

void show_system_info(const SystemInfo *info) {
    printf("Sistema: %s\n", info->os);
    printf("Distribuição: %s\n", info->distro);
    printf("Hostname: %s\n", info->hostname);
}

void show_memory_info() {
    if (sysinfo(&info) != 0) {
        perror("Erro ao chamar sysinfo");
        return;
    }
    
    const double GB = 1024.0 * 1024.0 * 1024.0;
    
    printf("=== Estatisticas do sistema ===\n");
    printf("Tempo ligado (Uptime): %ld segundos (%.2fhoras)\n", info.uptime, info.uptime / 3600.0);
    printf("Processos ativos:      %d\n", info.procs);
        
    // Nota: Os valores de memoria devem ser multiplicados por info.mem_unit
    printf("RAM Total:             %.2f GB\n", (info.totalram * info.mem_unit) / GB);
    printf("RAM Livre:             %.2f GB\n", (info.freeram * info.mem_unit) / GB);
    printf("Swap Total:            %.2f GB\n", (info.totalswap * info.mem_unit) / GB);
    printf("Swap Livre:            %.2f GB\n", (info.freeswap * info.mem_unit) / GB);

    sleep(3);
}

