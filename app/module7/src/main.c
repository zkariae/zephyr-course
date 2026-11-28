#include <zephyr/sys/printk.h>

/* The "sensor" shell command lives in sensor_cmds.c; the shell runs on the UART console. */
int main(void)
{
	printk("LED sensor shell ready, type \"sensor\" for help\n");
	return 0;
}
