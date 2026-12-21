#!/bin/sh

CC=${CC:-cc}
CFLAGS='-Wall -Wextra -Werror -std=c23 -I include'

mkdir -p out/

compile()
{
	"$CC" $CFLAGS "src/$1.c" src/util.c -o "out/$2"
}

compile 'init' '0x1'
compile 'poweroff' 'poweroff'
compile 'reboot' 'reboot'
