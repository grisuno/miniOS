# ADR-0029: Lineage and language policy

## Status

Accepted (2026-12-08).

## Context

MiniOS is BSD-first native with a Linux ABI compatibility surface
(`docs/spec/philosophy.md`, ADR-0028). The project excludes security
technology from intelligence-agency programs: no SELinux, AppArmor, Smack,
Tomoyo, no pluggable LSM/MAC framework, and no dependency adopted because an
agency produced or recommended it. That exclusion applied to security
mechanisms but was not stated for languages and runtimes, which is where
"recommended by an agency" is easiest to smuggle in as a default.

## Decision

1. The system language is C, built by the project toolchain (miniGCC, `ld`,
   CVM). No language or runtime is adopted because a government agency
   recommends it. A memory-safety recommendation is not a design input; the
   existing safety contracts (loader validation, overflow checks, sanitize
   macros) are.
2. Existing runtimes (Lua, Lisp, MicroPython, CPython, Nuklear) stay as
   product features. They are not precedents for a new runtime.
3. Linux ABI compatibility is a surface, never the native model.
   `seccomp-bpf` stays implemented in-house only so Linux binaries that
   sandbox themselves keep working; native sandboxing is
   pledge/unveil/Capsicum. It is not a native security mechanism and no new
   filter language is built on it.
4. Every dependency carries a `PROVENANCE.json` entry (origin, license,
   upstream). The lineage audit of 2026-12-08 found no entry with an
   intelligence-agency origin; `tools/check_provenance.py` gates additions.

## Consequences

- A contributor proposing a new language, runtime or security framework
  must justify it on its own technical merit and record it here, never as
  "recommended by X".
- BSD lineage owns the kernel and userland; Linux lineage owns the
  compatibility ABI only.
