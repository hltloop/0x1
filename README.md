# 0x1

## Description

**0x1** is a simple init, made entirely in C with a stage-based approach.

## Dependencies

- C compiler
- POSIX compatible shell

## Installating

Build it:

```sh
./build.sh
```

And as root install it:

```sh
./install.sh
```

P.S. This is going to install `/sbin/poweroff`, `/sbin/reboot` and `/sbin/0x1`.

## How it works

**0x1** runs in two stages with a dedicated shutdown stage:

- `/etc/0x1/genesis`: Runs when the init is initialized, is responsible to mount the pseudo-filesystems, set the hostname, define the keyboard layout and more.
- `/etc/0x1/services`: A folder with multiple scripts, one for each service:

```text
/etc/0x1/services/
├── consolation
├── dbus
└── sshd
```
- `/etc/0x1/oblivion` Runs when the `/sbin/poweroff` or `/sbin/reboot` are called, tasks that must be done before the system shuts down or reboots are run there.
