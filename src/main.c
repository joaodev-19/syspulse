#include "monitor.h"
#include "terminal.h"

int main() {
    SystemInfo info = {0};

    get_all_system_info(&info);
    show_system_info(&info);
    show_memory_info();

    return 0;
}

