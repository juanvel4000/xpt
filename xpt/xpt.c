#include "config.h"
#include <cmd/help.h>
#include <cmd/install.h>
#include <cmd/list.h>
#include <cmd/remove.h>
#include <cmd/show.h>
#include <cmd/sync.h>
#include <internal/colorize.h>
#include <stdio.h>
#include <string.h>
#include <xpt/status.h>

static void usage(void)
{
    fprintf(stderr, "usage: xpt [command [args ...]]\n");
}

int main(int argc, char **argv)
{
    if (argc <= 1) {
        usage();
        return XPT_EX_USAGE;
    }

    if (strcmp(argv[1], "install") == 0) {
        return cmd_install(argc - 1, argv + 1);
    } else if (strcmp(argv[1], "remove") == 0) {
        return cmd_remove(argc - 1, argv + 1);
    } else if (strcmp(argv[1], "show") == 0) {
        return cmd_show(argc - 1, argv + 1);
    } else if (strcmp(argv[1], "sync") == 0) {
        return cmd_sync(argc - 1, argv + 1);
    } else if (strcmp(argv[1], "help") == 0) {
        return cmd_help(argc - 1, argv + 1);
    } else if (strcmp(argv[1], "list") == 0) {
        return cmd_list(argc - 1, argv + 1);
    } else if (strcmp(argv[1], "cook") == 0) {
        xpt_print_ok("xpt has burger cooking abilities\n");
        return XPT_EX_OK;
    } else if (strcmp(argv[1], "-V") == 0) {
        printf("xpt %s (%s)\n", XPT_VERSION, XPT_ARCH);
        return XPT_EX_OK;
    } else {
        usage();
        return XPT_EX_USAGE;
    }
}
