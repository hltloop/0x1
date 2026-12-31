#include "util.h"

int run_script(const char *script)
{
	int status;
	pid_t script_pid = fork();

	if (script_pid == -1)
	{
		perror("0x1: ERROR: fork");
		return 1;
	}

	if (script_pid == 0)
	{
		execl("/bin/sh", "sh", script, (char *)NULL);
		perror("0x1: ERROR: execl");
		_exit(127);
	}

	if (waitpid(script_pid, &status, 0) == -1)
	{
		perror("0x1: ERROR: waitpid");
		return 1;
	}

	if (WIFEXITED(status))
		return WEXITSTATUS(status);

	if (WIFSIGNALED(status))
	{
		fprintf(stderr, "0x1: ERROR: '%s': terminated by signal '%d'\n", script,
		        WTERMSIG(status));
		return 1;
	}

	return 0;
}
