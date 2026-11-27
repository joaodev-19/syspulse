#include "internal.h"

#include <stdio.h>
#include <string.h>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <netinet/in.h>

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