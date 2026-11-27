#include "monitor.h"
#include "terminal.h"

int main(void) {
    SystemInfo info = {0};

    get_static_system_info(&info);
    get_dynamic_system_info(&info);
    show_system_info(&info);

    return 0;
}

