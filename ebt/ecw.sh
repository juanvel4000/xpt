#!/bin/sh

set -eu

# ecw (ecw chroot wrapper): a script to chroot safely to a directory

mount_bind() {
    [ -d "$2" ] || mkdir -p "$2"
    mount --rbind "$1" "$2" || {
        echo "! cannot mount '$1' to '$2'" >&2
        exit 1
    }

    mount --make-rslave "$2" || {
        echo "! cannot make '$2' recursively slave" >&2
        exit 1
    }
}

resolv_conf() {
    if [ ! -f "$1/etc/resolv.conf" ]; then
            mkdir -p "$1/etc"
            echo "nameserver 1.1.1.1" >"$1/etc/resolv.conf"
        fi
    fi
}

unmount() {
    umount -R "$1" || {
        echo "! error unmounting '/$(basename "$1")'" >&2
        exit 1
    }
}

unmount_all() {
    unmount "$1/run"
    unmount "$1/tmp"
    unmount "$1/sys"
    unmount "$1/proc"
    unmount "$1/dev"
}

mount_all() {
    mount_bind "/dev" "$1/dev"
    mount_bind "/sys" "$1/sys"

    mount -t tmpfs tmpfs "$1/tmp"
    mount -t tmpfs tmpfs "$1/run"
    mount -t proc proc "$1/proc"

    if [ -d "/sys/firmware/efi/efivars" ]; then
        mkdir -p "$1/sys/firmware/efi/efivars"
        mount -t efivarfs efivarfs "$1/sys/firmware/efi/efivars"
    fi
}

do_chroot() {
    chroot_dir="$1"
    shift

    trap 'rc=$?; unmount_all "$chroot_dir"; exit "$rc"' EXIT
    trap 'exit 1' HUP INT TERM

    mount_all "$chroot_dir"

    chroot "$chroot_dir" "$@"
}

[ -n "${1:-}" ] || {
    echo "usage: ecw chroot [cmd [args ...]]" >&2
    exit 1
}

[ "$(id -u)" -eq 0 ] || {
    echo "! run as root" >&2
    exit 1
}

dir="$1"
shift

[ -d "$dir" ] || {
    echo "! '$dir' does not exist" >&2
    exit 1
}

if [ "$#" -eq 0 ]; then
    for shell in \
        /bin/sh /usr/bin/sh /bin/bash /usr/bin/bash \
        /bin/dash /usr/bin/dash /bin/zsh /usr/bin/zsh \
        /bin/fish /usr/bin/fish /bin/ksh /usr/bin/ksh \
        /bin/csh /usr/bin/csh /bin/tcsh /usr/bin/tcsh \
        /bin/ash /usr/bin/ash /bin/busybox /usr/bin/busybox \
        /bin/mksh /usr/bin/mksh /bin/yash /usr/bin/yash \
        /bin/elvish /usr/bin/elvish /bin/xonsh /usr/bin/xonsh \
        /bin/rc /usr/bin/rc /bin/shush /usr/bin/shush; do
        if [ -f "$dir/$shell" ]; then
            set -- "$shell"
            break
        fi
    done

    [ "$#" -gt 0 ] || {
        echo "! no shell found in '$dir'" >&2
        exit 1
    }
fi

resolv_conf "$dir"
do_chroot "$dir" "$@"
