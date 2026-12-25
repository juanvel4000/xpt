#include <internal/colorize.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <xpt/package.h>
#include <xpt/status.h>

static void usage(void) { fprintf(stderr, "usage: xpt list [-d destdir]\n"); }

int cmd_list(int argc, char **argv)
{
    int ch;
    const char *destdir = "/";

    optind = 1;
    while ((ch = getopt(argc, argv, "d:")) != -1) {
        switch (ch) {
        case 'd':
            destdir = optarg;
            break;
        case '?':
        default:
            usage();
            return XPT_EX_USAGE;
        }
    }

    return xpt_package_list(destdir, isatty(STDOUT_FILENO));
}
