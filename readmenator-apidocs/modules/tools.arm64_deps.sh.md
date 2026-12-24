# `tools/arm64_deps.sh`

> Source: [tools/arm64_deps.sh:1](../../tools/arm64_deps.sh#L1) | language `sh` | coverage 60.0% | [API index](../index.md)

Libraries for the arm64 programs that need more than the cross C library: the full FreeDom, the light one and everything built from C++.

The static archives come from Debian's arm64 packages, fetched from snapshot.debian.org (which keeps every version) and pinned by SHA-256. They are only unpacked below the output directory: nothing is installed and no foreign architecture is enabled. The four libraries Debian does not ship in a usable static form are then cross-built by tools/build_freedom_deps.sh.  Usage: tools/arm64_deps.sh [--out DIR] [--sysroot DIR] [--jobs N]  Inputs: --out DIR      output directory (default: build/arm64-deps). --sysroot DIR  cross C library (default: /usr/aarch64-linux-gnu, Debian package libc6-dev-arm64-cross). --jobs N       parallel build jobs (default: online CPU count). --help         print this help and exit.  Outputs: DIR/root    unpacked packages: headers, archives, libgcc, libstdc++ DIR/prefix  pixman, HarfBuzz, Cairo, libcurl, fonts, root certificates DIR/cross.ini, DIR/cc, DIR/cxx  the compiler those were built with `make arm64` finds them there by itself.  Failure modes: Exits nonzero when a host tool or the cross C library is missing, a download fails, a SHA-256 does not match, or a build step fails. Finished steps are kept and skipped by the next run.

## Contents

- **Functions:** [`usage`](#usage), [`die`](#die), [`unpack_package`](#unpack_package), [`write_driver`](#write_driver)

## Functions

<a id="usage"></a>

### `usage`

`function` | [tools/arm64_deps.sh:62](../../tools/arm64_deps.sh#L62)

```bash
usage()
```

---

<a id="die"></a>

### `die`

`function` | [tools/arm64_deps.sh:66](../../tools/arm64_deps.sh#L66)

```bash
die()
```

---

<a id="unpack_package"></a>

### `unpack_package`

`function` | [tools/arm64_deps.sh:93](../../tools/arm64_deps.sh#L93)

```bash
unpack_package()
```

Download one package, check it and unpack it.

A stamp holds its hash.

---

<a id="write_driver"></a>

### `write_driver`

`function` | [tools/arm64_deps.sh:122](../../tools/arm64_deps.sh#L122)

```bash
write_driver()
```

Compiler drivers: clang with the cross C library and libstdc++.

Linking adds the start files and libraries clang would look for in a full GCC install. FreeDom's Makefile names x86-64 in two options; the drivers translate them.

---
