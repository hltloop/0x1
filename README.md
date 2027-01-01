# 0x1

## Description

**0x1** is a simple init, made entirely in C with a stage-based approach.

## Dependencies

- C compiler
- POSIX compatible shell

## Installing

Configure and build it:

```sh
./configure --prefix=/usr
make
```

And as root install it:

```sh
make install
```

P.S. This is going to install `/sbin/poweroff`, `/sbin/reboot` and `/sbin/0x1`.

## How it works

### 0x1

**0x1** runs in two stages with a dedicated shutdown stage:

- `/etc/0x1/genesis`: Runs when the init is initialized, is responsible for mount the pseudo-filesystems, set the hostname, define the keyboard layout, create `/run/0x1/` and more.
- `/etc/0x1/services`: A folder with multiple scripts, one for each service:

```text
/etc/0x1/services/
├── consolation
├── dbus
└── sshd
```
- `/etc/0x1/oblivion` Runs when the `/sbin/poweroff` or `/sbin/reboot` are called, tasks that must be done before the system shuts down or reboots are run there.

### 0x1c

**0x1c** (0x1 controller) is a handler written fully in POSIX shell to control services, having three options:

- `start <service>`: Looks for `/run/0x1/<service>.down` and removes it, allowing 0x1 to start it again.
- `stop <service>`: Creates `/run/0x1/<service>.down` and reads `/run/0x1/<service>.pid`, killing the service by its PID.
- `restart <service>`: Pretty similar to `stop`, but it reads `/run/0x1/<service>.pid`, killing the service by its PID without creating `/run/0x1/<service>.down`, allowing 0x1 to start it again.

P.S. All three commands support `all` as an service.

## Examples

Example of `genesis`, `oblivion` and `services/` are available in [examples](examples/) folder.

## License

This project is under GNU GPL v3. Check [LICENSE](LICENSE).
