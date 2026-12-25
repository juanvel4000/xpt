xpt_link_args = []
if get_option('static')
    xpt_link_args += ['-static']
endif

install_emptydir(join_paths(get_option('sysconfdir'), 'xpt.d'))

executable(
    'xpt',
    files(
        'help.c',
        'install.c',
        'list.c',
        'remove.c',
        'show.c',
        'sync.c',
        'xpt.c',
    ),
    link_args: xpt_link_args,
    c_args: xpt_c_args,
    dependencies: libxpt_dep,
    include_directories: inc,
    install: true,
)
