# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.15.0] - 2026-12-25

### Added

- describe the new `xpt(8)` command architecture in `README.md` and `xpt.8`

### Changed

- support commands in `ecw.sh`
- replace `#define ... @...@` with `#mesondefine ...` in `config.h.in`
- redesign the `xpt(8)` command architecture
- restructure the `doc/man` directory

### Fixed

- fix `-f` flag in `rig.sh`
- fix preflight extraction and package replacement ordering in `manager.c`
- replace `Aq` macros with `Mt` in manual pages
- remove `LICENSE` sections from manual pages

### Removed

- drop the shell completions

## [0.14.1] - 2026-12-04

### Added

- add support for `pkgmakedeps` and `pkgcheckdeps`
- add a `deps` command to `ebs.sh`
- add opt-out documentation compression in `ebs.sh`

### Changed

- do not print a table when stdin is not a tty in `database.c`

## [0.14.0] - 2026-11-26

### Added

- add support for a `files/` directory in `ebs.sh`
- add opt-out libtool cleanup in `ebs.sh`
- add `rswc` support in `ebs.sh`
- mount `efivarfs` if available in `ecw.sh`
- add an `-f` flag to `rig.sh`
- show a message when downloading in `xpt_package_install_from_repo`
- add a `.shellcheckrc` file

### Changed

- use `bsdtar` and set `uid` and `gid` to 0 when creating archives in `ebs.sh`
- improve prose in `README.md`
- polish the `xpt(8)` help message
- clean up and improve `ecw(8)`, `mkfhs(1)`, and `rig(1)`
- replace `perror` calls with `strerror`

### Fixed

- prevent `xpt.manifest` and `xpt.tree` from being inserted in the database
- improve `SEE ALSO` ordering in all manual pages
- redirect `stderr` and `stdout` of triggers to `/dev/null`
- do not print an error in `repo_index_lookup`
- improve build reproducibility in `ebs.sh`
- improve the `ebs(1)` and `rig(1)` help messages
- fix the `-l` package table in `database.c`

### Removed

- do not print a warning when a trigger is not found
- remove `aria2c` support from `ebs(1)`
- drop `pkgcheck=` from `ebs(1)`
- drop the `install_to_toolchain` functionality from `ebs(1)` and `ebs(5)`
- remove `werror=true` from `meson.build`

## [0.13.2] - 2026-10-18

### Added

- add `/build/` and `/.cache/` to `.gitignore`
- add missing entries to `ebs(5)`

### Changed

- move doxygen installation to the bottom of `meson.build`

### Fixed

- fix manpage reference in `ecw.sh`
- correct inaccuracies in `ebs(5)`

### Removed

- do not create `LOCALSTATEDIR/cache/xpt.packages` or `LOCALSTATEDIR/lib/xpt` in `xpt/meson.build`

## [0.13.1] - 2026-10-18

### Changed

- update the hello formula to 0.1.5
- use `--strict` when verifying checksums in ebs
- expand checksum algorithm support list in ebs

### Fixed

- improve the decompression subsystem in ebs

## [0.13.0] - 2026-10-18

### Added

- add a basic color output system
- add basic shell completions for `bash`

### Changed

- migrate the codebase to C89
- move the lockfile path to `DESTDIR/LOCALSTATEDIR/lib/xpt/xpt.lock`
- replace `_GNU_SOURCE` and `_XOPEN_SOURCE=700` calls with `_DEFAULT_SOURCE`

## [0.12.0] - 2026-10-16

### Changed

- refactor `xpt/main.c`
- merge the `-Q` and `-I` commands to `-Q` (`xpt/main.c`)
- make mkfhs usr-merge compliant

### Fixed

- update header list in `libxpt(3)`
- use `XPT_EX_NOINPUT` when checking for a missing package in `main.c`
- free `license` and `homepage` in `delete_package_info`
- delete redundant directory creation block in `manager.c`
- use `S_ISREG` in `is_file`
- skip leading `./`, if any, in `preflight_payload`
- extract `xpt.manifest` and `xpt.tree` to temporary files and resolve dependencies before extracting the payload
- remove obsolete `xptver` check from `xpt/main.c`
- use portable symlink creation in `mkfhs.sh`
- use `help` instead of `--help` in `mkfhs.sh`
- use a `no_networking_error` helper in `xpt/main.c`
- replace the `-Ip` example in `xpt(8)`
- standardize the ebt help footer

### Removed

- remove unused `internal/lockfile.h` header
- remove duplicated declarations from various internal headers
- remove unused `internal/manager.h` header
- remove unused function `item_exists` from `common.c`
- remove unused function `database_update` from `database.c`

## [0.11.0] - 2026-10-13

### Added

- add support for `EBS_SKIP_CLEANUP`, `EBS_RESUME`, and `EBS_FORCE_DOWNLOAD` in `ebs.sh`
- support line-comments in `xpt.d/index` files
- add an `xpt.d/index` example
- add doxygen api docs generation support
- add docblocks to xpt headers
- add examples to `xpt(8)`

### Changed

- split `doc/meson.build` into subdirectories
- rewrite the libxpt `pkg-config` documentation
- update example ebs formula
- update example `xpt.d/index` repository urls
- use action in xpt usage text
- install licenses in `meson.build`
- install `README.md` and `CHANGELOG.md` in `meson.build`
- move internal libfetch and libxpt headers to `include/`
- add `SPDX-License-Identifier` to `LICENSE`
- use a `github/gitignore`-based gitignore
- use proper YAML in `THIRD-PARTY-LICENSES`

### Fixed

- improve overview prose in `README.md`
- clarify descriptions and tables in `README.md`

## [0.10.2] - 2026-10-11

