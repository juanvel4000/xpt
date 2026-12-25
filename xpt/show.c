#include <internal/colorize.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <xpt/package.h>
#include <xpt/status.h>

static void usage(void)
{
    fprintf(stderr, "usage: xpt show [-Vfl] [-d destdir] package ...\n");
}

int cmd_show(int argc, char **argv)
{
    int ch, i, err;
    int version_only = 0;
    int files_only = 0;
    int ret = XPT_EX_OK;
    const char *destdir = "/";
    char *version;

    optind = 1;
    while ((ch = getopt(argc, argv, "Vfd:")) != -1) {
        switch (ch) {
        case 'd':
            destdir = optarg;
            break;
        case 'V':
            files_only = 0;
            version_only = 1;
            break;
        case 'f':
            files_only = 1;
            version_only = 0;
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

    for (i = 0; i < argc; i++) {
        if (version_only == 1) {
            version = xpt_package_getversion(argv[i], destdir);
            if (!version) {
                xpt_print_err("package not found");
                err = XPT_EX_NOINPUT;
                continue;
            }

            printf("%s@%s\n", argv[i], version);
        } else if (files_only == 1) {
            if (argc > 1)
                printf("%s:\n", argv[i]);

            err = xpt_package_listfiles(argv[i], destdir);
        } else {
            err = xpt_package_printinfo(argv[i], destdir);
        }

        if (err != XPT_EX_OK && ret == XPT_EX_OK)
            ret = err;
    }

    return ret;
}
