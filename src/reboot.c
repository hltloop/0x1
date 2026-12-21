#define _DEFAULT_SOURCE

#include <stdio.h>
#include <unistd.h>
#include <sys/reboot.h>
#include <linux/reboot.h>

#include "util.h"

int main(void)
{
	if (run_script("/etc/0x1/oblivion") != 0) {
		fprintf(stderr,
				"0x1: ERROR: '/etc/0x1/oblivion' didn't exited gracefully\n");
	}

	sync();
	if (reboot(LINUX_REBOOT_CMD_RESTART) == -1)
	{
		perror("reboot");
		return 1;
	}

	return 0;
}