### Fixed

- declare openssl as dependency in libfetch

## [0.10.1] - 2026-10-11

### Changed

- improve the `doc/examples/ebs.formula` structure
- use explicit arguments for aria2c in `ebs.sh`

## [0.10.0] - 2026-10-10

### Added

- run triggers after install in `manager.c`
- add a `triggers=` list to `manifests.c`
- add a basic triggers runner in `triggers.c`
- add an example trigger
- add an `AUTHORS` section in manpages
- add day numbers to manpages

### Changed

- use docblocks for exit statuses
- move `config.h.in` to project root
- show `datadir` in `xpt_print_build_info`
- split libxpt headers
- change `networking: yes/no` to `networking: enabled/disabled` in `libxpt/common.c`
- use oxford comma on -h short description in `xpt/main.c`
- expand the `mkfhs` directory list
- improve ebs build cleanup and error handling

### Fixed

- fix `fetchIO_write` in `libfetch/common.c`
- fix install order in `libxpt/manager.c`
- remove blank lines between include definitions
- standardize blank lines in internal headers

## [0.9.0] - 2026-10-08

### Added

- add docblocks to public `xpt.h` functions
- format all c source files and headers
- properly format and standardize the ebt scripts
- quick start section in README.md
- xpt/libxpt guard in meson.build

### Changed

- drop redundancy and modernize README.md
- usage section in README.md
- specify the tools used by scripts/fmt.sh in CONTRIBUTING.md
- simplify the fmt.sh syntax

### Fixed

- do not append prefixes to paths called in conf.set_quoted
- formatting in libxpt/repo.c and xpt/main.c
- doc/ path in test_ebs.sh
- minor improvements to `libxpt(3)`, `rig(1)`, `xpt(8)` and `xpt.manifest(5)`
- include `libfetch/fetch.h` in `libfetch/common.h`

## [0.8.0] - 2026-08-09

### Added

- package-file ownership awareness in install/uninstall
- virtual packages / capability system (`provides=`)
- "known limitations" section in README.md
- transactions in the database
- xpt.index(5) manpage
- examples for xpt.index and xpt.manifest
- ebt rig: repository index generator script
- xpt_repos_getpkginfo() in libxpt and a -Q command in xpt

### Changed

- rename docs -> doc
- expand and fix issues in the xpt(8) help text
- add modular options to meson.build

### Removed

- ROADMAP.md

## [0.7.0] - 2026-08-08

### Added

- scripts/fmt.sh script for code formatting
- CONTRIBUTING.md
- unit test for invalid/non-existent manifests
- integration test for checksum mismatch (ebs)

### Changed

- use dl.juanvel400.com/hello example package instead of GNU hello
- format various source files
- improve consistency in README.md and manpages
- fix shellcheck warnings in ebt
- improve the CLI UX; use the lock only in mutable actions

### Removed

- openssl-compat from libfetch

## [0.6.1] - 2026-08-08

### Added

- basic test suite (unit tests for manifest parsing and dependency resolver, integration test for ebs formula builds)
- documentation and configuration sections in README
- CHANGELOG.md and ROADMAP.md

## [0.6.0] - 2026-08-07

### Added

- ebs build system merged into the xpt codebase
- manpages for ebs(1), ebs(5), ecw(8), xpt.manifest(5) and xpt.tree(5)
- example ebs formula in docs/examples

### Changed

- VERSION file is now the single source of truth for the project version
- meson.build and docs/meson.build formatting cleanup

## [0.5.2] - 2026-08-07

### Added

- license, homepage and build_epoch manifest fields
- support for building with networking disabled

### Fixed

- path traversal protection
- meaningful exit codes via XPT_EX_*

## [0.5.1] - 2026-08-06

### Added

- xpt_print_build_info() in libxpt and a -B command in xpt
- static linking for the xpt binary

## [0.5.0] - 2026-08-06

### Added

- libxpt as an installable, separate library with its own manpage
- xpt_ prefix on all exposed libxpt functions

### Changed

- migrated the build system from Makefiles to Meson
- use proper sysconfdir/localstatedir paths in libxpt

### Fixed

- treefile is now deleted on installation; empty directories created correctly

## [0.4.2] - 2026-08-04

### Added

- sha256 checksum verification in package_install_from_repo
- file tracking database

## [0.4.1] - 2026-08-03

### Added

- database_printinfo() in libxpt and a -I command in xpt
- basic README

### Changed

- migrated the local database backend from gdbm to sqlite3

## [0.4.0] - 2026-08-03

### Added

- basic lockfile to prevent concurrent runs
- separate xpt/Makefile

### Changed

- dropped long-options, standardized the usage text

## [0.3.2] - organization improvements

### Changed

- dropped xpt-make.sh cleaned up the Makefile, adopted clang-format

## [0.3.1] - 2026-07-25

### Fixed

- added `-lssl` and `-lcrypto` to Makefile

## [0.3.0] - 2026-07-25

### Added

- basic repo fetching
- basic dependency resolving
- basic package downloading

### Changed

- added `-lz` to LDFLAGS, updated LICENSE contents

## [0.2.0] - 2026-07-23

### Added

- --list-packages function
- --package-tree function

### Fixed

- empty directories are now removed when uninstalling a package

## [0.1.2] - 2025-10-09

### Fixed

- database.c error

### Changed

- overall improvements in xpt-make.sh

## [0.1.1] - 2025-10-09

### Added

- dist target in Makefile

## [0.1.0] - 2025-10-09

### Added

- versioning support
- uninstall support
- gdbm-based database
- basic package_install function
- basic manifest parsing
- basic .tar.gz extractor
- first functional release of xpt
