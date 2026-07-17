#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

int main(void)
{
    LOG_INF("Automated Embedded CAN Controller");
    LOG_INF("Initialisation du projet terminee");

    while (true) {
        k_sleep(K_SECONDS(1));
    }

    return 0;
}