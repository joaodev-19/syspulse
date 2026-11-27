#include "internal.h"

#include <stdio.h>
#include <sys/statvfs.h>

static double get_available_disk_usage_percent(const DiskInfo *disk)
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