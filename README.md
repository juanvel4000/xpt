# xpt

![AUR Version](https://img.shields.io/aur/version/xpt)

a package-management suite for `.xpt` packages.

## features

- install/remove/list packages, dependency resolution, repo sync
- lightweight `libfetch` implementation derived from NetBSD
- sqlite3-backed local database storage
- simple zstd-based package format
- simple `key=value` package manifests
- POSIX `sh`-based post-install triggers
- virtual packages

## quick start

```sh
meson setup build --prefix=/usr --sysconfdir=/etc --localstatedir=/var --buildtype=release
meson compile -C build
meson test -C build
meson install -C build --strip
```

## dependencies

build-time dependencies include:

- meson
- a meson backend (e.g. ninja)
- libc
- a C compiler (e.g. `gcc`)
- pkgconf
- sqlite3
- libarchive (with zstd and tar support)
- zstd
- openssl (if networking is enabled)

> libfetch is built as part of the project when networking support is enabled.
>
> dynamically-linked builds require `libarchive`, `sqlite3`, `zstd`, and `openssl` as available libraries

## building

### configuration

xpt exposes several meson build-time options

| option       | type    | default    | description                                                                      |
| ------------ | ------- | ---------- | -------------------------------------------------------------------------------- |
| `static`     | boolean | `false`    | build a statically linked xpt executable, requires static dependencies available |
| `networking` | feature | `enabled`  | build libxpt with `libfetch` networking support                                  |
| `ebt`        | feature | `enabled`  | install the ebt build system                                                     |
| `doc`        | feature | `enabled`  | documentation                                                                    |
| `ebt_only`   | feature | `disabled` | only install ebt                                                                 |
| `tests`      | feature | `enabled`  | enable the test suite                                                            |
| `doxygen`    | feature | `auto`     | generate API documentation with doxygen                                          |

> set with, e.g.:
>
> ```sh
> meson setup build -Dstatic=true -Dnetworking=disabled \
>     -Debt=enabled -Ddoc=enabled -Debt_only=disabled \
>     -Dtests=enabled -Ddoxygen=disabled
> ```

### testing

the `tests/` directory provides a basic test suite for

- simple dependency resolution
- package manifest parsing
- ebs formula builds
- ebs checksum mismatch

these can be executed by running

```sh
meson test -C build
```

### installation

```sh
meson install -C build
```

## usage

xpt uses subcommands that reflect each available capability.

### `xpt install [-qn] [-d destdir] package ...`

install `package`s to `destdir`.

if `destdir` is none, defaults to `/`.

e.g.:

```sh
xpt install foo libfoo -q
```

| flag | means                            |
| ---- | -------------------------------- |
| `-n` | do not install dependencies      |
| `-q` | supress all output except errors |

### `xpt remove [-q] [-d destdir] package ...`

uninstall `package`s from `destdir`.

if `destdir` is none, defaults to `/`.

e.g.:

```sh
xpt remove foo libfoo -q
```

| flag | means                            |
| ---- | -------------------------------- |
| `-q` | supress all output except errors |

### `xpt show [-Vf] [-d destdir] package ...`

describe `package`s from `destdir`.

if `destdir` is none, defaults to `/`.

e.g.:

```sh
xpt show foo libfoo -f
```

| flag | means                                    |
| ---- | ---------------------------------------- |
| `-V` | only show the package's version and name |
| `-f` | list installed files                     |

xpt uses a unique verb-item argument system, lacking GNU-style long-options completely.

### `xpt sync [-d destdir]`

refresh `destdir`'s package repositories.

if `destdir` is none, defaults to `/`.

e.g.:

```sh
xpt sync
```

### `xpt list [-d destdir]`

list packages installed in `destdir`.

if `destdir` is none, defaults to `/`.

e.g.:

```sh
xpt list
```

## documentation

manual pages are installed when documentation is enabled at build time

| manpage           | describes                          |
| ----------------- | ---------------------------------- |
| `xpt(8)`          | the `xpt` cli                      |
| `libxpt(3)`       | the `libxpt` library api           |
| `ebs(1)`          | the ebs build system               |
| `ebs(5)`          | the ebs formula file format        |
| `ecw(8)`          | the ecw chroot wrapper             |
| `mkfhs(1)`        | creates a `hier(7)` directory tree |
| `rig(1)`          | generates an xpt.index             |
| `xpt.manifest(5)` | the xpt.manifest file format       |
| `xpt.tree(5)`     | the xpt.tree file format           |
| `xpt.index(5)`    | the xpt.index file format          |

> view the installed manual pages with `man`
>
> ```sh
> man 8 xpt
> ```

### doxygen

doxygen documentation based on the docblocks defined in `include/xpt`, is built when the `doxygen` binary is available.

by default, it is installed to `PREFIX/doc/xpt`.

## ebt

a build suite for xpt packages.

ebt bundles a set of tools written in POSIX `sh` for building `.xpt` packages from source.

### tools

- `mkfhs(1)`: creates a `hier(7)` directory tree in the specified directory
- `ecw(8)`: a wrapper around `chroot(8)` with better shell detection and proper bind mounting
- `ebs(1)`: a build system for `ebs(5)` formulae, producing `.xpt` packages
- `rig(1)`: a `xpt.index(5)` repository index generator

### installation

to install only ebt

```sh
meson setup build -Debt_only=enabled
meson install -C build
```

## standards & conventions

- [CHANGELOG.md](CHANGELOG.md): [Keep a Changelog](https://keepachangelog.com/en/1.1.0/)
- [VERSION](./VERSION): [SemVer](https://semver.org/spec/v2.0.0.html)
- `xpt(8)`: [POSIX.1-2008 Utility Conventions](https://pubs.opengroup.org/onlinepubs/9699919799/basedefs/V1_chap12.html)
- `libxpt(3)`, `xpt(8)`: [NO_COLOR](https://no-color.org)
- `mkfhs(1)`: [FHS 3.0](https://refspecs.linuxfoundation.org/FHS_3.0/fhs/index.html) and [usr-merge](https://wiki.debian.org/UsrMerge)

## known limitations

- offline installs do not resolve transitive dependencies.
- no GPG-signed repositories or packages yet
- package uninstall could use more polish

## project status

xpt is in active development. while functional, it is **not yet production-ready** for real-world usage. known limitations are documented above.

- [CHANGELOG.md](CHANGELOG.md) — release history
- [CONTRIBUTING.md](CONTRIBUTING.md) — how to report bugs and send patches

## license

[BSD-3-Clause](https://spdx.org/licenses/BSD-3-Clause.html), see [LICENSE](./LICENSE).

> third-party source is specified in [THIRD-PARTY-LICENSES](./THIRD-PARTY-LICENSES).
