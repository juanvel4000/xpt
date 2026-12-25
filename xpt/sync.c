#include <stdio.h>
#include <unistd.h>
#include <xpt/repos.h>
#include <xpt/status.h>

static void usage(void) { fprintf(stderr, "usage: xpt sync [-d destdir]"); }
int cmd_sync(int argc, char **argv)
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

    return xpt_repos_sync(destdir);
}
