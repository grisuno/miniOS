#!/usr/bin/env bash
# Libraries for the arm64 programs that need more than the cross C library:
# the full FreeDom, the light one and everything built from C++.
#
# The static archives come from Debian's arm64 packages, fetched from
# snapshot.debian.org (which keeps every version) and pinned by SHA-256. They
# are only unpacked below the output directory: nothing is installed and no
# foreign architecture is enabled. The four libraries Debian does not ship in a
# usable static form are then cross-built by tools/build_freedom_deps.sh.
#
# Usage:
#   tools/arm64_deps.sh [--out DIR] [--sysroot DIR] [--jobs N]
#
# Inputs:
#   --out DIR      output directory (default: build/arm64-deps).
#   --sysroot DIR  cross C library (default: /usr/aarch64-linux-gnu, Debian
#                  package libc6-dev-arm64-cross).
#   --jobs N       parallel build jobs (default: online CPU count).
#   --help         print this help and exit.
#
# Outputs:
#   DIR/root    unpacked packages: headers, archives, libgcc, libstdc++
#   DIR/prefix  pixman, HarfBuzz, Cairo, libcurl, fonts, root certificates
#   DIR/cross.ini, DIR/cc, DIR/cxx  the compiler those were built with
#   `make arm64` finds them there by itself.
#
# Failure modes:
#   Exits nonzero when a host tool or the cross C library is missing, a
#   download fails, a SHA-256 does not match, or a build step fails. Finished
#   steps are kept and skipped by the next run.
set -euo pipefail

readonly SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
readonly REPO_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
readonly SNAPSHOT="https://snapshot.debian.org/archive/debian/20261224T000000Z/pool/main"
readonly TRIPLET="aarch64-linux-gnu"
readonly GCC_SERIES="16"
readonly REQUIRED_TOOLS="curl sha256sum dpkg-deb clang clang++ ld.lld llvm-ar llvm-ranlib llvm-strip pkg-config"
# Pool path and SHA-256 of each package.
readonly PACKAGES="
f/freetype/libfreetype-dev_2.15.0+dfsg-1_arm64.deb acb66857a26a186628e911b7e333bbd6b71e59b2220bbe431b43abc5b693d619
f/fontconfig/libfontconfig-dev_2.17.1-5_arm64.deb 25cd7f979865fb0fbb63282cbadd90f071e5e2d799313dbb4259a162e7322bc6
e/expat/libexpat1-dev_2.11.0-2_arm64.deb 0663a415461b334f23baffd6f96972926f55b522e5fe40b0158b76a6223bf883
libp/libpng1.6/libpng-dev_1.6.59-1_arm64.deb e2078ed009b5cb1b605cba4ebd8f22b3cb3fafd5b9ec42e8557e1f2a0a0b387c
z/zlib/zlib1g-dev_1.3.dfsg+really1.3.2-4_arm64.deb d965d85041a0443a07606a65b2bf9329c43efef9871d7dcbbd8131857b086e8f
libj/libjpeg-turbo/libjpeg62-turbo-dev_3.1.3-4_arm64.deb 96032c7386cc2a47560f72659f5af806084a7d846ff1b394f3e147d03ef677d6
libw/libwebp/libwebp-dev_1.6.0-0.1_arm64.deb 1a1ad212888919ef9096332108be9eae26aead4c92db744e62684201795d1aea
libw/libwebp/libsharpyuv-dev_1.6.0-0.1_arm64.deb 2943f4c2df97ef0d4d3534f893af6141f5f7c186714e88f66f3dae4ef1d38c8e
o/openssl/libssl-dev_3.6.5-2_arm64.deb e230cce181d044ed6b6a0f858ea2a5e5b695bf30b00aa923939521ddedca9dcc
b/brotli/libbrotli-dev_1.2.1-1_arm64.deb c9972f7b93a848be64e077222a4e38fbe137e7366f917a952cecd67219f55d42
b/bzip2/libbz2-dev_1.0.8-7_arm64.deb 8cb8040ef183692f282976eb2b6414191969ca606ab94cebae8ed6cbe497389b
libz/libzstd/libzstd-dev_1.6.0+dfsg-1_arm64.deb 62a87c553baf4f54365c4c10904e5c16f813f342d8b50c19bb31d02cb5c3395d
g/gcc-16-cross/libstdc++-16-dev-arm64-cross_16.2.0-9cross1_all.deb 96746bebdf72f39a854b059b7402a230173c7b85288d42bd47607fa8eda9a9ff
g/gcc-16-cross/libgcc-16-dev-arm64-cross_16.2.0-9cross1_all.deb 038d6307075deee3efcb82565672089dcccef6241eee65127df6f4dbaa660ca6
l/lexbor/liblexbor-dev_3.0.1-1_arm64.deb 68216caf956dcb61031db51cdeba45f4b2923db9dd45a26e0ddcbafa048a3aec
"

OUT="${REPO_DIR}/build/arm64-deps"
SYSROOT="/usr/${TRIPLET}"
JOBS="$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 1)"

usage() {
    sed -n '2,/^set -euo pipefail/p' "$0" | sed '$d' | sed 's/^# \?//'
}

die() {
    echo "arm64_deps: $*" >&2
    exit 1
}

while [ $# -gt 0 ]; do
    case "$1" in
        --out)     OUT="${2:?--out needs an argument}"; shift 2 ;;
        --sysroot) SYSROOT="${2:?--sysroot needs an argument}"; shift 2 ;;
        --jobs)    JOBS="${2:?--jobs needs an argument}"; shift 2 ;;
        --help|-h) usage; exit 0 ;;
        *)         echo "arm64_deps: unknown argument: $1" >&2; usage >&2; exit 2 ;;
    esac
