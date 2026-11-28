#include <zephyr/init.h>
#include <zephyr/sys/printk.h>

/* Called by the kernel after all init levels, right before main(). */
void board_late_init_hook(void)
{
	printk("Board Initialized\n");
}
