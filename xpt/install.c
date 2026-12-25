#include "config.h"
#include <errno.h>
#include <internal/colorize.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <xpt/lock.h>
#include <xpt/package.h>
#include <xpt/status.h>

static void usage(void)
{
    fprintf(stderr, "usage: xpt install [-qn] [-d destdir] package ...\n");
}

int cmd_install(int argc, char **argv)
{
    int ch, i, err, lock, deps = 1;
    int ret = XPT_EX_OK;
    int log = XPT_LOG_OK;
    struct stat st;
    const char *destdir = "/";

    optind = 1;
    while ((ch = getopt(argc, argv, "qnd:")) != -1) {
        switch (ch) {
        case 'q':
            log = XPT_LOG_NO;
            break;
        case 'n':
            deps = 0;
            break;
        case 'd':
            destdir = optarg;
            break;
        case '?':
        default:
            usage();
            return XPT_EX_USAGE;
        }
    }

    argc -= optind;
    argv += optind;

    if (argc <= 0) {
        usage();
        return XPT_EX_USAGE;
    }

    lock = xpt_lock_acquire(destdir);
    for (i = 0; i < argc; i++) {
        if (stat(argv[i], &st) != 0 || !S_ISREG(st.st_mode)) {

#ifndef XPT_DISABLE_NETWORKING
            err = xpt_package_install_from_repo(argv[i], destdir, log, deps);
#else
            xpt_print_err("%s: %s\n", argv[i], strerror(ENOENT));
            err = XPT_EX_NOINPUT;
#endif
        } else {
            err = xpt_package_install(argv[i], destdir, log, deps);
        }

        if (err != XPT_EX_OK && ret == XPT_EX_OK)
            ret = err;
    }
    xpt_lock_release(lock);

    return ret;
}
