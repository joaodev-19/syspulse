#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

typedef struct {
    int package_id;
    int core_id;
} CoreIdentifier;

static bool core_exists(const CoreIdentifier *arr, size_t count, const CoreIdentifier *cpu_info) {
    for (size_t i = 0; i < count; i++) {
        if (arr[i].core_id == cpu_info->core_id && 
            arr[i].package_id == cpu_info->package_id) {
            return true;
        }
    }
    return false;
}

static int read_int_sysfs(const char *path, int *value) {
    FILE *fp = fopen(path, "r");
    if (!fp) return -1;

    int ret = fscanf(fp, "%d", value);
    fclose(fp);
    return (ret == 1) ? 0 : -1;
}

bool is_cpu_entry(const char *d_name) {
    if (strncmp(d_name, "cpu", 3) != 0) {
        return false;
    }

    if (d_name[3] == '\0') {
        return false;
    }

    for (int i = 3; d_name[i] != '\0'; i++) {
        if (!isdigit((unsigned char)d_name[i])) {
            return false;
        }
    }

    return true;
}

int main() {
    const char path[] = "/sys/devices/system/cpu/";
    DIR *dir = opendir(path);

    if (dir == NULL) {
        perror("opendir");
        return EXIT_FAILURE;
    }

    char core_path[512];
    char package_path[512];

    struct dirent *entry;

    long num_cpus = sysconf(_SC_NPROCESSORS_CONF);

    if (num_cpus < 1) {
        perror("sysconf");
        closedir(dir);
        return EXIT_FAILURE;
    } 

    CoreIdentifier *cores = calloc((size_t)num_cpus, sizeof(CoreIdentifier));
    if (cores == NULL) {
        perror("calloc");
        closedir(dir);
        return EXIT_FAILURE;
    }

    size_t count = 0;
    int status = EXIT_SUCCESS;

    while ((entry = readdir(dir)) != NULL) {
        if (is_cpu_entry(entry->d_name)) {

            CoreIdentifier current_core = {
                .core_id = -1,
                .package_id = -1
            };

            snprintf(core_path, sizeof(core_path), "/sys/devices/system/cpu/%s/topology/core_id", entry->d_name);

            if (read_int_sysfs(core_path, &current_core.core_id) != 0) continue;

            snprintf(package_path, sizeof(package_path), "/sys/devices/system/cpu/%s/topology/physical_package_id", entry->d_name);

            if (read_int_sysfs(package_path, &current_core.package_id) != 0) continue;

            if (!core_exists(cores, count, &current_core)) {
                if (count >= (size_t)num_cpus) {
                    fprintf(stderr, "Capacidade do array de núcleos excedida.\n");
                    status = EXIT_FAILURE;
                    break;
                }
                cores[count] = current_core;
                count++;
                printf("%s: package=%i core=%i\n",
                    entry->d_name, current_core.package_id, current_core.core_id);
            }

        }
    }

    if (status == EXIT_SUCCESS) {
        printf("Núcleos físicos: %zu\n", count);
    }

    free(cores);
    if (closedir(dir) != 0) {
        perror("closedir");
        return EXIT_FAILURE;
    }

    return status;
}
