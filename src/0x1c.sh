#!/bin/sh

main()
{
	if [ "$(id -u)" -ne 0 ]; then
		printf '0x1c: ERROR: 0x1c requires root privileges\n' >&2
		exit 1
	fi

	if [ "$#" -lt 1 ]; then
		printf '0x1c: ERROR: 0x1c must have an argument\n' >&2
		exit 1
	fi

	if [ "$1" = 'stop' ]; then
		if [ -z "$2" ]; then
			printf '0x1c: ERROR: this command requires an argument\n' >&2
			exit 1
		fi

		if [ "$2" = 'all' ]; then
			printf 'stopping all\n'
			for file in /run/0x1/*.pid; do
				[ -f "$file" ] || continue
				file_name="$(basename "$file" .pid)"
				: > "/run/0x1/$file_name.down"
				kill -15 "$(cat "/run/0x1/$file_name.pid")"
			done
			exit 0
		fi

		if [ ! -f "/run/0x1/$2.pid" ]; then
			printf "0x1c: ERROR: no service named '%s' running\n" "$2" >&2
			exit 1
		fi

		printf 'stopping %s\n' "$2"
		: > "/run/0x1/$2.down"
		kill -15 "$(cat "/run/0x1/$2.pid")"
	elif [ "$1" = 'start' ]; then
		if [ -z "$2" ]; then
			printf '0x1c: ERROR: this command requires an argument\n' >&2
			exit 1
		fi

		if [ "$2" = 'all' ]; then
			printf 'starting all\n'
			for file in /run/0x1/*.down; do
				[ -f "$file" ] || continue
				file_name="$(basename "$file" .down)"
				rm "/run/0x1/$file_name.down"
			done
			exit 0
		fi

		if [ ! -f "/run/0x1/$2.down" ]; then
			printf "0x1c: ERROR: service '%s' is already running\n" "$2" >&2
			exit 1
		fi

		printf 'starting %s\n' "$2"
		rm "/run/0x1/$2.down"
	elif [ "$1" = 'restart' ]; then
		if [ -z "$2" ]; then
			printf '0x1c: ERROR: this command requires an argument\n' >&2
			exit 1
		fi

		if [ "$2" = 'all' ]; then
			printf 'restarting all\n'
			for file in /run/0x1/*.pid; do
				[ -f "$file" ] || continue
				file_name="$(basename "$file" .pid)"
				kill -15 "$(cat "/run/0x1/$file_name.pid")"
			done
			exit 0
		fi

		if [ ! -f "/run/0x1/$2.pid" ]; then
			printf "0x1c: ERROR: no service named '%s' running\n" "$2" >&2
			exit 1
		fi

		printf 'restarting %s\n' "$2"
		kill -15 "$(cat "/run/0x1/$2.pid")"
	else
		printf '0x1c: ERROR: invalid command\n' >&2
		exit 1
	fi
}

main "$@"
