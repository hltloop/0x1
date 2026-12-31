#include <dirent.h>
#include <errno.h>
#include <libgen.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "util.h"

#define MAX_SERVICES 64

struct service
{
	char path[256];
	pid_t pid;
};

static struct service services[MAX_SERVICES] = {0};
static int service_count = 0;

static int service_registrated(const char *service_path)
{
	for (int i = 0; i < service_count; i++)
	{
		if (strcmp(services[i].path, service_path) == 0)
			return 1;
	}

	return 0;
}

static int run_service(const char *service)
{
	pid_t service_pid = fork();

	if (service_pid == -1)
	{
		perror("0x1: ERROR: fork");
		return -1;
	}

	if (service_pid == 0)
	{
		execl("/bin/sh", "sh", service, (char *)NULL);
		perror("0x1: ERROR: execl");
		_exit(127);
	}

	return service_pid;
}

static void reap_children(void)
{
	for (;;)
	{
		pid_t pid = waitpid(-1, NULL, WNOHANG);

		if (pid > 0)
		{
			for (int i = 0; i < service_count; i++)
			{
				if (pid == services[i].pid)
				{
					char run_path[256] = {0};
					snprintf(run_path, sizeof(run_path), "/run/0x1/%s.pid",
					         basename(services[i].path));
					unlink(run_path);

					services[i] = services[service_count - 1];
					service_count--;
					break;
				}
			}
			continue;
		}

		if (pid == -1)
		{
			if (errno == EINTR)
				continue;
			else if (errno == ECHILD)
				break;
			else
			{
				perror("0x1: ERROR: waitpid");
				break;
			}
		}

		break;
	}
}

int main(void)
{
	/* Verifying if 0x1 is the PID 1 */

	pid_t init_pid = getpid();

	if (init_pid != 1)
	{
		fprintf(stderr, "0x1: ERROR: init must be PID 1\n");
		return 1;
	}

	/* Running genesis */

	if (run_script("/etc/0x1/genesis") != 0)
		fprintf(stderr, "0x1: WARNING: '/etc/0x1/genesis' didn't exited "
		                "gracefully, continuing to service monitoring\n");

	/* Running services */
	for (;;)
	{
		DIR *services_dir = opendir("/etc/0x1/services");

		if (!services_dir)
		{
			fprintf(stderr, "0x1: ERROR: /etc/0x1/services: %s\n",
			        strerror(errno));
			goto end;
		}

		struct dirent *service_entry;

		while ((service_entry = readdir(services_dir)) != NULL)
		{
			if (strcmp(service_entry->d_name, ".") == 0 ||
			    strcmp(service_entry->d_name, "..") == 0)
				continue;

			char service_path[256] = {0};
			snprintf(service_path, sizeof(service_path), "/etc/0x1/services/%s",
			         service_entry->d_name);

			if (service_registrated(service_path))
				continue;

			char run_down_path[256] = {0};
			snprintf(run_down_path, sizeof(run_down_path), "/run/0x1/%s.down",
			         service_entry->d_name);

			if (access(run_down_path, F_OK) == 0)
				continue;

			if (service_count >= MAX_SERVICES)
			{
				fprintf(stderr, "0x1: ERROR: max service limit\n");
				continue;
			}

			pid_t service_pid = run_service(service_path);
			if (service_pid == -1)
				continue;
			snprintf(services[service_count].path,
			         sizeof(services[service_count].path), "%s", service_path);
			services[service_count].pid = service_pid;
			service_count++;

			char run_pid_path[256] = {0};
			snprintf(run_pid_path, sizeof(run_pid_path), "/run/0x1/%s.pid",
			         service_entry->d_name);

			FILE *file = fopen(run_pid_path, "w");
			if (!file)
			{
				perror("0x1: ERROR: fopen");
				continue;
			}

			fprintf(file, "%d\n", service_pid);
			fclose(file);
		}

		closedir(services_dir);
		reap_children();

	end:
		sleep(1);
	}
}