done

for tool in ${REQUIRED_TOOLS}; do
    command -v "${tool}" >/dev/null 2>&1 || die "missing host tool: ${tool}"
done
[ -f "${SYSROOT}/lib/libc.a" ] || die "no cross C library in ${SYSROOT} (Debian: libc6-dev-arm64-cross)"

mkdir -p "${OUT}/packages" "${OUT}/root"
OUT="$(cd "${OUT}" && pwd)"
readonly USR="${OUT}/root/usr"
readonly LIBDIR="${USR}/lib/${TRIPLET}"
readonly GCC_DIR="${USR}/lib/gcc-cross/${TRIPLET}/${GCC_SERIES}"

# Download one package, check it and unpack it. A stamp holds its hash.
unpack_package() {
    local pool="$1" sha="$2" file
    file="${OUT}/packages/$(basename "${pool}")"
    [ -f "${file}.done" ] && [ "$(cat "${file}.done")" = "${sha}" ] && return 0
    if [ ! -f "${file}" ]; then
        curl -sSfL --proto '=https' --tlsv1.2 --retry 3 -o "${file}.part" "${SNAPSHOT}/${pool}" \
            || die "download failed: ${pool}"
        mv "${file}.part" "${file}"
    fi
    echo "${sha}  ${file}" | sha256sum -c --status - || { rm -f "${file}"; die "SHA-256 mismatch: ${pool}"; }
    dpkg-deb -x "${file}" "${OUT}/root"
    printf '%s' "${sha}" > "${file}.done"
}

while read -r pool sha; do
    [ -z "${pool}" ] || unpack_package "${pool}" "${sha}"
done <<< "${PACKAGES}"

# pkg-config files name /usr; point them at the unpacked tree. libfreetype.a
# and others then resolve there and never to the host's x86-64 archives.
mkdir -p "${OUT}/pkgconfig"
for pc in "${LIBDIR}/pkgconfig"/*.pc "${USR}/share/pkgconfig"/*.pc; do
    [ -f "${pc}" ] || continue
    sed "s#^prefix=/usr#prefix=${USR}#; s#=/usr/#=${USR}/#g" "${pc}" > "${OUT}/pkgconfig/$(basename "${pc}")"
done

# Compiler drivers: clang with the cross C library and libstdc++. Linking adds
# the start files and libraries clang would look for in a full GCC install.
# FreeDom's Makefile names x86-64 in two options; the drivers translate them.
write_driver() {
    local out="$1" compiler="$2" includes="$3" libs="$4"
    cat > "${out}" <<EOF
#!/bin/sh
link=1
for a in "\$@"; do
    shift
    case "\$a" in
        -fcf-protection=*) ;;
        -DBUILD_TARGET_X86_64) set -- "\$@" -DBUILD_TARGET_AARCH64 ;;
        *) set -- "\$@" "\$a" ;;
    esac
done
for a in "\$@"; do case "\$a" in -c|-S|-E|-M|-MM|--version|-print*|-r|-dumpmachine) link=0 ;; esac; done
set -- --target=${TRIPLET} -w ${includes} -isystem ${SYSROOT}/include -idirafter ${USR}/include -idirafter ${USR}/include/${TRIPLET} "\$@"
[ \$link = 0 ] && exec ${compiler} "\$@"
exec ${compiler} "\$@" -static -nostdlib -fuse-ld=lld -Wl,-z,max-page-size=65536,--image-base=0x400000 \\
    ${SYSROOT}/lib/crt1.o ${SYSROOT}/lib/crti.o ${GCC_DIR}/crtbeginT.o \\
    -L${LIBDIR} -L${GCC_DIR} -L${SYSROOT}/lib \\
    -Wl,--start-group ${libs} -lm -lc -lgcc -lgcc_eh -Wl,--end-group ${GCC_DIR}/crtend.o ${SYSROOT}/lib/crtn.o
EOF
    chmod +x "${out}"
}
readonly CXX_INC="${SYSROOT}/include/c++/${GCC_SERIES}"
CXX_ROOT="${CXX_INC}"
[ -d "${CXX_ROOT}" ] || CXX_ROOT="${USR}/${TRIPLET}/include/c++/${GCC_SERIES}"
[ -d "${CXX_ROOT}" ] || die "no libstdc++ headers in ${CXX_ROOT}"
write_driver "${OUT}/cc" clang "" ""
write_driver "${OUT}/cxx" clang++ "-nostdinc++ -isystem ${CXX_ROOT} -isystem ${CXX_ROOT}/${TRIPLET} -isystem ${CXX_ROOT}/backward" "-lstdc++"

cat > "${OUT}/pkg-config" <<EOF
#!/bin/sh
export PKG_CONFIG_LIBDIR="${OUT}/prefix/lib/pkgconfig:${OUT}/pkgconfig" PKG_CONFIG_PATH=
exec pkg-config --static "\$@"
EOF
chmod +x "${OUT}/pkg-config"

cat > "${OUT}/cross.ini" <<EOF
[binaries]
c = '${OUT}/cc'
cpp = '${OUT}/cxx'
ar = 'llvm-ar'
ranlib = 'llvm-ranlib'
strip = 'llvm-strip'
pkg-config = '${OUT}/pkg-config'
[host_machine]
system = 'linux'
cpu_family = 'aarch64'
cpu = 'armv8-a'
endian = 'little'
[properties]
needs_exe_wrapper = true
ipc_rmid_deferred_release = true
EOF

"${SCRIPT_DIR}/build_freedom_deps.sh" --prefix "${OUT}/prefix" --cache "${OUT}/cache" \
    --jobs "${JOBS}" --cross "${OUT}"
echo "arm64_deps: ok (${OUT})"
