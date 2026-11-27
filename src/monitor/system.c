#include "internal.h"

#include <stdio.h>
#include <string.h>
#include <sys/utsname.h>

static void get_distro(OsInfo *os)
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
