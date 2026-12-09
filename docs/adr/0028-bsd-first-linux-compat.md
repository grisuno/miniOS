# ADR-0028: BSD-first native design with Linux as a compatibility surface

Status: accepted

## Context

MiniOS runs Linux binaries unmodified and also owns a native ABI, kernel,
shell, desktop and toolchain. The project wants the usability of a small
Linux but the design and security philosophy of the BSDs. The two goals
pull in different directions: Linux compatibility asks for Linux syscall
semantics and interfaces (including `seccomp-bpf`, `prctl` and
`/proc/self/exe`), while the BSD tradition asks for explicit,
least-privilege, per-process sandboxing (pledge, unveil, Capsicum) and a
small trusted core. The project also rejects security machinery that
originates in NSA/CIA programs, in particular SELinux and LSM-style
mandatory access control.

## Decision

1. The native layer is BSD-first. Security is explicit code in the syscall
   dispatcher and the VFS, not a pluggable module framework. No SELinux,
   AppArmor, Smack, Tomoyo or LSM infrastructure is adopted.
2. The native sandbox model is `pledge`/`unveil` (OpenBSD) plus Capsicum
   capability mode and per-fd rights (FreeBSD), with `chroot` as the coarse
   primitive.
3. Linux ABI compatibility is a separate layer. `seccomp-bpf` stays only as
   an in-house Linux ABI compatibility surface so sandboxed Linux binaries
   and FreeDom keep working; it is never the native model. The same holds
   for `prctl` and `/proc/self/exe`.
4. Dependency provenance is data: `PROVENANCE.json` classifies every
   vendored dependency and `tools/check_provenance.py` fails lint on an
   unclassified or forbidden entry. Origin categories are recorded, not
   inferred.
5. The base system stays in C built by the project toolchain. Existing
   language runtimes remain product features; no runtime is adopted for
   external recommendation.

## Consequences

- Two layers must stay honest: a Linux binary keeps running, and a native
  program can be sandboxed without Linux interfaces.
- Removing `seccomp-bpf` would be a separate decision with a compatibility
  cost, not a security cleanup.
- The provenance manifest becomes a maintenance task whenever a dependency
  is added or updated.
- Multi-user credentials and file permissions are a prerequisite for
  pledge/Capsicum to mean anything, so F1 precedes F2.
