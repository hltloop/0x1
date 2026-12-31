#define _DEFAULT_SOURCE

#include <linux/reboot.h>
#include <signal.h>
#include <stdio.h>
#include <sys/reboot.h>
#include <unistd.h>

#include "util.h"

int main(void)
{
	signal(SIGHUP, SIG_IGN);
	signal(SIGTERM, SIG_IGN);

	if (run_script("/etc/0x1/oblivion") != 0)
	{
		fprintf(stderr,
		        "0x1: ERROR: '/etc/0x1/oblivion' didn't exited gracefully\n");
	}

	sync();
	if (reboot(LINUX_REBOOT_CMD_POWER_OFF) == -1)
	{
		perror("poweroff");
		return 1;
	}

	return 0;
}
