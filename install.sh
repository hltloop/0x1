#!/bin/sh

if [ "$(id -u)" -ne 0 ]; then
	printf 'install.sh: ERROR: this script require root privileges\n' >&2
	exit 1
fi

if ! mkdir -p /etc/0x1/services; then
	printf 'install.sh: ERROR: failed to create /etc/0x1 and /etc/0x1/services\n' >&2
	exit 1
fi

if ! touch /etc/0x1/genesis /etc/0x1/oblivion; then
	printf 'install.sh: ERROR: failed to create /etc/0x1/genesis and /etc/0x1/oblivion\n' >&2
	exit 1
fi

if ! install -m 755 out/0x1 /sbin/0x1; then
	printf 'install.sh: ERROR: failed to install 0x1 to /sbin\n' >&2
	exit 1
fi

if ! install -m 755 out/poweroff /sbin/poweroff; then
	printf 'install.sh: ERROR: failed to install poweroff to /sbin\n' >&2
	exit 1
fi

if ! install -m 755 out/reboot /sbin/reboot; then
	printf 'install.sh: ERROR: failed to install reboot to /sbin\n' >&2
	exit 1
fi

if ! install -m 755 src/0x1c.sh /sbin/0x1c; then
	printf 'install.sh: ERROR: failed to install 0x1c to /sbin\n' >&2
	exit 1
fi

printf 'install.sh: successfully installed 0x1\n'
