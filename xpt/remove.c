#include "xpt/lock.h"
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <xpt/package.h>
#include <xpt/status.h>

static void usage(void)
{
    fprintf(stderr, "usage: xpt remove [-q] [-d destdir] package ...\n");
}

int cmd_remove(int argc, char **argv)
{
    int ch, i, lock, err;
    int ret = XPT_EX_OK;
    int log = XPT_LOG_OK;
    const char *destdir = "/";

    optind = 1;
    while ((ch = getopt(argc, argv, "qd:")) != -1) {
        switch (ch) {
        case 'q':
            log = XPT_LOG_NO;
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
        err = xpt_package_remove(argv[i], destdir, log);

        if (err != XPT_EX_OK && ret == XPT_EX_OK)
            ret = err;
    }
    xpt_lock_release(lock);

    return ret;
}
