#include "config.h"
#include <internal/colorize.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <xpt/info.h>
#include <xpt/package.h>
#include <xpt/status.h>

static void usage(void) { fprintf(stderr, "usage: xpt help [-B]\n"); }

int cmd_help(int argc, char **argv)
{
    int ch;

    optind = 1;
    while ((ch = getopt(argc, argv, "B")) != -1) {
        switch (ch) {
        case 'B':
            xpt_print_build_info(stdout);
            return XPT_EX_OK;
        case '?':
        default:
            usage();
            return XPT_EX_USAGE;
        }
    }

    fprintf(stderr, "xpt %s (%s)\n", XPT_VERSION, XPT_ARCH);
    fprintf(stderr, "usage: xpt [command [args ...]]\n");

    printf("\nxpt is a package-management utility designed to install,\n"
           "remove, and administer .xpt packages. it is designed as\n"
           "both a high-level and a medium-level interface for package\n"
           "management.\n\n");

    printf("commands:\n");
    printf("   %-10s %s\n", "install", "install a package");
    printf("   %-10s %s\n", "remove", "remove a package");
    printf("   %-10s %s\n", "show", "query a package");
    printf("   %-10s %s\n", "help", "show this message");
#if !XPT_DISABLE_NETWORKING
    printf("   %-10s %s\n", "sync", "synchronize network repositories");
#endif

    return XPT_EX_OK;
}
