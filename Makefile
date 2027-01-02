CC       = gcc
LD       = ld
OBJCOPY  = objcopy
QEMU    ?= qemu-system-x86_64

# Local machine config (NOT committed, see .gitignore). Copy your
# personal paths here once so plain `make run` / `make os.img` just work:
#   POKEMON_DIR = /home/you/tools/gb-recompiled/pokecrystal
-include config.mk

# The toolchain lives in three sibling repositories. Their locations are
# overridable so the image can be built against a checkout kept anywhere;
# `make sources` clones the ones that are missing and `make sources-update`
# pulls them, which is how the image is rebuilt from the latest upstream code
# instead of the prebuilt objects that ship in progs/.
GIT ?= git

MINIGCC_URL ?= https://github.com/grisuno/miniGCC
CVM_URL     ?= https://github.com/grisuno/cvm
LD_URL      ?= https://github.com/grisuno/ld

MINIGCC_DIR  ?= ../miniGCC
CVM_REPO_DIR ?= ../cvm
CVM_DIR      ?= $(CVM_REPO_DIR)/cvm2
LD_DIR       ?= ../ld

MICROPYTHON_URL ?= https://github.com/micropython/micropython
MICROPYTHON_DIR ?= ../micropython
MICROPYTHON_REF ?= v1.28.0

# CPython: the reference interpreter as a ring-3 static ELF (phase 3 in
# docs/spec/python.md), built from a sibling checkout exactly like the
# MicroPython port. Ships on MiniFS only when the checkout exists.
CPYTHON_URL ?= https://github.com/python/cpython
CPYTHON_DIR ?= ../cpython
CPYTHON_REF ?= v3.12.11
# pip rides pre-installed in site-packages (the wheel is a zip; `make
# sources` fetches it when missing) so the guest never needs HTTPS to
# bootstrap the installer. The six wheel is the offline install demo
# asset (docs/spec/python.md evidence).
CPYTHON_PIP_WHL ?= $(PROGS_DIR)/cpython/pip-24.3.1-py3-none-any.whl
CPYTHON_PIP_INDEX ?= https://pypi.org/pypi/pip/24.3.1/json
CPYTHON_DEMO_WHL ?= $(PROGS_DIR)/cpython/six-1.16.0-py2.py3-none-any.whl
CPYTHON_DEMO_INDEX ?= https://pypi.org/pypi/six/1.16.0/json

# Lua 5.4: the reference implementation built as a ring-3 static ELF, exactly
# like MicroPython (host gcc -static, Linux syscall ABI, ships on MiniFS).
LUA_URL ?= https://github.com/lua/lua
LUA_DIR ?= ../lua
LUA_REF ?= v5.4.7

NUKLEAR_URL ?= https://github.com/Immediate-Mode-UI/Nuklear
NUKLEAR_DIR ?= ../nuklear

# raycastlib: CC0 single-header C89 fixed-point raycaster, reference only
# for the doomedit DDA preview (never vendored, never linked). Cloned by
# `make sources` like every other sibling checkout so the reference is
# reproducible from its upstream alone.
RAYCASTLIB_URL ?= https://gitlab.com/drummyfish/raycastlib.git
RAYCASTLIB_DIR ?= ../raycastlib

FREEDOM_URL ?= https://github.com/grisuno/FreeDom
FREEDOM_DIR ?= ../FreeDom

# Nuked-OPL3: cycle-accurate YMF262 (OPL3) FM emulator, LGPL-2.1, pure C.
# Renders OPL3 audio to PCM at ring 3 (progs/src/opl3.c) fed to the kernel's
# SB16 driver through the MiniOS PCM syscalls.  The source rides on the host
# checkout; the LGPL relink/source obligations are met by shipping sources.
NUKED_OPL3_URL ?= https://github.com/nukeykt/Nuked-OPL3
NUKED_OPL3_DIR ?= ../nuked-opl3

Q2G_URL  ?= https://github.com/ozkl/quake2generic

# The toolchain binaries are built into a directory this repository owns.
# Several of the sibling repositories ship a committed binary next to their
# sources; using those would mean the image was not built from source at all,
# and one of them is not even executable in a fresh clone.
TOOLS_DIR   ?= build
LD_TOOL     ?= $(TOOLS_DIR)/ld
MINIGCC_BIN ?= $(TOOLS_DIR)/minigcc
CVM_BIN     ?= $(TOOLS_DIR)/cvm

SOURCE_REPOS = $(MINIGCC_DIR)=$(MINIGCC_URL) \
               $(CVM_REPO_DIR)=$(CVM_URL) \
               $(LD_DIR)=$(LD_URL)

CFLAGS_HOST = -std=c99 -Wall -Wextra -O2 -Iheaders
CFLAGS_DOOM = -std=gnu99 -Wall -O2 -DNORMALUNIX -DLINUX -DSNDSERV -D_DEFAULT_SOURCE \
              -Wno-unused-result -Wno-sign-compare -Wno-pointer-sign

BOOTDEFS = headers/arch/x86/boot/bootdefs.h

# Source search path: headers live in headers/ (kernel-owned .h, with the
# arch/drivers/kernel/net subpaths preserved), sources live in subdirs.
VPATH = kernel:kernel/mm:drivers:fs:net:arch/x86:arch/x86/boot:third_party/stb:third_party/xxhash:third_party/dlmalloc:third_party/miniz:headers

bootdef = $(shell sed -n 's/^#define[ \t]*$(1)[ \t]*\([0-9][0-9]*\).*/\1/p' $(BOOTDEFS))

SECTOR_BYTES        = $(call bootdef,SECTOR_BYTES)
STAGE2_LBA          = $(call bootdef,BOOT_STAGE2_LBA)
STAGE2_SECTORS      = $(call bootdef,BOOT_STAGE2_SECTORS)
KERNEL_LBA          = $(shell expr $(STAGE2_LBA) + $(STAGE2_SECTORS))
DISK_ALIGN_SECTORS  = 2048
# 34 MB: above the FAT16 cluster minimum every firmware accepts.
ESP_SECTORS         = 69632

QEMU_DRIVE = -drive file=os.img,format=raw,if=ide
QEMU_MEM   = -m 1G
# -smp boots a second vCPU: the AP runs the INIT/SIPI bring-up in smp.c,
# sets its own GS base and claims CLONE_VM threads through its per-CPU
# runqueue (work stealing in kernel/sched.c). The BSP keeps the global
# scan and all non-VM processes; the AP never touches the PIC, PS/2 or
# SB16. `smp` builtin reports per-CPU rq_hits/rq_steals/rq_drops.
QEMU_NIC   = -nic user,model=rtl8139 -smp 2
QEMU_AUDIO  = -audiodev pa,id=snd0 -machine pc,pcspk-audiodev=snd0 \
              -audiodev pa,id=snd1 -device sb16,iobase=0x220,irq=5,dma=1,audiodev=snd1
# CPU acceleration.  The default is NO acceleration (TCG).  KVM makes pure
# CPU-bound work fast, but it turns every IDE PIO port access into a VM-exit,
# so disk-heavy loads (loading DOOM's WAD, lsfs) get far slower under KVM than
# under TCG, which handles port I/O inline.  Enable KVM explicitly with
# `make run QEMU_ACCEL=-accel kvm` when the workload is CPU-bound.
QEMU_ACCEL  =

# KASLR randomizes the kernel image's physical base on every boot. Disable
# with `make ENABLE_KASLR=0` when a deterministic physical layout is wanted
# (e.g. register-level debugging of the boot path).
# Boyscout hardening flags (see CLAUDE.md critique response):
#   The in-kernel TLS engine is gone for good: net/tls*.c never link into
#   the image, 201/203 always answer -ENOSYS and 202 serves Linux futex(2)
#   (glibc's NPTL needs it; answering -ENOSYS aborts any threaded libc
#   program). Userspace TLS over plain sockets (tlsget/freedom) is the
#   only path. MINIOS_NO_TLS stays defined so tls.h keeps serving net.c
#   its inline tls_free_fd no-op.
#   ENABLE_AP_TIMER=1 gives each AP its own periodic LAPIC timer instead of
#     relying solely on the BSP IPI broadcast (default 0 = IPI mode).
TLS_FLAG = -DMINIOS_NO_TLS
KERN_TLS_OBJS =
ENABLE_AP_TIMER ?= 0
ifeq ($(ENABLE_AP_TIMER),1)
AP_TIMER_FLAG = -DMINIOS_AP_TIMER
else
AP_TIMER_FLAG =
endif
ENABLE_KASLR ?= 1
ifeq ($(ENABLE_KASLR),1)
KASLR_FLAG = -DKASLR
else
KASLR_FLAG =
endif

# The KASLR flag is a variable, not a file, so a flag change would otherwise
# leave a stale stage2.o behind. The stamp's NAME carries the value in
# effect, so it is an ordinary file target: it exists and is older than
# stage2.o on every later make (nothing rebuilds), and a changed value
# names a different, missing stamp that is created fresh and so is newer
# than stage2.o (it rebuilds). Stamps of other values are removed when one
# is created, so flipping the flag back can never match a stale stamp. A
# .PHONY prerequisite here would be wrong: make treats a target that
# depends on a phony as remade on every run, which rebuilt stage2, every
# program and os.img each time, even with no source change.
KASLR_STAMP = .kaslrflag-$(ENABLE_KASLR)
$(KASLR_STAMP):
	@rm -f .kaslrflag .kaslrflag-*; touch $@

CFLAGS_BOOT = -m32 -ffreestanding -nostdlib -nostartfiles -nodefaultlibs -Wall -Os -Iheaders -Iheaders/arch/x86/boot
CFLAGS_KERN = -m64 -ffreestanding -nostdlib -nostartfiles -nodefaultlibs \
              -Wall -O1 -mno-red-zone -mno-sse -mno-mmx -fno-pic -fno-stack-protector \
              -Werror=frame-larger-than=2048 \
              -fno-omit-frame-pointer -g $(TLS_FLAG) $(AP_TIMER_FLAG) \
              -I. -Iheaders -Iheaders/arch/x86/boot -Ithird_party -Ithird_party/stb -Ithird_party/xxhash \
              -I$(PROGS_DIR)
# Pristine upstream compiled into the kernel (xxhash, stb, miniz,
# dlmalloc): never rewritten for the frame gate, so the 2 KB error
# threshold is relaxed back to a 32 KB warning here. Their entry points
# run on generous stacks (boot/selftest/ring-3 image decode), never on
# 16 KB proc slots; see the stack discipline contract in CLAUDE.md.
CFLAGS_UPSTREAM = $(CFLAGS_KERN) -Wframe-larger-than=32768
# KHEAP_GUARD=1 marks and quarantines every heap block (docs/spec/testing.md,
# "Heap guard"): rm -f mm.o syscalls.o && make KHEAP_GUARD=1.
CFLAGS_KERN += $(if $(KHEAP_GUARD),-DKHEAP_GUARD)

PROGS_DIR = progs
OBJ_DIR   = $(PROGS_DIR)/objects
CVMOD_DIR = $(PROGS_DIR)/cvm
BIN_DIR   = $(PROGS_DIR)/bin
SRC_DIR   = $(PROGS_DIR)/src
ASM_DIR   = $(PROGS_DIR)/asm
DOC_DIR   = $(PROGS_DIR)/docs

# Everything the ramdisk carries, organized by kind: objects/ (ET_REL
# toolchain), bin/ (command path utilities), src/ (C sources and test
# suites), etc/ (shell config) and docs/. Kept minimal on purpose: every
# byte here lives in the kernel image, which must end below USER_LOAD_BASE.
# Large or disk-backed assets ship MiniFS-only instead: bin/minigcc.elf
# (self-host compiler, runs via the MiniFS fallback in shell_run_elf_minifs),
# icons/ and etc/themes/ (already packed in MINIFS_FILES, read through the
# unified kfopen fallback like the MiniFS-only icons/doom.png), and the zip
# fixtures (read through the same fallback by the unzip scenarios).
PROGS     = $(OBJ_DIR)/minigcc.o \
            $(OBJ_DIR)/ld.o $(OBJ_DIR)/cvm.o \
            $(OBJ_DIR)/stb.o $(OBJ_DIR)/xxhash.o $(OBJ_DIR)/dlmalloc.o \
            $(OBJ_DIR)/hello.o $(OBJ_DIR)/ftest.o \
            $(BIN_DIR)/cp $(BIN_DIR)/mtop $(CMDPATH_BINS) $(CMDPATH_SRCS) \
            $(SRC_DIR)/build.py $(SRC_DIR)/shell.py $(SRC_DIR)/test.py \
            $(SRC_DIR)/test_py.py \
            $(SRC_DIR)/test.lua $(SRC_DIR)/test.lisp $(SRC_DIR)/test_all.sh \
            $(PROGS_DIR)/etc/alias \
            $(PROGS_DIR)/etc/init \
            $(PROGS_DIR)/etc/shortcuts \
            $(PROGS_DIR)/etc/startmenu $(PROGS_DIR)/etc/ui.fnt $(PROGS_DIR)/etc/term.fnt \
            $(PROGS_DIR)/etc/association \
            $(PROGS_DIR)/etc/abi \
            $(DOC_DIR)/test.png

all: os.img

# ── Toolchain sources ─────────────────────────────────────────────
# Clone whatever is missing. An existing directory is never touched, so a
# checkout with local work is left exactly as it is.
sources:
	@for pair in $(SOURCE_REPOS); do \
	    dir="$${pair%%=*}"; url="$${pair#*=}"; \
	    if [ -d "$$dir/.git" ]; then \
	        echo "present  $$dir"; \
	    elif [ -e "$$dir" ]; then \
	        echo "skipped  $$dir exists and is not a git clone"; \
	    else \
	        echo "cloning  $$url -> $$dir"; \
	        $(GIT) clone "$$url" "$$dir" || exit 1; \
	    fi; \
	done
# MicroPython ships its frozen stdlib via the lib/micropython-lib submodule,
# which a plain `git clone` leaves empty. The unix-port build fails on
# frozen_content.c without it, so `sources` ensures it on both paths: a
# fresh clone gets it initialized, and an existing checkout is healed.
	@if [ -d "$(MICROPYTHON_DIR)/.git" ]; then \
	    echo "present  $(MICROPYTHON_DIR)"; \
	    $(GIT) -C "$(MICROPYTHON_DIR)" submodule update --init lib/micropython-lib || exit 1; \
	elif [ -e "$(MICROPYTHON_DIR)" ]; then \
	    echo "skipped  $(MICROPYTHON_DIR) exists and is not a git clone"; \
	else \
	    echo "cloning  $(MICROPYTHON_URL) -> $(MICROPYTHON_DIR) ($(MICROPYTHON_REF))"; \
	    $(GIT) clone --depth 1 -b $(MICROPYTHON_REF) "$(MICROPYTHON_URL)" "$(MICROPYTHON_DIR)" || exit 1; \
	    $(GIT) -C "$(MICROPYTHON_DIR)" submodule update --init lib/micropython-lib || exit 1; \
	fi
	@if [ -d "$(CPYTHON_DIR)/.git" ]; then \
	    echo "present  $(CPYTHON_DIR)"; \
	elif [ -e "$(CPYTHON_DIR)" ]; then \
	    echo "skipped  $(CPYTHON_DIR) exists and is not a git clone"; \
	else \
	    echo "cloning  $(CPYTHON_URL) -> $(CPYTHON_DIR) ($(CPYTHON_REF))"; \
	    $(GIT) clone --depth 1 -b $(CPYTHON_REF) "$(CPYTHON_URL)" "$(CPYTHON_DIR)" || exit 1; \
	fi
	@if [ ! -f "$(CPYTHON_PIP_WHL)" ]; then \
	    echo "fetching $(notdir $(CPYTHON_PIP_WHL))"; \
	    mkdir -p "$(dir $(CPYTHON_PIP_WHL))"; \
	    python3 -c "import json, urllib.request; \
	        meta = json.load(urllib.request.urlopen('$(CPYTHON_PIP_INDEX)')); \
	        url = [u['url'] for u in meta['urls'] \
	               if u['filename'].endswith('.whl')][0]; \
	        urllib.request.urlretrieve(url, '$(CPYTHON_PIP_WHL)')" || exit 1; \
	fi
	@if [ ! -f "$(CPYTHON_DEMO_WHL)" ]; then \
	    echo "fetching $(notdir $(CPYTHON_DEMO_WHL))"; \
	    mkdir -p "$(dir $(CPYTHON_DEMO_WHL))"; \
	    python3 -c "import json, urllib.request; \
	        meta = json.load(urllib.request.urlopen('$(CPYTHON_DEMO_INDEX)')); \
	        url = [u['url'] for u in meta['urls'] \
	               if u['filename'].endswith('.whl')][0]; \
	        urllib.request.urlretrieve(url, '$(CPYTHON_DEMO_WHL)')" || exit 1; \
	fi
	@if [ -d "$(NUKLEAR_DIR)/.git" ]; then \
	    echo "present  $(NUKLEAR_DIR)"; \
	elif [ -e "$(NUKLEAR_DIR)" ]; then \
	    echo "skipped  $(NUKLEAR_DIR) exists and is not a git clone"; \
	else \
	    echo "cloning  $(NUKLEAR_URL) -> $(NUKLEAR_DIR)"; \
	    $(GIT) clone --depth 1 "$(NUKLEAR_URL)" "$(NUKLEAR_DIR)" || exit 1; \
	fi
	@if [ -d "$(NUKED_OPL3_DIR)/.git" ]; then \
	    echo "present  $(NUKED_OPL3_DIR)"; \
	elif [ -e "$(NUKED_OPL3_DIR)" ]; then \
	    echo "skipped  $(NUKED_OPL3_DIR) exists and is not a git clone"; \
	else \
	    echo "cloning  $(NUKED_OPL3_URL) -> $(NUKED_OPL3_DIR)"; \
	    $(GIT) clone --depth 1 "$(NUKED_OPL3_URL)" "$(NUKED_OPL3_DIR)" || exit 1; \
	fi
	@if [ -d "$(LUA_DIR)/.git" ]; then \
	    echo "present  $(LUA_DIR)"; \
	elif [ -e "$(LUA_DIR)" ]; then \
	    echo "skipped  $(LUA_DIR) exists and is not a git clone"; \
	else \
	    echo "cloning  $(LUA_URL) -> $(LUA_DIR) ($(LUA_REF))"; \
	    $(GIT) clone --depth 1 -b $(LUA_REF) "$(LUA_URL)" "$(LUA_DIR)" || exit 1; \
	fi
	@if [ -d "$(FREEDOM_DIR)/.git" ]; then \
	    echo "present  $(FREEDOM_DIR)"; \
	elif [ -e "$(FREEDOM_DIR)" ]; then \
	    echo "skipped  $(FREEDOM_DIR) exists and is not a git clone"; \
	else \
	    echo "cloning  $(FREEDOM_URL) -> $(FREEDOM_DIR)"; \
	    $(GIT) clone --depth 1 "$(FREEDOM_URL)" "$(FREEDOM_DIR)" || exit 1; \
	fi
	@if [ -d "$(RAYCASTLIB_DIR)/.git" ]; then \
	    echo "present  $(RAYCASTLIB_DIR)"; \
	elif [ -e "$(RAYCASTLIB_DIR)" ]; then \
	    echo "skipped  $(RAYCASTLIB_DIR) exists and is not a git clone"; \
	else \
	    echo "cloning  $(RAYCASTLIB_URL) -> $(RAYCASTLIB_DIR)"; \
	    $(GIT) clone --depth 1 "$(RAYCASTLIB_URL)" "$(RAYCASTLIB_DIR)" || exit 1; \
	fi
	@if [ -d "$(Q2G_UPSTREAM)/.git" ]; then \
	    echo "present  $(Q2G_UPSTREAM)"; \
	elif [ -e "$(Q2G_UPSTREAM)" ]; then \
	    echo "skipped  $(Q2G_UPSTREAM) exists and is not a git clone"; \
	else \
	    echo "cloning  $(Q2G_URL) -> $(Q2G_UPSTREAM)"; \
	    $(GIT) clone --depth 1 "$(Q2G_URL)" "$(Q2G_UPSTREAM)" || exit 1; \
	fi

sources-update: sources
	python3 $(UPDATE_TOOL) $(UPDATE_DIRS) --snapshot $(UPDATE_SNAPSHOT) \
	  --strategy $(UPDATE_STRATEGY) --only minigcc --only ld --only cvm

sources-status:
	python3 $(UPDATE_TOOL) $(UPDATE_DIRS) --status

# ── Source update ─────────────────────────────────────────────────
# `make update` refreshes every checkout MiniOS builds against (the
# toolchain trio, the browser, the interpreters, the UI and audio libraries
# and the reference sources). `make update freedom` refreshes only the
# browser; `make update freedom ld` refreshes those two. The updater never
# discards local work: a dirty worktree is skipped, a branch that carries
# local commits is merged with the upstream tip (a conflicting merge is
# aborted and reported), and a pinned checkout is held at its release tag.
# Every update records the pre-update revision, so `make update-rollback`
# puts the fleet back exactly where it was.
UPDATE_TOOL     ?= tools/update_sources.py
UPDATE_SNAPSHOT ?= $(TOOLS_DIR)/sources-snapshot.json
UPDATE_STRATEGY ?= merge
UPDATE_REPOS     = minigcc ld cvm freedom micropython cpython lua \
                   nuklear nuked-opl3 raycastlib quake2 pokemon
UPDATE_DIRS = --repo minigcc=$(MINIGCC_DIR) --repo ld=$(LD_DIR) \
              --repo cvm=$(CVM_REPO_DIR) --repo freedom=$(FREEDOM_DIR) \
              --repo micropython=$(MICROPYTHON_DIR) --repo cpython=$(CPYTHON_DIR) \
              --repo lua=$(LUA_DIR) --repo nuklear=$(NUKLEAR_DIR) \
              --repo nuked-opl3=$(NUKED_OPL3_DIR) \
              --repo raycastlib=$(RAYCASTLIB_DIR) --repo quake2=$(Q2G_UPSTREAM) \
              --repo pokemon=$(POKEMON_UPSTREAM)
# The repository names given on the command line: `make update freedom ld`.
UPDATE_SELECTED = $(filter-out update update-status update-list update-rollback,$(MAKECMDGOALS))
UPDATE_ONLY      = $(foreach name,$(UPDATE_SELECTED),--only $(name))

update:
	@if [ -n "$(UPDATE_SELECTED)" ]; then \
	    python3 $(UPDATE_TOOL) $(UPDATE_DIRS) $(UPDATE_ONLY) \
	      --snapshot $(UPDATE_SNAPSHOT) --strategy $(UPDATE_STRATEGY); \
	else \
	    python3 $(UPDATE_TOOL) $(UPDATE_DIRS) \
	      --snapshot $(UPDATE_SNAPSHOT) --strategy $(UPDATE_STRATEGY); \
	fi

update-status:
	python3 $(UPDATE_TOOL) $(UPDATE_DIRS) --status

update-list:
	python3 $(UPDATE_TOOL) --list

update-rollback:
	python3 $(UPDATE_TOOL) $(UPDATE_DIRS) --rollback --snapshot $(UPDATE_SNAPSHOT)

# `make freedom` updates only the browser; the same target is a no-op when
# it rides along another goal (`make update freedom`), so the work is done
# exactly once.
.PHONY: $(UPDATE_REPOS)
$(UPDATE_REPOS):
	@if [ -z '$(filter update,$(MAKECMDGOALS))' ]; then \
	    python3 $(UPDATE_TOOL) $(UPDATE_DIRS) --only $@ \
	      --snapshot $(UPDATE_SNAPSHOT) --strategy $(UPDATE_STRATEGY); \
	fi

# Addon index: every external source carries an addons/*.yaml (guest =
# installed in-OS through the editor, host = built by make and packed
# into the image, reference = source-only checkout). Fails closed on any
# invalid file so the marketplace index can never drift from the MCP
# parser's dialect.
addons:
	python3 tools/check_addons.py

# A missing source tree gets a direct instruction instead of make's own
# "no rule to make target" message.
$(LD_DIR)/ld.c $(MINIGCC_DIR)/minigcc.c $(CVM_DIR)/cvm.c:
	@echo "missing $@"
	@echo "run 'make sources' to clone the toolchain repositories from GitHub"
	@exit 1

$(TOOLS_DIR):
	mkdir -p $@

$(LD_TOOL): $(LD_DIR)/ld.c | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -Wpedantic -o $@ $<

$(MINIGCC_BIN): $(MINIGCC_DIR)/minigcc.c | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -o $@ $<

$(CVM_BIN): $(CVM_DIR)/cvm.c $(CVM_DIR)/cvm.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -D_GNU_SOURCE -DCVM_STANDALONE -o $@ $(CVM_DIR)/cvm.c -ldl

toolchain: $(LD_TOOL) $(MINIGCC_BIN) $(CVM_BIN)
	@echo "toolchain ready: $(MINIGCC_BIN) $(LD_TOOL) $(CVM_BIN)"

# ── Programs (.o files) ──────────────────────────────────────────
# OBJ_DIR is gitignored, so a fresh clone has no progs/objects until make
# creates it. Every rule below that writes into $(OBJ_DIR) takes it as an
# order-only prerequisite instead of assuming the directory exists.
$(OBJ_DIR):
	mkdir -p $@

$(OBJ_DIR)/hello.o: $(SRC_DIR)/hello.c | $(OBJ_DIR)
	$(CC) -c -ffreestanding -nostdlib -m64 -mno-red-zone -fno-pic -O2 -o $@ $<

$(OBJ_DIR)/ftest.o: $(SRC_DIR)/ftest.c | $(OBJ_DIR)
	$(CC) -c -ffreestanding -nostdlib -m64 -mno-red-zone -fno-pic -O2 -o $@ $<

# ── Real Linux ELF executable (ET_EXEC, static, no libc) ─────────
$(BIN_DIR)/lxhello.elf: $(SRC_DIR)/lxhello.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

$(BIN_DIR)/lxpair.elf: $(SRC_DIR)/lxpair.c
	$(CC) -static -no-pie -std=gnu11 -O2 -Wall -Wextra -Werror -o $@ $(SRC_DIR)/lxpair.c

$(BIN_DIR)/lxpty.elf: $(SRC_DIR)/lxpty.c
	$(CC) -static -no-pie -std=gnu11 -O2 -Wall -Wextra -Werror -o $@ $(SRC_DIR)/lxpty.c

# ── Isolation probes: report the runtime CPL and test that kernel-space
#    pointers are rejected by the syscall boundary (same build recipe). ──
$(BIN_DIR)/cpl.elf: $(SRC_DIR)/cpl.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

$(BIN_DIR)/forktest.elf: $(SRC_DIR)/forktest.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

$(BIN_DIR)/sigtest.elf: $(SRC_DIR)/sigtest.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

$(BIN_DIR)/idtest.elf: $(SRC_DIR)/idtest.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

$(BIN_DIR)/pgrptest.elf: $(SRC_DIR)/pgrptest.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

$(BIN_DIR)/secprobe.elf: $(SRC_DIR)/secprobe.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -mstackrealign -I$(PROGS_DIR) -Wl,-e,_start -o $@ $<

# login/getty (docs/spec/users.md): the account database on /etc and the
# identity switch. Both carry the MiniOS process note (they execve), and
# the bare-name alias is what the shell and execve resolve on MiniFS.
$(BIN_DIR)/login.elf: $(SRC_DIR)/login.c $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -mstackrealign -I$(PROGS_DIR) -Wl,-e,_start -o $@ $<

$(BIN_DIR)/login: $(BIN_DIR)/login.elf
	cp $< $@

$(BIN_DIR)/getty.elf: $(SRC_DIR)/getty.c $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -mstackrealign -I$(PROGS_DIR) -Wl,-e,_start -o $@ $<

$(BIN_DIR)/getty: $(BIN_DIR)/getty.elf
	cp $< $@

$(BIN_DIR)/sh.elf: $(SRC_DIR)/sh.c $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -mstackrealign -I$(PROGS_DIR) -Wl,-e,_start -o $@ $<

$(BIN_DIR)/sh: $(BIN_DIR)/sh.elf
	cp $< $@

$(BIN_DIR)/kmem.elf: $(SRC_DIR)/kmem.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

# rename(82) probe: create/move/refuse/unlink through raw syscalls.
$(BIN_DIR)/mvrn.elf: $(SRC_DIR)/mvrn.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

# fork+exec(59) probe: fork, execve a fresh image, parent reaps it.
$(BIN_DIR)/execho.elf: $(SRC_DIR)/execho.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

# ASLR probe: self-exec chain comparing stack/brk/mmap across execs.
$(BIN_DIR)/aslr.elf: $(SRC_DIR)/aslr.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

# SMP mixed-workload probe: brk/mmap/CPU burn, deterministic checksum.
$(BIN_DIR)/burn.elf: $(SRC_DIR)/burn.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

# execve sibling-kill probe: thread spins, main execs over it.
$(BIN_DIR)/execthr.elf: $(SRC_DIR)/execthr.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

# NX probe: calls a `ret` written to the stack through a function pointer.
# Kept at -O0 so the indirect call survives, and volatile so the buffer
# really lives on the stack instead of being materialized in .data.
$(BIN_DIR)/nx.elf: $(SRC_DIR)/nx.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O0 -o $@ $<

# mprotect probe: mmap/mprotect validation legs, an R|X exec leg and a
# faulting write to a read-only page. -O0 like nx so the indirect call
# into the protected page survives optimization.
$(BIN_DIR)/mprot.elf: $(SRC_DIR)/mprot.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O0 -o $@ $<

# pcmap probe: file-backed MAP_PRIVATE mmap share check (raw syscalls,
# no libc). Two mappings of one MiniFS file, content checksum plus an
# offset-overlap check; mappings stay resident for the mem count.
$(BIN_DIR)/pcmap.elf: $(SRC_DIR)/pcmap.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

# Syscall fuzzer: two seeded threads hammer mmap/munmap/mprotect/yield
# and fold every result into a checksum oracle. -Iprogs for mthreads.h
# (minios_abi.h); no libc, no malloc in workers.
$(BIN_DIR)/scfuzz.elf: $(SRC_DIR)/scfuzz.c $(SRC_DIR)/mthreads.h
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 \
	      -I$(PROGS_DIR) -o $@ $<

# mmap/munmap reclaim probe: repeatedly maps and unmaps a large region.  A
# kernel whose munmap never returns address space drains the cursor until a
# map fails with ENOMEM; exit 1 flags that leak.
$(BIN_DIR)/mmreuse.elf: $(SRC_DIR)/mmreuse.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

$(BIN_DIR)/spin.elf: $(SRC_DIR)/spin.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

# ── Demo programs: C -> miniGCC -> ld -> ELF / CVM ───────────────
# These are this repository's own sources, compiled through the full
# toolchain at build time. Depending on another project's test fixtures for
# ramdisk content would break the moment that project reorganizes them.
$(ASM_DIR)/%.s: $(SRC_DIR)/%.c $(MINIGCC_BIN)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(BIN_DIR)/ldhello.elf: $(ASM_DIR)/ldhello.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

$(BIN_DIR)/w1.elf: $(ASM_DIR)/w1.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

$(BIN_DIR)/fib.elf: $(ASM_DIR)/fib.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

$(OBJ_DIR)/minigcc.o: $(MINIGCC_DIR)/minigcc.c | $(OBJ_DIR)
	$(CC) -c -ffreestanding -nostdlib -m64 -mno-red-zone -fno-pic -O2 -o $@ $<

$(OBJ_DIR)/ld.o: $(LD_DIR)/ld.c | $(OBJ_DIR)
	$(CC) -c -ffreestanding -nostdlib -m64 -mno-red-zone -fno-pic -O2 -o $@ $<

$(OBJ_DIR)/cvm.o: $(CVM_DIR)/cvm.c $(CVM_DIR)/cvm.h kernel/cvm_host.c kernel.h \
                  $(CVM_DIR)/cvm_jit.c $(CVM_DIR)/cvm_jit.h \
                  $(CVM_DIR)/cvm_jit_x86.c $(CVM_DIR)/cvm_jit_x86.h \
                  $(CVM_DIR)/cvm_jit_help.c $(CVM_DIR)/cvm_jit_help.h \
                  | $(OBJ_DIR)
# NOTE: -Os, not -O2. These five objects are ~100 KB of the ramdisk and
# the kernel image ends just below USER_LOAD_BASE, so bytes matter more
# than compiler speed here (it only shapes the JIT compiler itself, not
# the code it generates, which runs once per loaded module).
	$(CC) -c -ffreestanding -nostdlib -D_GNU_SOURCE -DCVM_NO_MAIN -DCVM_JIT \
	      -DCVM_FREESTANDING -m64 -mno-red-zone \
	      -fno-pic -Os -I$(CVM_DIR) \
	      -o $(OBJ_DIR)/cvm_core.o $(CVM_DIR)/cvm.c
	$(CC) -c -ffreestanding -nostdlib -D_GNU_SOURCE -DCVM_NO_MAIN -DCVM_JIT \
	      -DCVM_FREESTANDING -m64 -mno-red-zone \
	      -fno-pic -Os -I. -Iheaders -I$(CVM_DIR) -I$(PROGS_DIR) \
	      -o $(OBJ_DIR)/cvm_host.o kernel/cvm_host.c
	$(CC) -c -ffreestanding -nostdlib -D_GNU_SOURCE -DCVM_NO_MAIN -DCVM_JIT \
	      -DCVM_FREESTANDING -m64 -mno-red-zone \
	      -fno-pic -Os -I$(CVM_DIR) \
	      -o $(OBJ_DIR)/cvm_jit.o $(CVM_DIR)/cvm_jit.c
	$(CC) -c -ffreestanding -nostdlib -D_GNU_SOURCE -DCVM_NO_MAIN -DCVM_JIT \
	      -DCVM_FREESTANDING -m64 -mno-red-zone \
	      -fno-pic -Os -I$(CVM_DIR) \
	      -o $(OBJ_DIR)/cvm_jit_x86.o $(CVM_DIR)/cvm_jit_x86.c
	$(CC) -c -ffreestanding -nostdlib -D_GNU_SOURCE -DCVM_NO_MAIN -DCVM_JIT \
	      -DCVM_FREESTANDING -m64 -mno-red-zone \
	      -fno-pic -Os -I$(CVM_DIR) \
	      -o $(OBJ_DIR)/cvm_jit_help.o $(CVM_DIR)/cvm_jit_help.c
	$(LD) -m elf_x86_64 -r -o $@ $(OBJ_DIR)/cvm_core.o $(OBJ_DIR)/cvm_host.o \
	      $(OBJ_DIR)/cvm_jit.o $(OBJ_DIR)/cvm_jit_x86.o $(OBJ_DIR)/cvm_jit_help.o
	rm -f $(OBJ_DIR)/cvm_core.o $(OBJ_DIR)/cvm_host.o \
	      $(OBJ_DIR)/cvm_jit.o $(OBJ_DIR)/cvm_jit_x86.o $(OBJ_DIR)/cvm_jit_help.o

# ── Ring-0 ET_REL test objects (host-compiled, link against kernel symbols) ──
# stb.o: self-test for the kernel's stb image API (PNG load + pixel check)
$(OBJ_DIR)/stb.o: third_party/stb/stb_selftest.c | $(OBJ_DIR)
	$(CC) -c -ffreestanding -nostdlib -m64 -mno-red-zone -fno-pic -fno-stack-protector -O2 -o $@ $<

# xxhash.o: self-test for the kernel's XXH64 symbol (3 known-answer vectors)
$(OBJ_DIR)/xxhash.o: third_party/xxhash/xxhash_selftest.c | $(OBJ_DIR)
	$(CC) -c -ffreestanding -nostdlib -m64 -mno-red-zone -fno-pic -fno-stack-protector -O2 -o $@ $<

# dlmalloc.o: self-test for the kernel's dlmalloc-backed allocator
# (malloc/free/calloc/realloc burst, realloc copy, calloc zero, bounded growth).
$(OBJ_DIR)/dlmalloc.o: third_party/dlmalloc/dlmalloc_selftest.c | $(OBJ_DIR)
	$(CC) -c -ffreestanding -nostdlib -m64 -mno-red-zone -fno-pic -fno-stack-protector -O2 -o $@ $<

# ── CVM modules (assembled from miniGCC output with 'ld') ────────
$(CVMOD_DIR):
	mkdir -p $@

$(CVMOD_DIR)/fib.cvm: $(ASM_DIR)/fib.s $(LD_TOOL) | $(CVMOD_DIR)
	$(LD_TOOL) -f cvm -o $@ $<

$(CVMOD_DIR)/w1.cvm: $(ASM_DIR)/w1.s $(LD_TOOL) | $(CVMOD_DIR)
	$(LD_TOOL) -f cvm -o $@ $<

# Formatting probe: a CVM module that prints numbers through the host
# natives (sprintf/snprintf/printf). It pins the guest's CVM formatter,
# which used to ship stub natives that wrote an empty string.
$(CVMOD_DIR)/cvmfmt.cvm: $(ASM_DIR)/cvmfmt.s $(LD_TOOL) | $(CVMOD_DIR)
	$(LD_TOOL) -f cvm -o $@ $<

$(CVMOD_DIR)/minigcc.cvm: $(TOOLS_DIR)/g2.s $(LD_TOOL) | $(CVMOD_DIR)
	$(LD_TOOL) -f cvm -o $@ $<

# ── BX3D pre-rendered tile-view games (miniGCC -> ld -f cvm) ──────
# Sources and packs ship on MiniFS too, so the same compile/link/run
# pipeline works from inside the OS with objects/minigcc.o and ld.o.
BX3D_PACKS = $(PROGS_DIR)/bx3d_ride.bx3d $(PROGS_DIR)/bx3d_trench.bx3d \
             $(PROGS_DIR)/bx3d_bob.bx3d $(PROGS_DIR)/bx3d_level.bx3d \
             $(PROGS_DIR)/bx3d_test.bx3d
BX3D_CVMS  = $(CVMOD_DIR)/ride.cvm $(CVMOD_DIR)/trench.cvm \
             $(CVMOD_DIR)/bob.cvm $(CVMOD_DIR)/bxexplore.cvm \
             $(CVMOD_DIR)/bx3d_probe.cvm
BX3D_SRCS  = $(SRC_DIR)/bx3d.h $(SRC_DIR)/bxfont.h $(SRC_DIR)/bobmap.h \
             $(SRC_DIR)/ride.c $(SRC_DIR)/trench.c $(SRC_DIR)/bob.c \
             $(SRC_DIR)/bxexplore.c $(SRC_DIR)/bx3d_probe.c

$(TOOLS_DIR)/bx3d_ride.s: $(SRC_DIR)/ride.c $(SRC_DIR)/bx3d.h $(SRC_DIR)/bxfont.h | $(TOOLS_DIR)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(CVMOD_DIR)/ride.cvm: $(TOOLS_DIR)/bx3d_ride.s $(LD_TOOL) | $(CVMOD_DIR)
	$(LD_TOOL) -f cvm -o $@ $<

$(TOOLS_DIR)/bx3d_trench.s: $(SRC_DIR)/trench.c $(SRC_DIR)/bx3d.h $(SRC_DIR)/bxfont.h | $(TOOLS_DIR)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(CVMOD_DIR)/trench.cvm: $(TOOLS_DIR)/bx3d_trench.s $(LD_TOOL) | $(CVMOD_DIR)
	$(LD_TOOL) -f cvm -o $@ $<

$(TOOLS_DIR)/bx3d_bob.s: $(SRC_DIR)/bob.c $(SRC_DIR)/bx3d.h $(SRC_DIR)/bxfont.h $(SRC_DIR)/bobmap.h | $(TOOLS_DIR)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(CVMOD_DIR)/bob.cvm: $(TOOLS_DIR)/bx3d_bob.s $(LD_TOOL) | $(CVMOD_DIR)
	$(LD_TOOL) -f cvm -o $@ $<

$(TOOLS_DIR)/bx3d_explore.s: $(SRC_DIR)/bxexplore.c $(SRC_DIR)/bx3d.h $(SRC_DIR)/bxfont.h | $(TOOLS_DIR)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(CVMOD_DIR)/bxexplore.cvm: $(TOOLS_DIR)/bx3d_explore.s $(LD_TOOL) | $(CVMOD_DIR)
	$(LD_TOOL) -f cvm -o $@ $<

$(TOOLS_DIR)/bx3d_probe.s: $(SRC_DIR)/bx3d_probe.c $(SRC_DIR)/bx3d.h $(SRC_DIR)/bxfont.h | $(TOOLS_DIR)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(CVMOD_DIR)/bx3d_probe.cvm: $(TOOLS_DIR)/bx3d_probe.s $(LD_TOOL) | $(CVMOD_DIR)
	$(LD_TOOL) -f cvm -o $@ $<

bx3d-cvms: $(BX3D_CVMS)

$(TOOLS_DIR)/ld.s: $(LD_DIR)/ld.c $(MINIGCC_BIN)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(CVMOD_DIR)/ld.cvm: $(TOOLS_DIR)/ld.s $(LD_TOOL) | $(CVMOD_DIR)
	$(LD_TOOL) -f cvm -o $@ $<

$(BIN_DIR)/http.elf: $(ASM_DIR)/http.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

# mtop: ASCII real-time system monitor (progs/src/mtop.c, miniGCC subset).
# Same toolchain path as http.elf: minigcc C->asm, ld asm->ELF.
$(BIN_DIR)/mtop.elf: $(ASM_DIR)/mtop.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

# Bare-name alias so `mtop` works without the .elf suffix.
$(BIN_DIR)/mtop: $(BIN_DIR)/mtop.elf
	cp $< $@

# ── Command path utilities (bin/<cmd>, compiled by the toolchain) ──
# bin/cp: the C source ships on the ramdisk as src/cp.c and the ELF as
# bin/cp, which the shell resolves for the plain command `cp`.
$(ASM_DIR)/cp.s: $(SRC_DIR)/cp.c $(MINIGCC_BIN)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(BIN_DIR)/cp: $(ASM_DIR)/cp.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

# ── Command path text utilities (bin/<cmd>, compiled by the toolchain) ──
# wc, head, tail and grep: one C source each in progs/src, compiled through
# miniGCC and linked by ld exactly like bin/cp, shipped as bin/<cmd> with the
# source beside them at src/<cmd>.c.
CMDPATH_UTILS = wc head tail grep sort uniq tee
CMDPATH_BINS  = $(addprefix $(BIN_DIR)/,$(CMDPATH_UTILS))
CMDPATH_SRCS  = $(addprefix $(SRC_DIR)/,$(addsuffix .c,$(CMDPATH_UTILS)))
CMDPATH_ASMS  = $(addprefix $(ASM_DIR)/,$(addsuffix .s,$(CMDPATH_UTILS)))

$(ASM_DIR)/%.s: $(SRC_DIR)/%.c $(MINIGCC_BIN)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(CMDPATH_BINS): $(BIN_DIR)/%: $(ASM_DIR)/%.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

# ── lzss / unlzss: one source, two command-path binaries.  The same asm is
# linked under both names; the program selects its mode from argv[0] (-d
# forces decode).  See progs/src/lzss.c and the CLAUDE.md spec.
$(ASM_DIR)/lzss.s: $(SRC_DIR)/lzss.c $(MINIGCC_BIN)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(BIN_DIR)/lzss: $(ASM_DIR)/lzss.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

$(BIN_DIR)/unlzss: $(ASM_DIR)/lzss.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

# ── lz4 / unlz4: thin syscall front-ends over the kernel LZ4 (216/217).
# One source, both binaries, argv[0] dispatch.  See progs/src/lz4.c and the
# CLAUDE.md spec.
$(ASM_DIR)/lz4.s: $(SRC_DIR)/lz4.c $(MINIGCC_BIN)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(BIN_DIR)/lz4: $(ASM_DIR)/lz4.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

$(BIN_DIR)/unlz4: $(ASM_DIR)/lz4.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

# ── json: JSON validate / pretty-print / query, a hand-rolled parser in the
# miniGCC subset (flat node arrays, no structs).  See progs/src/json.c and
# the CLAUDE.md spec.
$(ASM_DIR)/json.s: $(SRC_DIR)/json.c $(MINIGCC_BIN)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(BIN_DIR)/json: $(ASM_DIR)/json.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

# ── aes / unaes: AES-256-CTR command tools over one miniGCC source.  The
# S-box is generated procedurally and the container is the fail-closed
# AES1 header.  See progs/src/aes.c and the CLAUDE.md spec.
$(ASM_DIR)/aes.s: $(SRC_DIR)/aes.c $(MINIGCC_BIN)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(BIN_DIR)/aes: $(ASM_DIR)/aes.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

$(BIN_DIR)/unaes: $(ASM_DIR)/aes.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

# ── sign: in-OS Ed25519 code signer (miniGCC-subset C, 32-bit field
# arithmetic, embedded development seed). The shipped binary is the
# miniGCC-built one, so the toolchain proves it compiles the crypto
# it then uses to close the edit-compile-run loop. See progs/src/sign.c.
$(ASM_DIR)/sign.s: $(SRC_DIR)/sign.c $(MINIGCC_BIN)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(BIN_DIR)/sign: $(ASM_DIR)/sign.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

# ── freedom: the headless text browser (curlfree-style engine,
#    FreeDom-style omnibox). The shipped `freedom` is the ring-3 build
#    (host gcc + the shared ring-3 TLS engine), so https works with no
#    TLS in the kernel; `freedom-mini` is the miniGCC-built twin (http
#    only: miniGCC cannot compile the struct-heavy TLS engine), kept as
#    toolchain dogfood. Both are built from the same progs/src/freedom.c.
$(ASM_DIR)/freedom.s: $(SRC_DIR)/freedom.c $(MINIGCC_BIN)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(BIN_DIR)/freedom-mini: $(ASM_DIR)/freedom.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<

# ── DOOM (doomgeneric port) ──────────────────────────────────────────────
# Full doomgeneric engine compiled as a static Linux ELF.  Uses the
# host libc (static) for malloc/printf/fopen etc; the kernel provides
# the Linux syscalls these translate to.  Platform layer is
# doomgeneric_minios.c (VGA Mode 13h framebuffer + PS/2 keyboard).
DOOM_DIR = $(PROGS_DIR)/doomgeneric
DOOM_SRCS = am_map.c doomdef.c doomstat.c dstrings.c d_event.c d_items.c \
            d_iwad.c d_loop.c d_main.c d_mode.c d_net.c f_finale.c \
            f_wipe.c g_game.c hu_lib.c hu_stuff.c info.c i_cdmus.c \
            i_endoom.c i_joystick.c i_scale.c i_sound.c i_system.c \
            i_timer.c memio.c m_argv.c m_bbox.c m_cheat.c m_config.c \
            m_controls.c m_fixed.c m_menu.c m_misc.c m_random.c \
            p_ceilng.c p_doors.c p_enemy.c p_floor.c p_inter.c \
            p_lights.c p_map.c p_maputl.c p_mobj.c p_plats.c \
            p_pspr.c p_saveg.c p_setup.c p_sight.c p_spec.c \
            p_switch.c p_telept.c p_tick.c p_user.c r_bsp.c r_data.c \
            r_draw.c r_main.c r_plane.c r_segs.c r_sky.c r_things.c \
            sha1.c sounds.c statdump.c st_lib.c st_stuff.c s_sound.c \
            tables.c v_video.c wi_stuff.c w_checksum.c w_file.c \
            w_main.c w_wad.c z_zone.c w_file_stdc.c i_input.c \
            i_video.c i_main.c dummy.c doomgeneric.c doomgeneric_minios.c \
            i_minios_sound.c

DOOM_OBJS = $(patsubst %.c,$(DOOM_DIR)/build/%.o,$(DOOM_SRCS))

$(DOOM_DIR)/build:
	mkdir -p $@

$(DOOM_DIR)/build/%.o: $(DOOM_DIR)/%.c | $(DOOM_DIR)/build
	$(CC) $(CFLAGS_DOOM) -I$(DOOM_DIR) -I$(PROGS_DIR) -c $< -o $@

# The MiniOS platform objects compile syscall numbers out of minios_abi.h:
# an ABI renumbering must recompile them, not just relink stale objects.
$(DOOM_DIR)/build/doomgeneric_minios.o $(DOOM_DIR)/build/i_minios_sound.o: $(PROGS_DIR)/minios_abi.h $(PROGS_DIR)/minios_call.h

$(BIN_DIR)/doomgeneric.elf: $(DOOM_OBJS) $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -o $@ $(DOOM_OBJS) -lm
	chmod +x $@

# ── DOOM WAD file ───────────────────────────────────────────────────
# Doom1.wad (id Software v1.9 shareware episode, 4.2 MB) is deliberately
# NOT committed: it is fetched on demand the first time a DOOM target
# needs it. The shareware episode is freely redistributable, so pulling
# the pristine v1.9 IWAD from archive.org keeps the file out of git while
# keeping fresh-clone builds reproducible (MD5-pinned below).
# It is packed into minifs under the name bin/DOOM1.WAD, which is the
# exact case-sensitive name the doomgeneric IWAD loader opens.
DOOM1_WAD     ?= Doom1.wad
DOOM1_WAD_URL ?= https://archive.org/download/doom_20230531/doom_dos.ZIP
DOOM1_WAD_MD5 ?= f0cefca49926d00903cf57551d901abe
# The shareware IWAD circulates in two well-known builds (the DOS
# installer copy and the rerelease copy); both are accepted, anything
# else fails closed.
DOOM1_WAD_MD5_ALT ?= 5f4eb849b1af12887dec04a2a12e5e62
DOOM1_WAD_ZIP ?= $(basename $(DOOM1_WAD)).zip

$(DOOM1_WAD):
	curl -sSfL $(DOOM1_WAD_URL) -o $(DOOM1_WAD_ZIP)
	python3 -c "import zipfile; zipfile.ZipFile('$(DOOM1_WAD_ZIP)').extract('DOOM1.WAD')"
	mv -f DOOM1.WAD $@
	rm -f $(DOOM1_WAD_ZIP)
	@$(MAKE) --no-print-directory doom1-wad-check

# The hash check runs on the file that is actually packed, not only on
# a fresh download: a WAD already on disk used to bypass the pin
# entirely, so a wrong asset could reach the image unnoticed.
doom1-wad-check:
	@md5=$$(md5sum $(DOOM1_WAD) 2>/dev/null | cut -d' ' -f1); \
	 if [ "$$md5" = "$(DOOM1_WAD_MD5)" ] || [ "$$md5" = "$(DOOM1_WAD_MD5_ALT)" ]; then \
	   echo "doom1.wad: md5 $$md5 accepted"; \
	 else \
	   echo "doom1.wad: md5 $$md5 is not a known shareware IWAD" >&2; \
	   echo "  expected $(DOOM1_WAD_MD5) or $(DOOM1_WAD_MD5_ALT)" >&2; \
	   echo "  pass DOOM1_WAD=/path/to/your/doom1.wad or DOOM1_WAD_MD5=<md5>" >&2; \
	   exit 1; \
	 fi

.PHONY: doom1-wad-check

$(BIN_DIR)/DOOM1.WAD: $(DOOM1_WAD) | $(TOOLS_DIR)
	@$(MAKE) --no-print-directory doom1-wad-check
	cp $< $@

# DOOM binaries live on minifs, not the ramdisk (kernel must stay < 3 MB)
MINIFS_DOOM_FILES = $(BIN_DIR)/doomgeneric.elf $(BIN_DIR)/DOOM1.WAD

# ── Quake 2 (quake2generic port, static glibc ELF) ───────────────────
# Same contract as DOOM: host gcc -static, ring-3 ET_EXEC, on MiniFS.
# Software renderer, 320x200 8-bit paletted, reuses the DOOM back-buffer
# infrastructure (SYS_DOOM_FRAME 211, DOOM_BACKBUF_ADDR 0x0B000000).
# Build is conditional: skipped when the upstream checkout is absent.
Q2G_DIR     = $(PROGS_DIR)/quake2generic
Q2G_UPSTREAM = $(Q2G_DIR)/quake2generic
Q2G_AVAILABLE := $(if $(wildcard $(Q2G_UPSTREAM)/client/cl_main.c),1,0)

# Pokemon: the gb-recompiled upstream, cloned by progs/pokemon/fetch.sh
# because the build also needs a ROM the user owns. Optional: the game only
# builds when the checkout is there, so `make update` skips it when absent.
POKEMON_URL ?= https://github.com/arcanite24/gb-recompiled.git
POKEMON_UPSTREAM = $(PROGS_DIR)/pokemon/upstream

Q2G_CLIENT_SRCS = cl_cin.c cl_ents.c cl_fx.c cl_newfx.c cl_input.c \
    cl_inv.c cl_main.c cl_parse.c cl_pred.c cl_tent.c cl_scrn.c \
    cl_view.c console.c keys.c menu.c qmenu.c \
    snd_dma.c snd_mem.c snd_mix.c

Q2G_QCOMMON_SRCS = cmd.c cmodel.c common.c crc.c cvar.c files.c \
    md4.c net_chan.c pmove.c

Q2G_SERVER_SRCS = sv_ccmds.c sv_ents.c sv_game.c sv_init.c sv_main.c \
    sv_send.c sv_user.c sv_world.c

Q2G_REF_SOFT_SRCS = r_aclip.c r_alias.c r_bsp.c r_draw.c r_edge.c \
    r_image.c r_light.c r_main.c r_misc.c r_model.c r_part.c r_poly.c \
    r_polyse.c r_rast.c r_scan.c r_sprite.c r_surf.c

Q2G_GAME_SRCS = g_ai.c p_client.c g_cmds.c g_svcmds.c g_combat.c \
    g_func.c g_items.c g_main.c g_misc.c g_monster.c g_phys.c \
    g_save.c g_spawn.c g_target.c g_trigger.c g_turret.c g_utils.c \
    g_weapon.c m_actor.c m_berserk.c m_boss2.c m_boss3.c m_boss31.c \
    m_boss32.c m_brain.c m_chick.c m_flipper.c m_float.c m_flyer.c \
    m_gladiator.c m_gunner.c m_hover.c m_infantry.c m_insane.c \
    m_medic.c m_move.c m_mutant.c m_parasite.c m_soldier.c \
    m_supertank.c m_tank.c p_hud.c p_trail.c p_view.c p_weapon.c \
    q_shared.c g_chase.c m_flash.c

Q2G_OTHER_SRCS  = q_hunk.c vid_menu.c vid_lib.c q_system.c glob.c
Q2G_NULL_SRCS   = cd_null.c
Q2G_NET_SRCS    = net_unix.c
Q2G_SOUND_SRCS  = snddma_minios.c

Q2G_MINIOS_SRCS = q2generic_minios.c

Q2G_ALL_SRCS = $(Q2G_CLIENT_SRCS) $(Q2G_QCOMMON_SRCS) $(Q2G_SERVER_SRCS) \
    $(Q2G_REF_SOFT_SRCS) $(Q2G_GAME_SRCS) $(Q2G_OTHER_SRCS) \
    $(Q2G_NULL_SRCS) $(Q2G_NET_SRCS) $(Q2G_SOUND_SRCS) \
    $(Q2G_MINIOS_SRCS)

CFLAGS_Q2G = -std=gnu99 -Wall -O2 -Dstricmp=strcasecmp \
    -Wno-unused-result -Wno-sign-compare -Wno-pointer-sign \
    -Wno-unused-but-set-variable -Wno-unused-value \
    -Wno-format-security -Wno-format-truncation \
    -Wno-incompatible-pointer-types -Wno-return-type \
    -Wno-parentheses -Wno-aggressive-loop-optimizations \
    -Wno-misleading-indentation -Wno-implicit-function-declaration \
    -Wno-int-conversion -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast

Q2G_OBJS = $(patsubst %.c,$(Q2G_DIR)/build/%.o,$(Q2G_ALL_SRCS))

$(Q2G_DIR)/build:
	mkdir -p $@

Q2G_CFLAGS_ALL = $(CFLAGS_Q2G) -I$(Q2G_UPSTREAM) -I$(Q2G_UPSTREAM)/game \
    -I$(Q2G_UPSTREAM)/client -I$(Q2G_UPSTREAM)/qcommon \
    -I$(Q2G_UPSTREAM)/ref_soft -I$(Q2G_UPSTREAM)/server \
    -I$(Q2G_UPSTREAM)/null -I$(Q2G_UPSTREAM)/other -I$(Q2G_UPSTREAM)/net

# Upstream sources: client/ qcommon/ server/ ref_soft/ game/ other/ null/ net/ sound/
$(Q2G_DIR)/build/cl_%.o: $(Q2G_UPSTREAM)/client/cl_%.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/console.o: $(Q2G_UPSTREAM)/client/console.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/keys.o: $(Q2G_UPSTREAM)/client/keys.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/menu.o: $(Q2G_UPSTREAM)/client/menu.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/qmenu.o: $(Q2G_UPSTREAM)/client/qmenu.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/snd_dma.o: $(Q2G_UPSTREAM)/client/snd_dma.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/snd_mem.o: $(Q2G_UPSTREAM)/client/snd_mem.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/snd_mix.o: $(Q2G_DIR)/build/snd_mix_fixed.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

# MiniOS-local patch (build-time copy; the upstream checkout stays pristine):
# upstream S_PaintChannelFrom8 indexes the 32-row snd_scaletable with
# `>> 11`, which is 0 for every legal volume and silences all 8-bit sfx.
# The fixed copy restores the original id `>> 3`.
$(Q2G_DIR)/build/snd_mix_fixed.c: $(Q2G_UPSTREAM)/client/snd_mix.c | $(Q2G_DIR)/build
	sed -e 's/snd_scaletable\[ ch->leftvol >> 11\]/snd_scaletable[ ch->leftvol >> 3]/' -e 's/snd_scaletable\[ ch->rightvol >> 11\]/snd_scaletable[ ch->rightvol >> 3]/' $< > $@

$(Q2G_DIR)/build/cmd.o: $(Q2G_UPSTREAM)/qcommon/cmd.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/cmodel.o: $(Q2G_UPSTREAM)/qcommon/cmodel.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/common.o: $(Q2G_UPSTREAM)/qcommon/common.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/crc.o: $(Q2G_UPSTREAM)/qcommon/crc.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/cvar.o: $(Q2G_UPSTREAM)/qcommon/cvar.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/files.o: $(Q2G_UPSTREAM)/qcommon/files.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/md4.o: $(Q2G_UPSTREAM)/qcommon/md4.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/net_chan.o: $(Q2G_UPSTREAM)/qcommon/net_chan.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/pmove.o: $(Q2G_UPSTREAM)/qcommon/pmove.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/sv_%.o: $(Q2G_UPSTREAM)/server/sv_%.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/r_%.o: $(Q2G_UPSTREAM)/ref_soft/r_%.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/g_%.o: $(Q2G_UPSTREAM)/game/g_%.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/m_%.o: $(Q2G_UPSTREAM)/game/m_%.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/p_%.o: $(Q2G_UPSTREAM)/game/p_%.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/q_shared.o: $(Q2G_UPSTREAM)/game/q_shared.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/q_hunk.o: $(Q2G_UPSTREAM)/other/q_hunk.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/vid_menu.o: $(Q2G_UPSTREAM)/other/vid_menu.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/vid_lib.o: $(Q2G_UPSTREAM)/other/vid_lib.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/q_system.o: $(Q2G_UPSTREAM)/other/q_system.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/glob.o: $(Q2G_UPSTREAM)/other/glob.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/cd_null.o: $(Q2G_UPSTREAM)/null/cd_null.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

$(Q2G_DIR)/build/net_unix.o: $(Q2G_UPSTREAM)/net/net_unix.c | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -c $< -o $@

# Sound backend: the MiniOS pcm2 DMA layer replaces upstream snddma_null.c
# (lives beside the upstream clone, like q2generic_minios.c).
$(Q2G_DIR)/build/snddma_minios.o: $(Q2G_DIR)/snddma_minios.c $(PROGS_DIR)/minios_abi.h | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -I$(PROGS_DIR) -c $< -o $@

# MiniOS platform layer (lives beside the upstream clone)
$(Q2G_DIR)/build/q2generic_minios.o: $(Q2G_DIR)/q2generic_minios.c $(PROGS_DIR)/minios_abi.h | $(Q2G_DIR)/build
	$(CC) $(Q2G_CFLAGS_ALL) -I$(PROGS_DIR) -c $< -o $@

ifeq ($(Q2G_AVAILABLE),1)
$(BIN_DIR)/quake2generic.elf: $(Q2G_OBJS)
	$(CC) -static -no-pie -o $@ $^ -lm
	chmod +x $@
else
$(BIN_DIR)/quake2generic.elf:
	@echo "SKIP $@ (upstream checkout missing at $(Q2G_UPSTREAM))"
endif

# The shareware pak0.pak omits the player model; package the loose retail
# player model (held under progs/quake2generic/players/male) as a second pak
# the game loads after pak0.pak.
Q2G_PLAYER_FILES = $(Q2G_DIR)/players/male/tris.md2 \
    $(Q2G_DIR)/players/male/grunt.pcx \
    $(Q2G_DIR)/players/male/weapon.md2 \
    $(Q2G_DIR)/players/male/grunt_i.pcx

# Quake 2 game data: the shareware pak0.pak is NOT committed. It is
# extracted from the freely downloadable demo installer on demand, the
# same way Doom1.wad is fetched above. The installer hash and the pak0
# hash are both pinned (see Quake2-WASM docs for the reference values).
# The shareware pak0 omits the player model, which is why pak1.pak below
# (built from the tracked players/male files) ships alongside it.
Q2_DEMO_URL  ?= https://ftp.gwdg.de/pub/misc/ftp.idsoftware.com/idstuff/quake2/q2-314-demo-x86.exe
Q2_DEMO_SHA1 ?= 5b4dedc59ceee306956a3e48a8bdf6dd33bc91ed
Q2_PAK0_SHA1 ?= b86e8878a8e8706595ceebe88b3e6b4c1ba5bcab
# The retail data set is accepted too: a tree that already carries the
# full pak keeps it, and the check still rejects anything unknown.
Q2_PAK0_SHA1_ALT ?= e4d748e881855ad208ba4abce7503f22fe9d18a7
Q2_DEMO_EXE  ?= $(basename $(PROGS_DIR)/baseq2/pak0.pak).exe

$(PROGS_DIR)/baseq2:
	mkdir -p $@

$(PROGS_DIR)/baseq2/pak0.pak: | $(PROGS_DIR)/baseq2
	curl -sSfL $(Q2_DEMO_URL) -o $(Q2_DEMO_EXE)
	echo "$(Q2_DEMO_SHA1)  $(Q2_DEMO_EXE)" | sha1sum -c - || (rm -f $(Q2_DEMO_EXE); exit 1)
	python3 -c "import zipfile; zipfile.ZipFile('$(Q2_DEMO_EXE)').extract('Install/Data/baseq2/pak0.pak')"
	mv -f Install/Data/baseq2/pak0.pak $@
	rm -f $(Q2_DEMO_EXE)
	rm -rf Install
	@$(MAKE) --no-print-directory q2-pak0-check

# The pak hash is checked on the file that is packed, not only after a
# fresh download: a pak already on disk used to bypass the pin.
q2-pak0-check:
	@sha=$$(sha1sum $(PROGS_DIR)/baseq2/pak0.pak 2>/dev/null | cut -d' ' -f1); \
	 if [ "$$sha" = "$(Q2_PAK0_SHA1)" ] || [ "$$sha" = "$(Q2_PAK0_SHA1_ALT)" ]; then \
	   echo "pak0.pak: sha1 $$sha accepted"; \
	 else \
	   echo "pak0.pak: sha1 $$sha is not a known data set" >&2; \
	   echo "  expected $(Q2_PAK0_SHA1) (shareware) or $(Q2_PAK0_SHA1_ALT) (retail)" >&2; \
	   echo "  drop your own baseq2/pak0.pak in place and re-run make" >&2; \
	   exit 1; \
	 fi

.PHONY: q2-pak0-check

$(PROGS_DIR)/baseq2/pak1.pak: $(Q2G_PLAYER_FILES) tools/mkpak1.py | $(PROGS_DIR)/baseq2
	python3 tools/mkpak1.py

MINIFS_Q2G_FILES = $(if $(filter 1,$(Q2G_AVAILABLE)),$(BIN_DIR)/quake2generic.elf $(PROGS_DIR)/baseq2,)

# ── Pokemon (GB Recompiled port, static glibc ELF) ───────────────────
# Same contract as DOOM: host clang -static, ring-3 ET_EXEC, on MiniFS.
# A recompiled Game Boy / Color game (generated C + runtime snapshot);
# progs/pokemon/platform_minios.c replaces SDL2 with MiniOS syscalls
# (framebuffer, keyboard, PC speaker, timing). Game-agnostic: works
# with any gb-recompiled generated project, no per-game patches.
#
# POKEMON_DIR is a generated project (gbrecomp output from the user's
# own ROM; upstream ships no ROMs). Default progs/pokemon/game.
# New users: make pokemon-fetch, generate with their ROM (see
# progs/pokemon/README.md), then make os.img. Without a project the
# build is skipped with a hint and everything else works offline.
POKEMON_PORT_DIR = $(PROGS_DIR)/pokemon
POKEMON_DIR ?= $(POKEMON_PORT_DIR)/game
POKEMON_AVAILABLE := $(if $(wildcard $(POKEMON_DIR)/runtime/include/gbrt.h),1,0)

ifeq ($(POKEMON_AVAILABLE),1)
# Static glibc ports keep their full symbol table when built. The image copy
# drops what execution never reads (CPython 44 MB -> 11 MB); `make
# STRIP_BINS=0` keeps the symbols for a debugging session.
STRIP       ?= strip
STRIP_FLAGS ?= --strip-unneeded
STRIP_BINS  ?= 1
# stripped_copy <src> <dst>: install an image copy, stripped unless STRIP_BINS=0.
stripped_copy = $(if $(filter 1,$(STRIP_BINS)),$(STRIP) $(STRIP_FLAGS) -o $(2) $(1),cp $(1) $(2))

$(BIN_DIR)/pokemon.elf: $(POKEMON_PORT_DIR)/platform_minios.c $(POKEMON_PORT_DIR)/Makefile.minios $(PROGS_DIR)/minios_abi.h
	$(MAKE) -C $(POKEMON_PORT_DIR) -f Makefile.minios -j$$(nproc 2>/dev/null || echo 4) GAME_DIR=$(abspath $(POKEMON_DIR)) MINIOS_DIR=$(CURDIR)
	$(call stripped_copy,$(POKEMON_PORT_DIR)/build/pokemon.elf,$@)
	chmod +x $@
else
$(BIN_DIR)/pokemon.elf:
	@echo "SKIP $@ (no generated project at $(POKEMON_DIR); see progs/pokemon/README.md or make pokemon-fetch)"
endif

# Clone the upstream tool (recompiler + runtime, no ROMs). Safe to
# re-run; never touches an existing checkout.
pokemon-fetch:
	sh $(POKEMON_PORT_DIR)/fetch.sh

pokemon-clean:
	rm -rf $(POKEMON_PORT_DIR)/build

MINIFS_POKEMON_FILES = $(if $(filter 1,$(POKEMON_AVAILABLE)),$(BIN_DIR)/pokemon.elf,)

# ── MicroPython (microPython unix port, static glibc ELF) ──────────
# Same contract as DOOM: host gcc -static, ring-3 ET_EXEC, on MiniFS.
# The build writes into the micropython checkout (ports/unix/build-*),
# and the ELF is copied into progs/bin/.
MPY_VARIANT_DIR = $(abspath $(PROGS_DIR)/micropython/variants/minios)
MPY_BUILD       = $(MICROPYTHON_DIR)/ports/unix/build-minios
MPY_CROSS       = $(MICROPYTHON_DIR)/mpy-cross/mpy-cross

$(MICROPYTHON_DIR)/ports/unix/main.c:
	@echo "missing $@"
	@echo "run 'make sources' to clone the MicroPython repository"
	@exit 1

$(MPY_CROSS):
	$(MAKE) -C $(MICROPYTHON_DIR)/mpy-cross -j$(shell nproc 2>/dev/null || echo 4)

$(BIN_DIR)/micropython.elf: $(MICROPYTHON_DIR)/ports/unix/main.c \
                           $(PROGS_DIR)/micropython/variants/minios/mpconfigvariant.h \
                           $(PROGS_DIR)/micropython/variants/minios/mpconfigvariant.mk \
                           $(PROGS_DIR)/micropython/variants/minios/minios_module.c \
                           $(PROGS_DIR)/minios_abi.h $(PROGS_DIR)/minios_call.h \
                           $(PROGS_DIR)/micropython/variants/minios/manifest.py \
                           $(PROGS_DIR)/micropython/variants/minios/lib/__init__.py \
                           $(PROGS_DIR)/micropython/variants/minios/lib/hello.py \
                           $(PROGS_DIR)/micropython/variants/minios/lib/mip.py \
                           | $(MPY_CROSS)
	$(MAKE) -C $(MICROPYTHON_DIR)/ports/unix \
	    VARIANT_DIR=$(MPY_VARIANT_DIR) \
	    LDFLAGS_EXTRA="-static -no-pie" \
	    CFLAGS_EXTRA="-I$(shell pwd)/$(PROGS_DIR)" \
	    -j$(shell nproc 2>/dev/null || echo 4)
	cp $(MPY_BUILD)/micropython $@

# Bare-name alias so `micropython` works without the .elf suffix.
$(BIN_DIR)/micropython: $(BIN_DIR)/micropython.elf
	cp $< $@

# ── CPython (reference interpreter, static ring-3 ELF) ──────────────
# Same contract as MicroPython/DOOM: host gcc -static -no-pie, ET_EXEC,
# Linux syscall ABI, ships on MiniFS (docs/spec/python.md phase 3). The
# sibling checkout is configured once by hand for a static build; when the
# checkout is missing the image simply does not carry python3. The pure
# stdlib ships as /usr/local/lib/python312.zip (the exact path the static
# binary's sys.path already names), a stored zip so zipimport needs no
# zlib in the guest and MiniFS spends one inode instead of thousands
# (tools/mkcpyzip.py, Makefile entries with the trees that need absent
# pieces pruned: test, idlelib/tkinter, lib2to3, ensurepip/venv).
CPYTHON_AVAILABLE := $(if $(wildcard $(CPYTHON_DIR)/python),1,0)
CPYTHON_STDLIB = build/cpython-stdlib/usr
CPYTHON_FILES = $(if $(filter 1,$(CPYTHON_AVAILABLE)),$(BIN_DIR)/python3.elf $(BIN_DIR)/python3 $(BIN_DIR)/pip $(BIN_DIR)/pip3 $(CPYTHON_STDLIB),)

$(CPYTHON_DIR)/python:
	@echo "missing $@"
	@echo "run 'make sources', then build once:"
	@echo "  cd $(CPYTHON_DIR) && ./configure --disable-shared --without-ensurepip --disable-test-modules LDFLAGS='-static -no-pie' && make -j python"
	@exit 1

$(BIN_DIR)/python3.elf: $(CPYTHON_DIR)/python
	$(call stripped_copy,$<,$@)

$(BIN_DIR)/python3: $(BIN_DIR)/python3.elf
	cp $< $@

# pip/pip3: launchers that rebuild argv as `python3 -m pip ...` and exec
# the interpreter (progs/src/pip.c). The process note lets the shell run
# them as a process so execve is available.
$(BIN_DIR)/pip: $(SRC_DIR)/pip.c $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -std=gnu11 -O2 -Wall -Wextra -Werror -I$(PROGS_DIR) -DPIP_PROCESS_NOTE -o $@ $(SRC_DIR)/pip.c

$(BIN_DIR)/pip3: $(BIN_DIR)/pip
	cp $< $@

$(CPYTHON_STDLIB): $(CPYTHON_DIR)/Lib/encodings/__init__.py tools/mkcpyzip.py $(wildcard $(CPYTHON_PIP_WHL)) $(wildcard $(CPYTHON_DEMO_WHL)) $(wildcard $(CPYTHON_DIR)/build/lib.*/_sysconfigdata*.py)
	rm -rf $(CPYTHON_STDLIB)
	mkdir -p $(CPYTHON_STDLIB)/local/lib/python3.12/site-packages
	mkdir -p $(CPYTHON_STDLIB)/local/lib/python3.12/lib-dynload
	python3 tools/mkcpyzip.py $(CPYTHON_DIR)/Lib \
	    $(CPYTHON_STDLIB)/local/lib/python312.zip \
	    test idlelib tkinter turtledemo lib2to3 ensurepip venv
	if [ -f $(CPYTHON_PIP_WHL) ]; then \
	    python3 -m zipfile -e $(CPYTHON_PIP_WHL) \
	        $(CPYTHON_STDLIB)/local/lib/python3.12/site-packages/; \
	fi
	if [ -f $(CPYTHON_DEMO_WHL) ]; then \
	    mkdir -p $(CPYTHON_STDLIB)/local/lib/python3.12/packages; \
	    cp $(CPYTHON_DEMO_WHL) $(CPYTHON_STDLIB)/local/lib/python3.12/packages/; \
	fi
	for data in $(wildcard $(CPYTHON_DIR)/build/lib.*/_sysconfigdata*.py); do \
	    cp "$$data" $(CPYTHON_STDLIB)/local/lib/python3.12/site-packages/ || exit 1; \
	done

# ── Lua 5.4 (reference interpreter + minios module, static glibc ELF) ──
# Same contract as MicroPython/DOOM: host gcc -static, ring-3 ET_EXEC, on
# MiniFS.  The upstream lua.c main is replaced by progs/lua/lua_main.c, which
# registers the `minios` kernel-services module (progs/lua/minios.c) as a
# global table, and supports -e / script / REPL.  os.execute() degrades to a
# failure inside MiniOS (no fork), but the REPL, io, string, table, math and
# the minios module all work.
LUA_LIB_SRCS = lapi.c lauxlib.c lbaselib.c lcode.c lcorolib.c lctype.c \
           ldblib.c ldebug.c ldo.c ldump.c lfunc.c lgc.c linit.c liolib.c \
           llex.c lmathlib.c lmem.c loadlib.c lobject.c lopcodes.c loslib.c \
           lparser.c lstate.c lstring.c lstrlib.c ltable.c ltablib.c ltm.c \
           lundump.c lutf8lib.c lvm.c lzio.c
LUA_APP_SRCS = $(PROGS_DIR)/lua/minios.c $(PROGS_DIR)/lua/lua_main.c

$(LUA_DIR)/lua.h:
	@echo "missing $@"
	@echo "run 'make sources' to clone the Lua repository"
	@exit 1

$(BIN_DIR)/lua.elf: $(addprefix $(LUA_DIR)/,$(LUA_LIB_SRCS)) $(LUA_APP_SRCS) $(LUA_DIR)/lua.h $(PROGS_DIR)/minios_abi.h $(PROGS_DIR)/minios_call.h
	$(CC) -static -no-pie -std=gnu99 -O2 -Wall -DLUA_USE_LINUX -I$(LUA_DIR) \
	      -I$(PROGS_DIR) \
	      -o $@ $(addprefix $(LUA_DIR)/,$(LUA_LIB_SRCS)) $(LUA_APP_SRCS) -lm -ldl
	chmod +x $@

# Bare-name alias so `lua` works without the .elf suffix.
$(BIN_DIR)/lua: $(BIN_DIR)/lua.elf
	cp $< $@

# ── Lisp (self-contained interpreter + MiniOS primitives, static glibc ELF) ──
# Same contract as Lua/MicroPython: host gcc -static, ring-3 ET_EXEC, on
# MiniFS.  The interpreter is one in-repo translation unit
# (progs/lisp/lisp.c, no upstream checkout): arithmetic with fail-closed
# overflow, strings, closures with lexical scope, files, and the MiniOS
# primitives time-ms/rtc/fb-info/vol/minios-run (SYS_SPAWN 215), so the
# in-OS suite lisp src/test.lisp drives the toolchain like test.lua does.
# CLI: lisp [-e expr] [script [args]] with an interactive REPL on stdin.
LISP_SRCS = $(PROGS_DIR)/lisp/lisp.c

$(BIN_DIR)/lisp.elf: $(LISP_SRCS) $(PROGS_DIR)/minios_abi.h $(PROGS_DIR)/minios_call.h
	$(CC) -static -no-pie -std=c17 -O2 -Wall -Wextra -Wpedantic \
	      -I$(PROGS_DIR) \
	      -o $@ $(LISP_SRCS)
	chmod +x $@

# Bare-name alias so `lisp` works without the .elf suffix.
$(BIN_DIR)/lisp: $(BIN_DIR)/lisp.elf
	cp $< $@

# Host-test twin of the same binary (same sources, dynamic link for the
# test sandbox; kernel syscalls fail closed on the host by design).
lisp-host: $(LISP_SRCS) $(PROGS_DIR)/minios_abi.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -std=c17 -Wpedantic -Werror -I$(PROGS_DIR) \
	      -o $(TOOLS_DIR)/lisp $(LISP_SRCS)

test-lisp: lisp-host
	python3 tools/test_lisp.py --binary $(TOOLS_DIR)/lisp

# Bare-name alias for the mmap/munmap reclaim probe.
$(BIN_DIR)/mmreuse: $(BIN_DIR)/mmreuse.elf
	cp $< $@

# pollready: ring-3 regression test for poll(7) byte order (nostdlib,
# raw syscalls like lxhello). Connects, sends GET, polls for POLLIN.
$(BIN_DIR)/pollready.elf: $(SRC_DIR)/pollready.c
	$(CC) -static -no-pie -nostdlib -ffreestanding -fno-pic -mno-red-zone -O2 -o $@ $<

$(BIN_DIR)/pollready: $(BIN_DIR)/pollready.elf
	cp $< $@

# ── Nuklear node editor (nuklear_minios.c + node_editor.c + cvm_emit.c) ──
# The visual "low-code tool for the CVM": a ring-3 Nuklear app that renders
# a node graph into the kernel back-buffer (SYS_NK_FRAME 220) and compiles
# the graph to a .cvm module (cvm_emit.c) the interpreter can run. Built
# exactly like DOOM: host gcc -static, ring-3 ET_EXEC, ships on MiniFS.
# Shared back-buffer platform: rasterizer plus the single 8x8 font copy
# plus the shared theme loader. Every NK-window program links this,
# never one part of it.
NUKLEAR_PLATFORM = $(PROGS_DIR)/nuklear/nuklear_minios.c \
                   $(PROGS_DIR)/nuklear/font8x8.c \
                   $(PROGS_DIR)/nuklear/nuklear_theme.c

NUKLEAR_SRCS = $(NUKLEAR_PLATFORM) \
               $(PROGS_DIR)/nuklear/node_editor.c \
               $(PROGS_DIR)/nuklear/cvm_emit.c

$(NUKLEAR_DIR)/nuklear.h:
	@echo "missing $@"
	@echo "run 'make sources' to clone the Nuklear repository"
	@exit 1

$(BIN_DIR)/nuklear.elf: $(NUKLEAR_SRCS) $(PROGS_DIR)/minios_call.h $(NUKLEAR_DIR)/nuklear.h $(PROGS_DIR)/nk_palette.h $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h $(PROGS_DIR)/wl/wl_mbox.h $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -std=c99 -O2 -Wno-unused-result \
	      -I$(NUKLEAR_DIR) -I$(PROGS_DIR)/nuklear -I$(PROGS_DIR) \
	      -o $@ $(NUKLEAR_SRCS) -lm
	chmod +x $@

# Bare-name alias so `nuklear` works without the .elf suffix.
$(BIN_DIR)/nuklear: $(BIN_DIR)/nuklear.elf
	cp $< $@

# ── doomedit (Doom PWAD tile editor, ADR-0022) ────────────────────────
# A ring-3 Nuklear app that paints single-sector E1M1 maps on a tile
# canvas with a live DDA raycaster preview, exports PWAD snapshots to
# /saves and boots the shipped Doom on them with -file. The IWAD stays
# read-only; custom maps live only under saves/ like game saves.
# The preview follows the ../raycastlib grid style (reference checkout,
# cloned by `make sources`, never vendored nor linked).
# Built exactly like the node editor, static ring-3, ships on MiniFS.
DOOMEDIT_SRCS = $(NUKLEAR_PLATFORM) \
                $(PROGS_DIR)/doomedit/doomedit.c

$(BIN_DIR)/doomedit.elf: $(DOOMEDIT_SRCS) $(PROGS_DIR)/minios_call.h $(NUKLEAR_DIR)/nuklear.h $(PROGS_DIR)/minios_abi.h $(PROGS_DIR)/nk_palette.h $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h $(PROGS_DIR)/wl/wl_mbox.h
	$(CC) -static -no-pie -std=c99 -O2 -Wno-unused-result \
	      -I$(NUKLEAR_DIR) -I$(PROGS_DIR)/nuklear -I$(PROGS_DIR) \
	      -o $@ $(DOOMEDIT_SRCS) -lm
	chmod +x $@

# Bare-name alias so `doomedit` works without the .elf suffix.
$(BIN_DIR)/doomedit: $(BIN_DIR)/doomedit.elf
	cp $< $@

# ── bx3dedit (BX3D BXM1 tile-map editor) ───────────────────────────────
# DoomEdit-style Nuklear editor for the BX3D tile engine: paints the grid
# consumed by tools/bx3d_tilegen.py, validates it with the compiler rules,
# shows a DDA preview and saves /saves/bmapN.txt. Static ring-3, MiniFS.
BX3DEDIT_SRCS = $(NUKLEAR_PLATFORM) \
                $(PROGS_DIR)/bx3dedit/bx3dedit.c

$(BIN_DIR)/bx3dedit.elf: $(BX3DEDIT_SRCS) $(PROGS_DIR)/minios_call.h $(NUKLEAR_DIR)/nuklear.h $(PROGS_DIR)/minios_abi.h $(PROGS_DIR)/nk_palette.h $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h $(PROGS_DIR)/wl/wl_mbox.h
	$(CC) -static -no-pie -std=c99 -O2 -Wno-unused-result \
	      -I$(NUKLEAR_DIR) -I$(PROGS_DIR)/nuklear -I$(PROGS_DIR) \
	      -o $@ $(BX3DEDIT_SRCS) -lm
	chmod +x $@

# Bare-name alias so `bx3dedit` works without the .elf suffix.
$(BIN_DIR)/bx3dedit: $(BIN_DIR)/bx3dedit.elf
	cp $< $@

# ── wlcomp (Wayland-mini ring-3 compositor, ADR-0024) ────────────────
# Header-only wl_mini.h plus thin wlcomp.c: max 8 surfaces, focus
# z-order, presents through GFX_PRESENT BUF_NK. Static ring-3, MiniFS.
$(BIN_DIR)/wlcomp.elf: $(PROGS_DIR)/wl/wlcomp.c $(PROGS_DIR)/wl/wl_mini.h $(PROGS_DIR)/wl/wl_mbox.h $(PROGS_DIR)/wl/wl_client.h $(PROGS_DIR)/wl/wl_pixbuf.h $(PROGS_DIR)/nk_palette.h $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -std=c99 -O2 -Wno-unused-result \
	      -I$(PROGS_DIR) \
	      -o $@ $(PROGS_DIR)/wl/wlcomp.c
	chmod +x $@

$(BIN_DIR)/wlcomp: $(BIN_DIR)/wlcomp.elf
	cp $< $@

# ── piano (Nuklear FM piano -> SB16 PCM) ───────────────────────────────
# A clickable three-octave (C4..B6) piano keyboard in Nuklear that plays FM
# sound through the kernel's Sound Blaster 16 driver, plus a PC-keyboard
# MIDI layer (A-row whites, Q-row blacks, Z-row bass, ,/. octave) fed by
# the nk_set_scancode_hook in nuklear_minios.c.  The synth is the Nuked-OPL3
# FM engine rendering bounded 15 ms bites per frame with the backlog kept
# as debt, and the frame loop yields instead of busy-spinning, so the mouse
# stays responsive.  The app streams 8-bit mono PCM via syscalls 221/222.
# Built like the node editor (reuses nuklear_minios.c), static ring-3,
# ships on MiniFS.
PIANO_SRCS = $(PROGS_DIR)/piano/piano.c \
             $(NUKLEAR_PLATFORM)

$(BIN_DIR)/piano.elf: $(PIANO_SRCS) $(PROGS_DIR)/minios_call.h $(NUKLEAR_DIR)/nuklear.h $(PROGS_DIR)/nk_palette.h $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h $(PROGS_DIR)/wl/wl_mbox.h $(PROGS_DIR)/minios_abi.h \
                      $(NUKED_OPL3_DIR)/opl3.c $(NUKED_OPL3_DIR)/opl3.h
	$(CC) -static -no-pie -std=c99 -O2 -Wno-unused-result \
	      -I$(NUKLEAR_DIR) -I$(PROGS_DIR)/nuklear -I$(NUKED_OPL3_DIR) \
	      -I$(PROGS_DIR) \
	      -o $@ $(PIANO_SRCS) $(NUKED_OPL3_DIR)/opl3.c -lm
	chmod +x $@

# Bare-name alias so `piano` works without the .elf suffix.
$(BIN_DIR)/piano: $(BIN_DIR)/piano.elf
	cp $< $@

# ── vedit (Nuklear mini IDE: C/Python/Lua highlight, ring 3) ──────
# A fullscreen visual editor hosted on the Nuklear immediate-mode UI,
# like the node editor and the piano: it renders into the kernel-heap
# back-buffer and the kernel composites it as a titled desktop window.
# Keys arrive through GETC_RAW (236, serial + PS/2 with no line
# buffering or echo); files load/save through the unified filesystem.
# Static ELF on MiniFS with a bare-name alias. See progs/vedit/vedit.c.
VEDIT_SRCS = $(PROGS_DIR)/vedit/vedit.c \
             $(NUKLEAR_PLATFORM)

$(BIN_DIR)/vedit.elf: $(VEDIT_SRCS) $(NUKLEAR_DIR)/nuklear.h $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/nk_palette.h $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h $(PROGS_DIR)/wl/wl_mbox.h headers/leakcheck.h headers/arena.h $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -std=c99 -D_DEFAULT_SOURCE -O2 -Wno-unused-result \
	      -I$(NUKLEAR_DIR) -I$(PROGS_DIR)/nuklear \
	      -I$(PROGS_DIR) -Iheaders \
	      -o $@ $(VEDIT_SRCS) -lm
	chmod +x $@

$(BIN_DIR)/vedit: $(BIN_DIR)/vedit.elf
	cp $< $@

# ── file (Nuklear file browser: ramdisk + MiniFS, ring 3) ──────────
# A Nuklear browser over the unified filesystem through the DIR_LIST
# syscall (241): text kinds open in vedit via SYS_SPAWN, .o/.elf/.cvm
# run through the shell resolvers, png previews decode in-app with
# stb_image. Dispatch comes from etc/association (ext|program).
# Static ELF on MiniFS with a bare-name alias. See progs/file/file.c.
FILE_SRCS = $(PROGS_DIR)/file/file.c \
            $(NUKLEAR_PLATFORM)

$(BIN_DIR)/file.elf: $(FILE_SRCS) $(NUKLEAR_DIR)/nuklear.h $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h $(PROGS_DIR)/nk_palette.h $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h $(PROGS_DIR)/wl/wl_mbox.h $(PROGS_DIR)/file/file_assoc.h headers/leakcheck.h headers/arena.h
	$(CC) -static -no-pie -std=c99 -D_DEFAULT_SOURCE -O2 -Wno-unused-result \
	      -I$(NUKLEAR_DIR) -I$(PROGS_DIR)/nuklear \
	      -I$(PROGS_DIR) -Ithird_party/stb -Iheaders \
	      -o $@ $(FILE_SRCS) -lm
	chmod +x $@

$(BIN_DIR)/file: $(BIN_DIR)/file.elf
	cp $< $@

# ── settings (system settings over MINIOS_SYS_SETTING, ring 3) ────
SETTINGS_SRCS = $(PROGS_DIR)/settings/settings.c $(NUKLEAR_PLATFORM)

$(BIN_DIR)/settings: $(SETTINGS_SRCS) $(PROGS_DIR)/minios_call.h $(NUKLEAR_DIR)/nuklear.h $(PROGS_DIR)/nk_palette.h $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h $(PROGS_DIR)/wl/wl_mbox.h $(PROGS_DIR)/minios_abi.h headers/ui_font.h
	$(CC) -static -no-pie -std=c99 -D_DEFAULT_SOURCE -O2 -Wall -Wno-unused-result -Wno-unused-function \
	      -I$(NUKLEAR_DIR) -I$(PROGS_DIR)/nuklear -I$(PROGS_DIR) \
	      -o $@ $(SETTINGS_SRCS) -lm
	chmod +x $@

# ── dosrun (16-bit MS-DOS interpreter, ring 3) ────────────────────
MSDOS_RUN_SRCS = $(PROGS_DIR)/msdos/cpu16.c $(PROGS_DIR)/msdos/dos.c \
                 $(PROGS_DIR)/msdos/platform_minios.c $(PROGS_DIR)/msdos/dosrun.c
$(BIN_DIR)/dosrun.elf: $(MSDOS_RUN_SRCS) $(PROGS_DIR)/msdos/cpu16.h $(PROGS_DIR)/msdos/dos.h $(PROGS_DIR)/msdos/platform_minios.h $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -std=c99 -D_DEFAULT_SOURCE -O2 -Wall -Wextra -Werror \
	      -I$(PROGS_DIR) -I$(PROGS_DIR)/msdos -o $@ $(MSDOS_RUN_SRCS)
	chmod +x $@

$(BIN_DIR)/dosrun: $(BIN_DIR)/dosrun.elf
	cp $< $@

# ── paint (Nuklear canvas paint: PNG save/load, ring 3) ──────────
# A Nuklear paint program over the unified filesystem: toolbar (brush,
# line, rect, circle, fill, eraser), 16-swatch picker on exact hybrid
# palette entries, PNG save/load through a self-contained stored-deflate
# writer plus stb_image decode. Static ELF on MiniFS with a bare-name
# alias. See progs/paint/paint.c.
PAINT_SRCS = $(PROGS_DIR)/paint/paint.c \
             $(NUKLEAR_PLATFORM)

$(BIN_DIR)/paint.elf: $(PAINT_SRCS) $(PROGS_DIR)/bsdsec.h $(NUKLEAR_DIR)/nuklear.h $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h $(PROGS_DIR)/nk_palette.h $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h $(PROGS_DIR)/wl/wl_mbox.h
	$(CC) -static -no-pie -std=c99 -D_DEFAULT_SOURCE -O2 -Wno-unused-result \
	      -I$(NUKLEAR_DIR) -I$(PROGS_DIR)/nuklear \
	      -I$(PROGS_DIR) -Ithird_party/stb \
	      -o $@ $(PAINT_SRCS) -lm
	chmod +x $@

$(BIN_DIR)/paint: $(BIN_DIR)/paint.elf
	cp $< $@

# ── bxplay (live BXM1 grid player spawned by bx3dedit) ──────────────
# Same 320x200 game-buffer contract as DOOM/minicraft: validates the grid
# with the compiler rules and runs a textured real-time raycaster, so the
# editor's Run button plays the current map without an offline pack.
BXPLAY_SRCS = $(PROGS_DIR)/bxplay/bxplay.c

$(BIN_DIR)/bxplay.elf: $(BXPLAY_SRCS) $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h $(SRC_DIR)/bxfont.h
	$(CC) -static -no-pie -std=c99 -O2 -Wall -Wno-unused-function \
	      -I$(PROGS_DIR) -I$(SRC_DIR) -o $@ $(BXPLAY_SRCS) -lm
	chmod +x $@

$(BIN_DIR)/bxplay: $(BIN_DIR)/bxplay.elf
	cp $< $@

bxplay-host: $(BXPLAY_SRCS) | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -DBXPLAY_HOST_TEST -I$(PROGS_DIR) -I$(SRC_DIR) \
	      -o $(TOOLS_DIR)/bxplay_test $(BXPLAY_SRCS) -lm

test-bxplay: $(BIN_DIR)/bx3dedit.elf bxplay-host
	$(BIN_DIR)/bx3dedit.elf --demo $(TOOLS_DIR)/bxplay_demo.txt
	$(BIN_DIR)/bx3dedit.elf --random 42 $(TOOLS_DIR)/bxplay_rand.txt
	$(TOOLS_DIR)/bxplay_test --check $(TOOLS_DIR)/bxplay_demo.txt
	$(TOOLS_DIR)/bxplay_test --check $(TOOLS_DIR)/bxplay_rand.txt
	$(TOOLS_DIR)/bxplay_test $(TOOLS_DIR)/bxplay_demo.txt autoframes 3

# ── minicraft (voxel walker: DDA raycaster, 320x200 game buffer) ───
# Minecraft-like ring-3 game like DOOM/Q2G: host gcc -static, ET_EXEC,
# writes MINIOS_DOOM_BACKBUF_ADDR and presents with GFX_PRESENT BUF_GAME.
# World 64x64x32, break/place, saves/minicraft.map. Ships on MiniFS.
MINICRAFT_SRCS = $(PROGS_DIR)/minicraft/minicraft.c

$(BIN_DIR)/minicraft.elf: $(MINICRAFT_SRCS) $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -std=c99 -O2 -Wall \
	      -I$(PROGS_DIR) -o $@ $(MINICRAFT_SRCS) -lm
	chmod +x $@

$(BIN_DIR)/minicraft: $(BIN_DIR)/minicraft.elf
	cp $< $@
	chmod +x $@

minicraft-host: $(MINICRAFT_SRCS) | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -DMINICRAFT_HOST_TEST -I$(PROGS_DIR) \
	      -o $(TOOLS_DIR)/minicraft_test $(MINICRAFT_SRCS) -lm

test-minicraft: minicraft-host
	$(TOOLS_DIR)/minicraft_test --selftest

# ── opl3 (ring-3 Nuked-OPL3 FM synth -> SB16 PCM) ───────────────────
# Static ELF like DOOM. Renders a melody through the Nuked-OPL3 chip emulator
# and streams 8-bit mono PCM to the kernel SB16 driver (syscalls 221/222).
$(NUKED_OPL3_DIR)/opl3.h:
	@echo "missing $@"
	@echo "run 'make sources' to clone the Nuked-OPL3 repository"
	@exit 1

$(BIN_DIR)/opl3: $(SRC_DIR)/opl3.c $(NUKED_OPL3_DIR)/opl3.c $(NUKED_OPL3_DIR)/opl3.h $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -std=c99 -O2 -Wall \
	      -I$(NUKED_OPL3_DIR) -I$(PROGS_DIR) -o $@ $(SRC_DIR)/opl3.c $(NUKED_OPL3_DIR)/opl3.c
	chmod +x $@

# sbtone: headless SB16 diagnostic. Streams a clean 440 Hz sine to the SB16
# and reports submit throughput, isolating the audio path from any GUI.
$(BIN_DIR)/sbtone: $(SRC_DIR)/sbtone.c $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -std=c99 -O2 -Wall -I$(PROGS_DIR) -o $@ $(SRC_DIR)/sbtone.c -lm
	chmod +x $@

# tlsget: ring-3 HTTPS GET over the shared TLS stack (phase 1 of
# docs/TLS_MIGRATION.md). The kernel net/tls*.c sources compile unchanged
# with -DTLS_RING3 (POSIX transport in progs/tls_u/tls_u_port.c); host
# gcc -static like DOOM/MicroPython, ET_EXEC, ships on MiniFS.
TLSU_SRCS = $(PROGS_DIR)/tls_u/tls_u_main.c \
            $(PROGS_DIR)/tls_u/tls_u_port.c \
            net/tls.c net/tls_crypto.c net/tls_x509.c

$(BIN_DIR)/tlsget: $(TLSU_SRCS) $(PROGS_DIR)/bsdsec.h $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h tls_port.h tls.h tls_roots.h
	$(CC) -static -no-pie -std=c99 -O2 -Wall -DTLS_RING3 -I. -Iheaders -I$(PROGS_DIR) \
	      -o $@ $(TLSU_SRCS)
	chmod +x $@

# Host-test twin of the same binary (runs on the build machine against a
# local openssl s_server; see docs/TLS_MIGRATION.md). Same sources, same
# -DTLS_RING3, dynamic link for the test sandbox.
tlsget-host: $(TLSU_SRCS) tls_port.h tls.h tls_roots.h | $(TOOLS_DIR)
	$(CC) -std=c99 -O2 -Wall -DTLS_RING3 -I. -Iheaders -I$(PROGS_DIR) \
	      -o $(TOOLS_DIR)/tlsget $(TLSU_SRCS)

# freedom / freedom3: the shipped browser is the ring-3 build of the same
# progs/src/freedom.c (host gcc + glibc, shared ring-3 TLS objects, so no
# handshake byte crosses ring 0 and https works with no TLS in the
# kernel). `freedom` is the command-path name; `freedom3` is a byte copy
# kept for the BDD/output-equivalence runs that reference it.
FREEDOM3_SRCS = $(SRC_DIR)/freedom.c \
                $(PROGS_DIR)/tls_u/tls_u_port.c \
                net/tls.c net/tls_crypto.c net/tls_x509.c

$(BIN_DIR)/freedom: $(FREEDOM3_SRCS) $(PROGS_DIR)/bsdsec.h $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h tls_port.h tls.h tls_roots.h
	$(CC) -static -no-pie -std=c99 -O2 -Wall -DFREEDOM_RING3_LIBC -DTLS_RING3 \
	      -I. -Iheaders -I$(PROGS_DIR) -o $@ $(FREEDOM3_SRCS)
	chmod +x $@

$(BIN_DIR)/freedom3: $(BIN_DIR)/freedom
	cp $< $@
	chmod +x $@

freedom3-host: $(FREEDOM3_SRCS) tls_port.h tls.h tls_roots.h | $(TOOLS_DIR)
	$(CC) -std=c99 -O2 -Wall -DFREEDOM_RING3_LIBC -DTLS_RING3 -I. -Iheaders -I$(PROGS_DIR) \
	      -o $(TOOLS_DIR)/freedom3 $(FREEDOM3_SRCS)

# lxabi: Linux process/thread/descriptor ABI probe for the full FreeDom GUI
# (docs/spec/smp-sched.md). Static glibc + NPTL; -mno-red-zone because the
# fork register probe pushes from inline assembly.
$(BIN_DIR)/lxabi: $(SRC_DIR)/lxabi.c
	$(CC) -static -no-pie -std=gnu11 -O2 -Wall -Wextra -Werror -mno-red-zone -pthread -o $@ $(SRC_DIR)/lxabi.c

# lxproc/lxframe: one probe built with and without the MiniOS process note
# (progs/minios_abi.h, docs/spec/shell-fs.md): run bare, lxframe stays in
# the shell's pid-0 exec frame and lxproc becomes an isolated process.
$(BIN_DIR)/lxproc: $(SRC_DIR)/lxproc.c $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -std=gnu11 -O2 -Wall -Wextra -Werror -I$(PROGS_DIR) -DLXPROC_PROCESS_NOTE -o $@ $(SRC_DIR)/lxproc.c

$(BIN_DIR)/lxframe: $(SRC_DIR)/lxproc.c $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -std=gnu11 -O2 -Wall -Wextra -Werror -I$(PROGS_DIR) -o $@ $(SRC_DIR)/lxproc.c

# bsdsec: pledge and unveil probe (docs/spec/philosophy.md).
$(BIN_DIR)/bsdsec: $(SRC_DIR)/bsdsec.c $(PROGS_DIR)/bsdsec.h $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h
	$(CC) -static -no-pie -std=gnu11 -O2 -Wall -Wextra -Werror -o $@ $(SRC_DIR)/bsdsec.c

# lxsecc: Linux seccomp-bpf, prctl and /proc/self/exe probe (docs/spec/kernel.md).
$(BIN_DIR)/lxsecc: $(SRC_DIR)/lxsecc.c
	$(CC) -static -no-pie -std=gnu11 -O2 -Wall -Wextra -Werror -o $@ $(SRC_DIR)/lxsecc.c

# lxsel: select(2)/pselect6(2) ABI probe (docs/spec/python.md). Static
# glibc's select() enters pselect6 on x86-64 (MicroPython's time.sleep
# rides it), so this pins the kernel contract the Python port leans on.
$(BIN_DIR)/lxsel: $(SRC_DIR)/lxsel.c
	$(CC) -static -no-pie -std=gnu11 -O2 -Wall -Wextra -Werror -o $@ $(SRC_DIR)/lxsel.c

# lxsys: Linux syscall completion probe (docs/spec/kernel.md).
$(BIN_DIR)/lxsys: $(SRC_DIR)/lxsys.c
	$(CC) -static -no-pie -std=gnu11 -O2 -Wall -Wextra -Werror -o $@ $(SRC_DIR)/lxsys.c

# lxnet: Linux socket ABI probe (docs/spec/network.md). The linker notes
# that static getaddrinfo needs glibc's NSS at runtime; the probe resolves
# through /etc/hosts, which static glibc serves itself.
$(BIN_DIR)/lxnet: $(SRC_DIR)/lxnet.c
	$(CC) -static -no-pie -std=gnu11 -O2 -Wall -Wextra -Werror -o $@ $(SRC_DIR)/lxnet.c

# thdemo: producer-consumer over mthreads (10 threads on thread_spawn).
# Headless M1 proof for roadmap Phase 1; prints PASS with exact counts.
$(BIN_DIR)/thdemo: $(SRC_DIR)/thdemo.c $(SRC_DIR)/mthreads.h
	$(CC) -static -no-pie -std=c99 -O2 -Wall -I$(PROGS_DIR) -o $@ $(SRC_DIR)/thdemo.c
	chmod +x $@

# apsse: SSE2 in glibc threads on every CPU (docs/spec/smp-sched.md); with
# -smp 2 the workers run on the AP, whose CR0/CR4 are its own.
$(BIN_DIR)/apsse: $(SRC_DIR)/apsse.c
	$(CC) -static -no-pie -std=gnu11 -O2 -Wall -Wextra -Werror -msse2 -pthread -o $@ $(SRC_DIR)/apsse.c

# fptest: FPU/SSE context-switch probe (Phase 0.1, ADR-0014). Two threads
# grind distinct FP constants across voluntary yields plus timer/AP
# preempts; any lost register flips the accumulator and prints FAIL.
$(BIN_DIR)/fptest: $(SRC_DIR)/fptest.c $(SRC_DIR)/mthreads.h
	$(CC) -static -no-pie -std=c99 -O2 -Wall -I$(PROGS_DIR) -o $@ $(SRC_DIR)/fptest.c
	chmod +x $@

# freedom_wl: Wayland to MiniOS intermediate layer for FreeDom.
# Same pattern as doomgeneric_minios: guest writes the NK back-buffer
# and presents through GFX_PRESENT BUF_NK. Ships on MiniFS with source.
# Links the shared ring-3 TLS engine (https works with no TLS in the
# kernel, exactly like bin/freedom) and the shared 8x8 font unit.
FREEDOM_WL_SRCS = $(SRC_DIR)/freedom_wl.c \
                  $(PROGS_DIR)/nuklear/font8x8.c \
                  $(PROGS_DIR)/tls_u/tls_u_port.c \
                  net/tls.c net/tls_crypto.c net/tls_x509.c

$(BIN_DIR)/freedom_wl: $(FREEDOM_WL_SRCS) tls_port.h tls.h tls_roots.h $(PROGS_DIR)/nuklear/nuklear_minios.h $(PROGS_DIR)/nk_palette.h $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h
	$(CC) -static -no-pie -std=c99 -O2 -Wall -DFREEDOM_RING3_LIBC -DTLS_RING3 \
	      -I. -Iheaders -I$(PROGS_DIR) -I$(PROGS_DIR)/nuklear -o $@ $(FREEDOM_WL_SRCS)
	chmod +x $@

freedom_wl_test: tests/test_freedom_wl.c $(SRC_DIR)/freedom_wl.c $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -Iheaders -I$(PROGS_DIR) -o $(TOOLS_DIR)/freedom_wl_test tests/test_freedom_wl.c

test-freedom-wl: freedom_wl_test
	$(TOOLS_DIR)/freedom_wl_test

# ── freedomui (real FreeDom engine on MiniOS, static glibc ELF) ──────
# DOOM/Q2G contract: host gcc -static, ring-3 ET_EXEC, on MiniFS. Links the
# real engine core (url, link_nav, html_parse over Lexbor, ui_layout) with a
# MiniOS platform layer replacing every Wayland/Cairo call (NK back-buffer
# window, GFX_PRESENT BUF_NK, SYS_MOUSE/SYS_KBD, MiniOS sockets plus the
# ring-3 TLS engine). Build is conditional: skipped when the sibling
# checkout or the static Lexbor archive is absent.
FREEDOMUI_DIR   = $(PROGS_DIR)/freedomui
FREEDOMUI_LEXBOR ?= $(shell pkg-config --variable=libdir lexbor 2>/dev/null)/liblexbor_static.a
FREEDOMUI_AVAILABLE := $(if $(wildcard $(FREEDOM_DIR)/src/url.c),$(if $(wildcard $(FREEDOMUI_LEXBOR)),1,0),0)

FREEDOMUI_SRCS = $(FREEDOMUI_DIR)/freedomui_minios.c \
                 $(FREEDOMUI_DIR)/ps2_keymap.c \
                 $(PROGS_DIR)/nuklear/font8x8.c \
                 $(PROGS_DIR)/tls_u/tls_u_port.c \
                 net/tls.c net/tls_crypto.c net/tls_x509.c \
                 $(FREEDOM_DIR)/src/url.c \
                 $(FREEDOM_DIR)/src/link_nav.c \
                 $(FREEDOM_DIR)/src/html_parse.c \
                 $(FREEDOM_DIR)/src/csp.c \
                 $(FREEDOM_DIR)/src/ui_layout.c

ifeq ($(FREEDOMUI_AVAILABLE),1)
$(BIN_DIR)/freedomui: $(FREEDOMUI_SRCS) $(PROGS_DIR)/bsdsec.h $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h tls_port.h tls.h tls_roots.h $(PROGS_DIR)/nk_palette.h $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h
	$(CC) -static -no-pie -std=c11 -O2 -Wall -DFREEDOM_RING3_LIBC -DTLS_RING3 \
	      -D_POSIX_C_SOURCE=200809L \
	      -I. -Iheaders -I$(PROGS_DIR) -I$(PROGS_DIR)/nuklear -I$(FREEDOM_DIR)/include \
	      -o $@ $(FREEDOMUI_SRCS) $(FREEDOMUI_LEXBOR) -lm
	chmod +x $@
else
$(BIN_DIR)/freedomui:
	@echo "SKIP $@ (need $(FREEDOM_DIR)/src/url.c and $(FREEDOMUI_LEXBOR))"
endif

freedomui_test: tests/test_freedomui.c $(FREEDOMUI_DIR)/freedomui_minios.c | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -std=c11 -D_POSIX_C_SOURCE=200809L -I. -Iheaders -I$(PROGS_DIR) -I$(FREEDOM_DIR)/include \
	      -o $(TOOLS_DIR)/freedomui_test tests/test_freedomui.c \
	      $(FREEDOM_DIR)/src/url.c $(FREEDOM_DIR)/src/link_nav.c \
	      $(FREEDOM_DIR)/src/html_parse.c $(FREEDOM_DIR)/src/csp.c $(FREEDOM_DIR)/src/ui_layout.c \
	      $(shell pkg-config --cflags --libs lexbor 2>/dev/null || echo -llexbor)

test-freedomui: freedomui_test
	$(TOOLS_DIR)/freedomui_test

# ── freedom-gui (the full FreeDom GUI, static glibc ELF) ──────────────
# FreeDom's own Makefile builds the browser so its object list and module
# flags stay the single source of truth; MiniOS overrides only the port
# variables (gui/platform.h seam, spec/platform.md) and the library flags
# that point at static archives. The platform sources compile inside
# FreeDom's final link and FreeDom's Makefile does not know they include
# minios_abi.h, so this rule (which reruns exactly when one of those
# changed) drops the linked binary first: a renumbered syscall can never
# ship in a stale binary. Archives the host lacks come from
# tools/build_freedom_deps.sh (make freedom-deps). The link wraps every
# library in one --start-group/--end-group so static archive order cannot
# drop a symbol. See docs/spec/network.md (freedom-gui).
FREEDOM_GUI_DEPS     = $(FREEDOMUI_DIR)/deps/prefix
FREEDOM_GUI_BUILD    = $(CURDIR)/$(FREEDOMUI_DIR)/build
FREEDOM_GUI_FSROOT   = $(FREEDOMUI_DIR)/fsroot
FREEDOM_GUI_FONTS    = $(FREEDOM_GUI_FSROOT)/usr/share/fonts/dejavu
FREEDOM_GUI_PLATFORM = $(CURDIR)/$(FREEDOMUI_DIR)/platform_minios.c \
                       $(CURDIR)/$(FREEDOMUI_DIR)/ps2_keymap.c \
                       $(CURDIR)/$(FREEDOMUI_DIR)/media_unavailable.c \
                       $(CURDIR)/$(FREEDOMUI_DIR)/gpu_unavailable.c \
                       $(CURDIR)/$(FREEDOMUI_DIR)/big_stack.c
# SEAM: the checkout's browser_ui.c is ported to gui/platform.h, so freedom-gui can be
# rebuilt from it. AVAILABLE: the build inputs exist, so the binary ships in the image
# (the prebuilt one when the checkout is not on the seam).
FREEDOM_GUI_SEAM := $(shell grep -qs 'include "platform.h"' $(FREEDOM_DIR)/gui/browser_ui.c $(FREEDOM_DIR)/gui/bui_window.h && echo 1)
FREEDOM_GUI_AVAILABLE := $(if $(wildcard $(FREEDOM_DIR)/gui/platform.h),$(if $(wildcard $(FREEDOM_GUI_DEPS)/lib/libcairo.a),$(if $(wildcard $(FREEDOMUI_LEXBOR)),1,0),0),0)
FREEDOM_GUI_PKG      = PKG_CONFIG_PATH=$(CURDIR)/$(FREEDOM_GUI_DEPS)/lib/pkgconfig pkg-config

# Variables of FreeDom's Makefile that both ports of the browser set:
# $(1) build directory, $(2) pkg-config command, $(3) lexbor archive,
# $(4) extra include options.
freedom_gui_vars = BUILD_DIR=$(1) \
	  LDHARDEN="-static -no-pie -Wl,-z,relro,-z,now,-z,noexecstack -Wl,--wrap=ui_run_browser -Wl,--start-group" \
	  PLATFORM_SRCS="$(FREEDOM_GUI_PLATFORM)" PLATFORM_PREREQS= PLATFORM_LIBS= \
	  PLATFORM_CFLAGS="-Igui -I$(CURDIR)/$(PROGS_DIR) -I$(CURDIR)/$(FREEDOMUI_DIR)" \
	  MEDIA_OBJ= AV_CFLAGS= AV_LIBS= GPU_OBJ= GPU_LIBS= \
	  LEXBOR_LIBS="$(3)" \
	  SF_LIBS="$$($(2) --static --libs libcurl)" \
	  IMG_LIBS="$$($(2) --static --libs libpng libjpeg libwebp)" \
	  TSH_CFLAGS="$(4) $$($(2) --cflags cairo harfbuzz freetype2 fontconfig)" \
	  TSH_LIBS="$$($(2) --static --libs cairo harfbuzz freetype2 fontconfig) -lstdc++ -Wl,--end-group"

freedom-deps:
	tools/build_freedom_deps.sh

ifeq ($(if $(FREEDOM_GUI_SEAM),$(FREEDOM_GUI_AVAILABLE),0),1)
$(BIN_DIR)/freedom-gui: $(FREEDOM_GUI_PLATFORM) $(FREEDOMUI_DIR)/ps2_keymap.h \
                        $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h $(FREEDOM_DIR)/gui/platform.h \
                        $(wildcard $(FREEDOM_DIR)/gui/*.c $(FREEDOM_DIR)/gui/*.h) Makefile
	rm -f $(FREEDOM_GUI_BUILD)/freedom
	$(MAKE) -C $(FREEDOM_DIR) CC=gcc \
	  $(call freedom_gui_vars,$(FREEDOM_GUI_BUILD),$(FREEDOM_GUI_PKG),$(FREEDOMUI_LEXBOR),-I$(CURDIR)/$(FREEDOM_GUI_DEPS)/include) \
	  $(FREEDOM_GUI_BUILD)/freedom
	$(call stripped_copy,$(FREEDOM_GUI_BUILD)/freedom,$@)
else
$(BIN_DIR)/freedom-gui:
	@test -f $@ && echo "keeping prebuilt $@ ($(FREEDOM_DIR)/gui/browser_ui.c is not on the gui/platform.h seam yet)" || { echo "missing $@: need browser_ui.c on the gui/platform.h seam in $(FREEDOM_DIR), make freedom-deps and $(FREEDOMUI_LEXBOR)"; exit 1; }
endif

$(FREEDOM_GUI_FONTS): $(wildcard $(FREEDOM_GUI_DEPS)/share/fonts/dejavu/*.ttf)
	mkdir -p $@
	$(if $(wildcard $(FREEDOM_GUI_DEPS)/share/fonts/dejavu/*.ttf),cp $(FREEDOM_GUI_DEPS)/share/fonts/dejavu/*.ttf $@/)
	touch $@

# FreeDom opens docs/index.html when started without a URL; the page and its
# logo ship from the sibling checkout so the start page is never a copy here.
$(FREEDOM_GUI_FSROOT)/docs: $(FREEDOM_DIR)/docs/index.html $(FREEDOM_DIR)/docs/logo.png
	mkdir -p $@
	cp $(FREEDOM_DIR)/docs/index.html $(FREEDOM_DIR)/docs/logo.png $@/
	touch $@

$(FREEDOM_GUI_FSROOT)/usr: $(FREEDOM_GUI_FONTS)
	touch $@

# The Mozilla root store pinned by tools/build_freedom_deps.sh, at the path
# libcurl is configured to read (docs/spec/network.md, Linux socket ABI).
FREEDOM_GUI_CA = $(FREEDOM_GUI_FSROOT)/etc/ssl/certs/ca-certificates.crt
$(FREEDOM_GUI_CA): $(FREEDOM_GUI_DEPS)/share/ca/cacert.pem
	mkdir -p $(dir $@)
	cp $< $@

$(FREEDOM_GUI_FSROOT)/etc: $(FREEDOM_GUI_CA) $(FREEDOM_GUI_FSROOT)/etc/fonts/fonts.conf
	touch $@

# lxtls: the freedom-gui transport on its own (same static libcurl, OpenSSL,
# CA bundle path and resolver), printing libcurl's verbose transcript and
# the exact failure; docs/spec/network.md, Linux socket ABI.
ifeq ($(FREEDOM_GUI_AVAILABLE),1)
$(BIN_DIR)/lxtls: $(SRC_DIR)/lxtls.c
	$(CC) -static -no-pie -std=gnu11 -O2 -Wall -Wextra -Werror -o $@ $(SRC_DIR)/lxtls.c \
	  $$($(FREEDOM_GUI_PKG) --static --cflags --libs libcurl)
endif

# MiniFS payload (directories land at the MiniFS root under their basename:
# etc/fonts/fonts.conf, etc/ssl/certs/ca-certificates.crt,
# usr/share/fonts/dejavu/*.ttf, docs/index.html). Same-named directories
# from several roots merge (mkfs.minifs.py), so netroot/etc joins this etc.
MINIFS_FREEDOM_GUI_FILES = $(if $(filter 1,$(FREEDOM_GUI_AVAILABLE)),$(BIN_DIR)/freedom-gui $(BIN_DIR)/lxtls $(FREEDOM_GUI_FSROOT)/etc $(FREEDOM_GUI_FSROOT)/usr $(FREEDOM_GUI_FSROOT)/docs,)

# ── freedom-gui host suite: the pure PS/2 set 1 translator behind the
# full FreeDom GUI's MiniOS platform (docs/spec/network.md). Keysym values
# are pinned to the header-only xkbcommon-keysyms.h; no library is linked.
freedom_gui_test: tests/test_ps2_keymap.c $(FREEDOMUI_DIR)/ps2_keymap.c $(FREEDOMUI_DIR)/ps2_keymap.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -std=c11 -Wall -Wextra -Werror -I$(FREEDOM_DIR)/include \
	      -o $(TOOLS_DIR)/freedom_gui_test tests/test_ps2_keymap.c $(FREEDOMUI_DIR)/ps2_keymap.c

# ── MiniFS image tools: mkfs counters match the bitmaps, fsck rejects
# drift, same-named directories merge, duplicate names fail the build
# (docs/spec/shell-fs.md).
test-minifs-tools:
	python3 tests/test_minifs_tools.py -v

test-freedom-gui: freedom_gui_test
	$(TOOLS_DIR)/freedom_gui_test

# ── topogpt3 (TopoGPT3 transformer inference, static ring-3 ELF) ──
# Self-contained single-file C engine.  Loads fp16 weights from MiniFS.
# Built like Lua/DOOM: host gcc -static, ring-3 ET_EXEC, on MiniFS.
TOPOGPT3_SRC = $(PROGS_DIR)/topogpt3/topogpt3.c
TOPOGPT3_WEIGHTS = $(abspath $(PROGS_DIR)/topogpt3/topogpt3.fp16)
TOPOGPT3_VOCAB   = $(abspath $(PROGS_DIR)/topogpt3/vocab.bin)

# Vocabulary: the GPT-2 BPE table in the MiniOS VOCB binary format. Not
# committed; rebuilt on demand from the canonical encoder.json plus
# tools/mkvocab.py, so fresh clones need no model files in git.
TOPOGPT3_ENCODER_URL ?= https://openaipublic.blob.core.windows.net/gpt-2/models/124M/encoder.json
TOPOGPT3_ENCODER = $(PROGS_DIR)/topogpt3/encoder.json

$(TOPOGPT3_VOCAB): tools/mkvocab.py
	curl -sSfL $(TOPOGPT3_ENCODER_URL) -o $(TOPOGPT3_ENCODER)
	python3 tools/mkvocab.py $(TOPOGPT3_ENCODER) $@
	rm -f $(TOPOGPT3_ENCODER)

# Convenience alias: same file by its repo-relative name.
$(PROGS_DIR)/topogpt3/vocab.bin: $(TOPOGPT3_VOCAB)

$(BIN_DIR)/topogpt3.elf: $(TOPOGPT3_SRC)
	$(CC) -static -no-pie -O2 -o $@ $< -lm
	chmod +x $@

# Bare-name alias so `topogpt3` works without the .elf suffix.
$(BIN_DIR)/topogpt3: $(BIN_DIR)/topogpt3.elf
	cp $< $@

# aes/unaes live on MiniFS (ramdisk budget): bare-name commands resolved
# against the MiniFS root by shell_run_elf_minifs; src/aes.c rides along so
# the OS can rebuild them without leaving the machine.
# /tmp exists on MiniFS from the first boot, like on Linux: mkdir(2)
# needs the parent to exist (fontconfig's cache, the lxabi probe).
# Resolver configuration for static glibc (docs/spec/network.md):
# /etc/resolv.conf names the slirp resolver, /etc/hosts serves localhost,
# /etc/nsswitch.conf orders files before dns.
MINIFS_NET_ETC = $(PROGS_DIR)/netroot/etc
# Account database (docs/spec/users.md): passwd/group/shadow merge into
# the same /etc directory the netroot files create (mkfs.minifs.py
# merges same-named directories).
MINIFS_AUTH_ETC = $(PROGS_DIR)/auth/etc
MINIFS_TMP_DIR = $(TOOLS_DIR)/minifs-root/tmp
$(MINIFS_TMP_DIR):
	mkdir -p $@

# Optional external MS-DOS media tree packed into MiniFS for local installer
# runs; production images leave DOS_MEDIA empty.
DOS_MEDIA ?=

MINIFS_FILES = $(MINIFS_DOOM_FILES) $(MINIFS_Q2G_FILES) $(MINIFS_POKEMON_FILES) $(MINIFS_FREEDOM_GUI_FILES) $(MINIFS_TMP_DIR) $(MINIFS_NET_ETC) $(MINIFS_AUTH_ETC) $(if $(DOS_MEDIA),$(DOS_MEDIA),) $(BIN_DIR)/micropython.elf $(BIN_DIR)/micropython \
               $(CPYTHON_FILES) \
               $(BIN_DIR)/lua.elf $(BIN_DIR)/lua \
               $(PROGS_DIR)/lua/minios.c $(PROGS_DIR)/lua/lua_main.c \
               $(BIN_DIR)/lisp.elf $(BIN_DIR)/lisp \
               $(PROGS_DIR)/lisp/lisp.c $(PROGS_DIR)/lisp/minigcc.lisp \
               $(PROGS_DIR)/lisp/tin.c \
               $(BIN_DIR)/topogpt3.elf $(BIN_DIR)/topogpt3 \
               $(TOPOGPT3_WEIGHTS) $(TOPOGPT3_VOCAB) \
               $(BIN_DIR)/nuklear.elf $(BIN_DIR)/nuklear \
               $(BIN_DIR)/piano.elf $(BIN_DIR)/piano \
               $(PROGS_DIR)/piano/piano.c \
               $(BIN_DIR)/opl3 $(SRC_DIR)/opl3.c \
               $(BIN_DIR)/sbtone $(SRC_DIR)/sbtone.c \
               $(BIN_DIR)/tlsget $(PROGS_DIR)/tls_u/tls_u_main.c $(PROGS_DIR)/tls_u/tls_u_port.c \
               $(BIN_DIR)/thdemo $(SRC_DIR)/thdemo.c $(SRC_DIR)/mthreads.h \
               $(BIN_DIR)/lxabi $(SRC_DIR)/lxabi.c \
               $(BIN_DIR)/lxsecc $(SRC_DIR)/lxsecc.c \
               $(BIN_DIR)/bsdsec $(SRC_DIR)/bsdsec.c \
               $(BIN_DIR)/lxsel $(SRC_DIR)/lxsel.c \
               $(BIN_DIR)/lxproc $(BIN_DIR)/lxframe $(SRC_DIR)/lxproc.c \
               $(BIN_DIR)/apsse $(SRC_DIR)/apsse.c \
               $(BIN_DIR)/lxnet $(SRC_DIR)/lxnet.c \
               $(BIN_DIR)/lxsys $(SRC_DIR)/lxsys.c \
               $(BIN_DIR)/fptest $(SRC_DIR)/fptest.c \
               $(BIN_DIR)/aes $(BIN_DIR)/unaes $(SRC_DIR)/aes.c \
               $(BIN_DIR)/sign $(SRC_DIR)/sign.c $(ASM_DIR)/sign.s \
                $(BIN_DIR)/json $(SRC_DIR)/json.c \
                 $(BIN_DIR)/freedom $(SRC_DIR)/freedom.c $(ASM_DIR)/freedom.s \
                 $(BIN_DIR)/freedom3 $(BIN_DIR)/freedom-mini \
                  $(BIN_DIR)/freedom_wl $(SRC_DIR)/freedom_wl.c \
                  $(BIN_DIR)/freedomui $(FREEDOMUI_DIR)/freedomui_minios.c \
                  $(PROGS_DIR)/nuklear/font8x8.c $(PROGS_DIR)/nuklear/nuklear_minios.h \
                 $(PROGS_DIR)/nuklear/nuklear_theme.c $(PROGS_DIR)/nuklear/nuklear_theme.h \
                 $(PROGS_DIR)/etc/themes/current $(PROGS_DIR)/etc/themes/dark \
                 $(PROGS_DIR)/etc/themes/light $(PROGS_DIR)/etc/themes/amber \
                 $(PROGS_DIR)/etc/themes/forest $(PROGS_DIR)/etc/themes/slate \
                 $(PROGS_DIR)/etc/themes/basalt $(PROGS_DIR)/etc/themes/paper \
                 $(PROGS_DIR)/etc/themes/glass \
               $(BIN_DIR)/vedit.elf $(BIN_DIR)/vedit \
               $(PROGS_DIR)/vedit/vedit.c \
               $(BIN_DIR)/doomedit.elf $(BIN_DIR)/doomedit \
               $(PROGS_DIR)/doomedit/doomedit.c \
               $(BIN_DIR)/bx3dedit.elf $(BIN_DIR)/bx3dedit \
               $(PROGS_DIR)/bx3dedit/bx3dedit.c \
               $(BIN_DIR)/bxplay.elf $(BIN_DIR)/bxplay \
               $(PROGS_DIR)/bxplay/bxplay.c \
                $(BIN_DIR)/file.elf $(BIN_DIR)/file \
                $(PROGS_DIR)/file/file.c \
                 $(BIN_DIR)/dosrun.elf $(BIN_DIR)/dosrun $(PROGS_DIR)/dos/HELLO.COM \
               $(BIN_DIR)/paint.elf $(BIN_DIR)/paint $(BIN_DIR)/settings \
                 $(PROGS_DIR)/paint/paint.c \
                 $(BIN_DIR)/wlcomp.elf $(BIN_DIR)/wlcomp \
                 $(PROGS_DIR)/wl/wlcomp.c $(PROGS_DIR)/wl/wl_mini.h \
                 $(PROGS_DIR)/wl/wl_mbox.h $(PROGS_DIR)/wl/wl_client.h \
                 $(PROGS_DIR)/nk_palette.h $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h \
                 $(BIN_DIR)/minicraft.elf $(BIN_DIR)/minicraft \
                 $(PROGS_DIR)/minicraft/minicraft.c \
               $(BX3D_PACKS) $(BX3D_CVMS) $(BX3D_SRCS) \
                $(PROGS_DIR)/etc/association \
               $(PROGS_DIR)/etc/shortcuts \
               $(BIN_DIR)/lzss $(BIN_DIR)/unlzss $(SRC_DIR)/lzss.c $(ASM_DIR)/lzss.s \
               $(BIN_DIR)/lz4 $(BIN_DIR)/unlz4 $(SRC_DIR)/lz4.c $(ASM_DIR)/lz4.s \
               $(BIN_DIR)/lxhello.elf $(BIN_DIR)/lxpair.elf $(BIN_DIR)/lxpty.elf $(BIN_DIR)/ldhello.elf $(BIN_DIR)/w1.elf \
               $(BIN_DIR)/fib.elf $(BIN_DIR)/http.elf $(BIN_DIR)/mtop.elf \
               $(BIN_DIR)/cpl.elf $(BIN_DIR)/kmem.elf $(BIN_DIR)/nx.elf $(BIN_DIR)/mprot.elf $(BIN_DIR)/pcmap.elf $(BIN_DIR)/forktest.elf $(BIN_DIR)/sigtest.elf $(BIN_DIR)/idtest.elf $(BIN_DIR)/pgrptest.elf \
               $(BIN_DIR)/login $(BIN_DIR)/getty $(BIN_DIR)/sh $(BIN_DIR)/secprobe.elf \
               $(BIN_DIR)/mvrn.elf $(BIN_DIR)/execho.elf $(BIN_DIR)/aslr.elf $(BIN_DIR)/burn.elf $(BIN_DIR)/execthr.elf \
               $(BIN_DIR)/mmreuse.elf $(BIN_DIR)/mmreuse \
               $(BIN_DIR)/scfuzz.elf \
               $(BIN_DIR)/spin.elf \
               $(SRC_DIR)/spin.c \
                $(BIN_DIR)/pollready.elf $(BIN_DIR)/pollready \
                $(BIN_DIR)/minigcc.elf \
                $(PROGS_DIR)/etc/host.zip $(PROGS_DIR)/etc/hostile.zip \
                $(PROGS_DIR)/etc/fat.img $(PROGS_DIR)/etc/ext4.img \
                $(CVMOD_DIR)/fib.cvm $(CVMOD_DIR)/w1.cvm $(CVMOD_DIR)/minigcc.cvm $(CVMOD_DIR)/cvmfmt.cvm \
               $(SRC_DIR)/hello.c $(SRC_DIR)/ftest.c $(SRC_DIR)/test.c $(SRC_DIR)/cvmfmt.c \
               $(SRC_DIR)/fib.c $(SRC_DIR)/ldhello.c $(SRC_DIR)/w1.c \
               $(SRC_DIR)/lxhello.c $(SRC_DIR)/lxpair.c $(SRC_DIR)/lxpty.c $(SRC_DIR)/cpl.c $(SRC_DIR)/kmem.c \
               $(SRC_DIR)/mvrn.c $(SRC_DIR)/execho.c $(SRC_DIR)/aslr.c $(SRC_DIR)/burn.c $(SRC_DIR)/execthr.c \
               $(SRC_DIR)/nx.c $(SRC_DIR)/mprot.c $(SRC_DIR)/pcmap.c $(SRC_DIR)/scfuzz.c $(SRC_DIR)/forktest.c $(SRC_DIR)/sigtest.c $(SRC_DIR)/idtest.c $(SRC_DIR)/pgrptest.c $(SRC_DIR)/login.c $(SRC_DIR)/getty.c $(SRC_DIR)/sh.c $(SRC_DIR)/http.c $(SRC_DIR)/cp.c $(SRC_DIR)/mtop.c \
               $(SRC_DIR)/hello.py \
               $(SRC_DIR)/test.lua \
               $(SRC_DIR)/test.lisp \
               $(SRC_DIR)/test_all.sh \
               $(ASM_DIR)/fib.s $(ASM_DIR)/ldhello.s \
               $(ASM_DIR)/w1.s $(ASM_DIR)/http.s $(ASM_DIR)/cp.s $(ASM_DIR)/mtop.s \
                $(DOC_DIR)/hostile.html \
                $(PROGS_DIR)/README.txt \
                $(PROGS_DIR)/icons $(PROGS_DIR)/wall

# Generation 2: gen1 minigcc compiles its own source; 'ld' links it.
# Generation 3: the ld-linked compiler compiles itself again; the gen3
# binary is what ships on the ramdisk. `make selfhost` additionally
# verifies that gen3 reaches the fixed point: its own output of its own
# source is bit-identical to gen3's assembly.
$(TOOLS_DIR)/g2.s: $(MINIGCC_DIR)/minigcc.c $(MINIGCC_BIN)
	$(MINIGCC_BIN) $< > $@.tmp && mv $@.tmp $@

$(TOOLS_DIR)/g2.elf: $(TOOLS_DIR)/g2.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<
	chmod +x $@

$(TOOLS_DIR)/g3.s: $(TOOLS_DIR)/g2.elf $(MINIGCC_DIR)/minigcc.c
	./$(TOOLS_DIR)/g2.elf $(MINIGCC_DIR)/minigcc.c > $@.tmp && mv $@.tmp $@

$(BIN_DIR)/minigcc.elf: $(TOOLS_DIR)/g3.s $(LD_TOOL)
	$(LD_TOOL) -f elf -o $@ $<
	chmod +x $@

selfhost: $(BIN_DIR)/minigcc.elf
	./$(BIN_DIR)/minigcc.elf $(MINIGCC_DIR)/minigcc.c > $(TOOLS_DIR)/g4.s
	@cmp -s $(TOOLS_DIR)/g3.s $(TOOLS_DIR)/g4.s \
	    && echo "selfhost OK: g3.s == g4.s (fixed point)" \
	    || { echo "selfhost FAIL: fixed point not reached"; exit 1; }

# ── Host-side TLS test suite ──────────────────────────────────────
# The TLS engine compiles against the host libc with a generated test
# root injected (tls_test_roots.h); the kernel build never includes it.
# Fixed vectors plus full TLS 1.2 handshakes against openssl-driven
# servers (RSA and ECDSA chains, correct hostname), plus the negative
# set (unknown CA, wrong hostname, expired certificate).
#
# The roots header and the server certificates are generated together
# and live in the same directory (build/tls_test_work): the binary
# embeds the roots while the servers use the certificates, so a stale
# header against fresh certificates fails the suite with an "unknown CA"
# that looks flaky but is a build-order desync.
TLS_WORK    := build/tls_test_work
TLS_ROOTS   := $(TLS_WORK)/tls_test_roots.h

$(TLS_ROOTS): tools/tls_test.py
	python3 tools/tls_test.py --gen-only --regen

tls_test: tls_test.c $(TLS_ROOTS) net/tls.c net/tls_crypto.c net/tls_x509.c \
          tls.h tls_port.h
	$(CC) $(CFLAGS_HOST) -DTLS_TEST -I. -I$(TLS_WORK) -o $(TOOLS_DIR)/tls_test \
	      tls_test.c net/tls.c net/tls_crypto.c net/tls_x509.c

test-tls: tls_test
	python3 tools/tls_test.py

# VMA red-black tree host test (tests/test_vma.c + vma.c)
vma_test: tests/test_vma.c vma.c vma.h
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/vma_test tests/test_vma.c vma.c

# Terminal line discipline host test (tests/test_tty.c + kernel/tty.c)
tty_test: tests/test_tty.c kernel/tty.c headers/tty.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/tty_test tests/test_tty.c kernel/tty.c

test-tty: tty_test
	$(TOOLS_DIR)/tty_test

test-vma: vma_test
	$(TOOLS_DIR)/vma_test

# Signal ABI and helper host test (tests/test_signal.c + headers/ksignal.h)
signal_test: tests/test_signal.c headers/ksignal.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -Iheaders -o $(TOOLS_DIR)/signal_test tests/test_signal.c

test-signal: signal_test
	$(TOOLS_DIR)/signal_test

# PCM ring buffer host test (tests/test_pcm.c + headers/pcm_ring.h)
pcm_test: tests/test_pcm.c headers/pcm_ring.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -o $(TOOLS_DIR)/pcm_test tests/test_pcm.c

test-pcm: pcm_test
	$(TOOLS_DIR)/pcm_test

# VMA benchmark (informational) + fault-injection suite (boyscout gaps 9-10).
vma_bench: tests/test_vma_bench.c vma.c vma.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/vma_bench tests/test_vma_bench.c vma.c

test-vma-bench: vma_bench
	$(TOOLS_DIR)/vma_bench

fault_test: tests/test_fault.c vma.c vma.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/fault_test tests/test_fault.c vma.c

test-fault: fault_test
	$(TOOLS_DIR)/fault_test

# ── Lint doctrine (docs/LINT_TRIAGE.md) ─────────────────────────────
# Hard gate (fails the build): cppcheck clean on kernel + ring-3 sources,
# gcc -Wextra clean on new ring-3 files, clang-tidy curated checks clean.
# Advisory: flawfinder (triaged in LINT_TRIAGE.md), -Wextra on pre-existing
# kernel files (15 grandfathered, none in added lines).
LINT_KERN_SRCS = kernel/loader.c kernel/shell.c kernel/syscalls.c kernel/syscalls_desktop.c kernel/select.c kernel/kfd_io.c \
                 kernel/syscalls_proc.c kernel/abi.c kernel/minifetch.c \
                 kernel/sched.c kernel/mm.c smp.c fs/minifs.c net/net.c net/net_config.c drivers/intel_nic.c \
                 kernel/acpi.c kernel/acpi_hw.c kernel/cred.c kernel/signal.c
LINT_HOST_SRCS = progs/tls_u/tls_u_port.c progs/tls_u/tls_u_main.c \
                 tests/test_fault.c tests/test_vma_bench.c tests/test_acpi.c
LINT_TIDY_CHECKS = bugprone-*,-bugprone-reserved-identifier,-bugprone-easily-swappable-parameters,clang-analyzer-security*,cert-err34-c,cert-err33-c,misc-definitions-in-headers

lint: | $(TOOLS_DIR)
	cppcheck --error-exitcode=1 --inline-suppr --enable=warning,performance,portability \
	    --suppress=missingIncludeSystem --suppress=missingInclude \
	    -I. -Iheaders -Iprogs -Iheaders/arch/x86/boot $(LINT_KERN_SRCS) $(LINT_HOST_SRCS)
	$(CC) -std=c99 -Wall -Wextra -DTLS_RING3 -I. -Iheaders -I$(PROGS_DIR) \
	    -fsyntax-only $(PROGS_DIR)/tls_u/tls_u_main.c $(PROGS_DIR)/tls_u/tls_u_port.c
	clang-tidy $(LINT_HOST_SRCS) --warnings-as-errors='*' \
	    --checks='$(LINT_TIDY_CHECKS)' -- -std=c99 -DTLS_RING3 -I. -Iheaders -I$(PROGS_DIR)
	python3 tools/check_abi_numbers.py
	python3 tools/check_fork_stubs.py
	python3 tools/check_syscall_sanitize.py
	python3 tools/check_spin_discipline.py
	python3 tools/check_addons.py
	python3 tools/check_provenance.py
	python3 tools/check_no_telemetry.py
	python3 tools/check_arch_coupling.py
	python3 tools/check_mutant_anchors.py
	python3 -m py_compile $(UPDATE_TOOL)
	bash -n tools/mutate.sh && bash -n tools/test_bdd.sh && echo "lint: ok"

# Sync primitives host test (tests/test_sync.c + kernel/sync.c).
# sync.c is scheduler-adjacent but keeps no other kernel dependency, so it
# compiles against host stubs: cli/sti never execute on the host and
# current_pid/schedule/proc_get come from the test file.
sync_test: tests/test_sync.c kernel/sync.c sync.h sched.h spinlock.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -DSYNC_HOST_TEST -DSYNC_HOST_CURRENT_PID \
		-Dcurrent_pid=t_cur_pid \
		-o $(TOOLS_DIR)/sync_test tests/test_sync.c kernel/sync.c

test-sync: sync_test
	$(TOOLS_DIR)/sync_test

# Futex host test (tests/test_futex.c + kernel/futex.c).
futex_test: tests/test_futex.c kernel/futex.c futex.h sync.h sched.h spinlock.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -DSYNC_HOST_TEST -DSYNC_HOST_CURRENT_PID \
		-Dcurrent_pid=t_cur_pid \
		-o $(TOOLS_DIR)/futex_test tests/test_futex.c kernel/futex.c

test-futex: futex_test
	$(TOOLS_DIR)/futex_test

# Credential transition host test (tests/test_cred.c + kernel/cred.c).
cred_test: tests/test_cred.c kernel/cred.c cred.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -o $(TOOLS_DIR)/cred_test tests/test_cred.c kernel/cred.c

test-cred: cred_test
	$(TOOLS_DIR)/cred_test

# Permission decision host test (tests/test_perm.c + kernel/perm.c).
perm_test: tests/test_perm.c kernel/perm.c perm.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -o $(TOOLS_DIR)/perm_test tests/test_perm.c kernel/perm.c

test-perm: perm_test
	$(TOOLS_DIR)/perm_test

# Classic BPF checker/interpreter behind Linux seccomp (docs/spec/kernel.md):
# pure, so it links straight into the host test.
seccomp_bpf_test: tests/test_seccomp_bpf.c kernel/seccomp_bpf.c seccomp_bpf.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -std=c11 -Wall -Wextra -Werror -Iheaders \
		-o $(TOOLS_DIR)/seccomp_bpf_test tests/test_seccomp_bpf.c kernel/seccomp_bpf.c

test-seccomp-bpf: seccomp_bpf_test
	$(TOOLS_DIR)/seccomp_bpf_test

# Per-CPU runqueue host test (tests/test_percpu_rq.c + kernel/percpu_rq.c).
percpu_rq_test: tests/test_percpu_rq.c kernel/percpu_rq.c percpu_rq.h sched.h spinlock.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -DSYNC_HOST_TEST \
		-o $(TOOLS_DIR)/percpu_rq_test tests/test_percpu_rq.c kernel/percpu_rq.c

test-percpu-rq: percpu_rq_test
	$(TOOLS_DIR)/percpu_rq_test

# Batch executor host test (tests/test_batch.c + kernel/batch.c).
batch_test: tests/test_batch.c kernel/batch.c batch.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/batch_test tests/test_batch.c kernel/batch.c

test-batch: batch_test
	$(TOOLS_DIR)/batch_test

# RCU-lite host test (tests/test_rcu.c + kernel/rcu.c).
rcu_test: tests/test_rcu.c kernel/rcu.c rcu.h sched.h spinlock.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -DSYNC_HOST_TEST -DRCU_HOST_TEST \
		-o $(TOOLS_DIR)/rcu_test tests/test_rcu.c kernel/rcu.c

test-rcu: rcu_test
	$(TOOLS_DIR)/rcu_test

# Sanitize-macro host test (tests/test_sanitize.c + sanitize.h).
sanitize_test: tests/test_sanitize.c sanitize.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/sanitize_test tests/test_sanitize.c

test-sanitize: sanitize_test
	$(TOOLS_DIR)/sanitize_test

abi_test: tests/test_abi.c kernel/abi.c abi.h progs/minios_abi.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -Iprogs -DABI_HOST_TEST -o $(TOOLS_DIR)/abi_test tests/test_abi.c kernel/abi.c

test-abi: abi_test
	$(TOOLS_DIR)/abi_test

# Tick bus host test (tests/test_tick.c + kernel/tick.c).
tick_test: tests/test_tick.c kernel/tick.c tick.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/tick_test tests/test_tick.c kernel/tick.c

test-tick: tick_test
	$(TOOLS_DIR)/tick_test

# 16-bit CPU interpreter host test (progs/msdos/cpu16.c).
cpu16_test: tests/test_cpu16.c progs/msdos/cpu16.c progs/msdos/cpu16.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -Werror -Iprogs/msdos -o $(TOOLS_DIR)/cpu16_test tests/test_cpu16.c progs/msdos/cpu16.c

test-msdos-cpu: cpu16_test
	$(TOOLS_DIR)/cpu16_test

# MS-DOS machine host test (progs/msdos/dos.c).
dos_test: tests/test_dos.c progs/msdos/dos.c progs/msdos/dos.h progs/msdos/cpu16.c progs/msdos/cpu16.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -Werror -Iprogs/msdos -o $(TOOLS_DIR)/dos_test tests/test_dos.c progs/msdos/dos.c progs/msdos/cpu16.c

test-msdos-dos: dos_test
	$(TOOLS_DIR)/dos_test

# Pipe ring host test (tests/test_pipe.c + headers/pipe.h, header-only).
pipe_test: tests/test_pipe.c headers/pipe.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/pipe_test tests/test_pipe.c

test-pipe: pipe_test
	$(TOOLS_DIR)/pipe_test

# Panic backtrace host test (tests/test_panic.c + headers/panic.h).
panic_test: tests/test_panic.c headers/panic.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/panic_test tests/test_panic.c

test-panic: panic_test
	$(TOOLS_DIR)/panic_test

# httpd wire host test (tests/test_httpd.c + headers/httpd.h).
httpd_test: tests/test_httpd.c headers/httpd.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/httpd_test tests/test_httpd.c

test-httpd: httpd_test
	$(TOOLS_DIR)/httpd_test

# Ed25519 host test (tests/test_sign.c + kernel/ed25519.c + headers/sign.h).
sign_test: tests/test_sign.c kernel/ed25519.c headers/sign.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/sign_test tests/test_sign.c kernel/ed25519.c

test-sign: sign_test
	$(TOOLS_DIR)/sign_test

# HAL I/O host test (tests/test_hal_io.c + arch/x86/hal_io.h).
hal_test: tests/test_hal_io.c arch/x86/hal_io.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/hal_test tests/test_hal_io.c

test-hal: hal_test
	$(TOOLS_DIR)/hal_test

# PCI config-space host test (tests/test_pci.c + headers/drivers/pci.h).
pci_test: tests/test_pci.c headers/drivers/pci.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/pci_test tests/test_pci.c

test-pci: pci_test
	$(TOOLS_DIR)/pci_test

# ACPI table parser host test (tests/test_acpi.c + kernel/acpi.c): RSDP,
# RSDT/XSDT, MADT, FADT and the DSDT \_S5 package from synthetic tables.
acpi_test: tests/test_acpi.c kernel/acpi.c headers/acpi.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/acpi_test tests/test_acpi.c kernel/acpi.c

test-acpi: acpi_test
	$(TOOLS_DIR)/acpi_test

# USB HID host test (tests/test_usbhid.c + drivers/usbhid.c against the
# tests/stubs kernel header, so the usage table, the report differ and the
# mouse decoder run on the host with no QEMU boot).
usbhid_test: tests/test_usbhid.c tests/stubs/settings_stub.c drivers/usbhid.c drivers/xhci.c tests/stubs/kernel.h | $(TOOLS_DIR)
	$(CC) -Itests/stubs $(CFLAGS_HOST) -I. -Iprogs -o $(TOOLS_DIR)/usbhid_test tests/test_usbhid.c tests/stubs/settings_stub.c

test-usbhid: usbhid_test
	$(TOOLS_DIR)/usbhid_test

# USB mass-storage host test (tests/test_usbblk.c + drivers/usbblk.c against
# the tests/stubs kernel header: CBW framing and the CSW acceptance rule).
usbblk_test: tests/test_usbblk.c drivers/usbblk.c drivers/xhci.c tests/stubs/kernel.h | $(TOOLS_DIR)
	$(CC) -Itests/stubs $(CFLAGS_HOST) -I. -Iprogs -o $(TOOLS_DIR)/usbblk_test tests/test_usbblk.c

test-usbblk: usbblk_test
	$(TOOLS_DIR)/usbblk_test

# xHCI controller host test (tests/test_xhci.c + drivers/xhci.c against the
# tests/stubs kernel header: TRB size, DCI mapping, descriptor walk).
xhci_test: tests/test_xhci.c drivers/xhci.c tests/stubs/kernel.h | $(TOOLS_DIR)
	$(CC) -Itests/stubs $(CFLAGS_HOST) -I. -Iprogs -o $(TOOLS_DIR)/xhci_test tests/test_xhci.c

test-xhci: xhci_test
	$(TOOLS_DIR)/xhci_test

# RTC date-math host test (tests/test_rtc.c + rtc.h inline).
rtc_test: tests/test_rtc.c rtc.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/rtc_test tests/test_rtc.c

test-rtc: rtc_test
	$(TOOLS_DIR)/rtc_test

# Vedit IDE build-contract host test (tests/test_vedit_build.c, spec pin).
vedit_build_test: tests/test_vedit_build.c | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/vedit_build_test tests/test_vedit_build.c

test-vedit: vedit_build_test
	$(TOOLS_DIR)/vedit_build_test

# File browser assoc-contract host test (tests/test_file_assoc.c, spec pin).
file_assoc_test: tests/test_file_assoc.c progs/file/file_assoc.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/file_assoc_test tests/test_file_assoc.c

test-file: file_assoc_test
	$(TOOLS_DIR)/file_assoc_test

# Bump arena host test (tests/test_arena.c, spec pin).
arena_test: tests/test_arena.c headers/arena.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/arena_test tests/test_arena.c

test-arena: arena_test
	$(TOOLS_DIR)/arena_test

# Page cache store host test (tests/test_pcache.c + fs/pcache.c).
pcache_test: tests/test_pcache.c fs/pcache.c headers/pcache.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -DSYNC_HOST_TEST -I. -Iheaders -Iprogs -o $(TOOLS_DIR)/pcache_test tests/test_pcache.c

test-pcache: pcache_test
	$(TOOLS_DIR)/pcache_test

# Minimal dynamic-linker parser host test (tests/test_ldso.c +
# kernel/ldso_parse.c, no fixtures: images built in memory).
ldso_test: tests/test_ldso.c kernel/ldso_parse.c headers/ldso.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/ldso_test tests/test_ldso.c

test-ldso: ldso_test
	$(TOOLS_DIR)/ldso_test

# Leak tracker host test (tests/test_leakcheck.c, spec pin).
leakcheck_test: tests/test_leakcheck.c headers/leakcheck.h progs/file/file_assoc.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/leakcheck_test tests/test_leakcheck.c

test-leakcheck: leakcheck_test
	$(TOOLS_DIR)/leakcheck_test

# Paint canvas/PNG-contract host test (tests/test_paint.c, spec pin).
paint_test: tests/test_paint.c | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/paint_test tests/test_paint.c

test-paint: paint_test
	$(TOOLS_DIR)/paint_test

# Shared ring-3 PNG helpers host test (tests/test_minios_png.c, spec pin).
mpng_test: tests/test_minios_png.c progs/minios_png.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/mpng_test tests/test_minios_png.c

test-png: mpng_test
	$(TOOLS_DIR)/mpng_test

# Frozen mip installer host test (tests/test_mip.py, docs/spec/python.md):
# pure URL/HTTP vectors under CPython plus a live install through the
# static micropython.elf against a local http.server (plain, redirect,
# chunked/https refusals, CLI). The ELF must carry MICROPY_PY_SOCKET=1,
# so the target depends on it.
test-mip: $(BIN_DIR)/micropython.elf
	python3 tests/test_mip.py

# select(2)/pselect6(2) fd_set<->pollfd mapping host test
# (tests/test_select_map.c, docs/spec/python.md).
smap_test: tests/test_select_map.c headers/select_map.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/smap_test tests/test_select_map.c

test-select-map: smap_test
	$(TOOLS_DIR)/smap_test

# Doom PWAD grid-compiler host test (tests/test_doom_pwad.py, ADR-0022).
# Covers the python writer plus the C editor roundtrip: the C --demo
# output must pass the python checker and vice versa, so the two
# implementations cannot drift apart silently. Every bundled level
# (--preset 0-8) exports and passes the checker too.
test-doomedit: $(BIN_DIR)/doomedit.elf
	python3 tests/test_doom_pwad.py
	$(BIN_DIR)/doomedit.elf --demo $(TOOLS_DIR)/doomedit_demo.wad
	python3 tools/doom_pwad.py check $(TOOLS_DIR)/doomedit_demo.wad
	for i in 0 1 2 3 4 5 6 7 8; do \
	    $(BIN_DIR)/doomedit.elf --preset $$i $(TOOLS_DIR)/doomedit_level$$i.wad || exit 1; \
	    python3 tools/doom_pwad.py check $(TOOLS_DIR)/doomedit_level$$i.wad || exit 1; \
	done

# BX3D codec and tile-map generator host tests. The boot-side proof is
# `MATCH=BX3D ./tools/test_bdd.sh` (x86-64 ABI JIT words on the host gate
# with the other host suites).
test-bx3dedit: $(BIN_DIR)/bx3dedit.elf
	$(BIN_DIR)/bx3dedit.elf --demo $(TOOLS_DIR)/bx3dedit_demo.txt
	$(BIN_DIR)/bx3dedit.elf --check $(TOOLS_DIR)/bx3dedit_demo.txt
	$(BIN_DIR)/bx3dedit.elf --preset "Stone Halls" $(TOOLS_DIR)/bx3dedit_p0.txt
	$(BIN_DIR)/bx3dedit.elf --check $(TOOLS_DIR)/bx3dedit_p0.txt
	$(BIN_DIR)/bx3dedit.elf --random 42 $(TOOLS_DIR)/bx3dedit_r.txt
	$(BIN_DIR)/bx3dedit.elf --check $(TOOLS_DIR)/bx3dedit_r.txt
	python3 tools/bx3d_tilegen.py check $(TOOLS_DIR)/bx3dedit_demo.txt
	python3 tools/bx3d_tilegen.py check $(TOOLS_DIR)/bx3dedit_p0.txt
	python3 tools/bx3d_tilegen.py check $(TOOLS_DIR)/bx3dedit_r.txt

test-bx3d:
	python3 tools/bx3d_pack.py selftest
	python3 tools/test_bx3d.py

# Shared Nuklear theme host test (tests/test_theme.c, spec pin).
theme_test: tests/test_theme.c progs/nuklear/nuklear_theme.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/theme_test tests/test_theme.c

test-theme: theme_test
	$(TOOLS_DIR)/theme_test

# Device-registry host test (tests/test_driver.c + drivers/driver.c).
driver_test: tests/test_driver.c drivers/driver.c driver.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/driver_test tests/test_driver.c drivers/driver.c

test-driver: driver_test
	$(TOOLS_DIR)/driver_test

modifiers_test: tests/test_modifiers.c drivers/modifiers.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/modifiers_test tests/test_modifiers.c

test-modifiers: modifiers_test
	$(TOOLS_DIR)/modifiers_test

notify_test: tests/test_notify.c wm_notify.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/notify_test tests/test_notify.c

test-notify: notify_test
	$(TOOLS_DIR)/notify_test

# DOOM-melt desktop effect host test (headers/vga_fx.h, spec pin).
fx_test: tests/test_fx.c vga_fx.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/fx_test tests/test_fx.c

test-fx: fx_test
	$(TOOLS_DIR)/fx_test

# Wobbly-window spring mesh host test (headers/wm_jelly.h).
jelly_test: tests/test_jelly.c wm_jelly.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/jelly_test tests/test_jelly.c

test-jelly: jelly_test
	$(TOOLS_DIR)/jelly_test

# Window chrome pixel math host test (headers/wm_chrome.h: shadows, corners, gradients).
chrome_test: tests/test_chrome.c wm_chrome.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/chrome_test tests/test_chrome.c

test-chrome: chrome_test
	$(TOOLS_DIR)/chrome_test

# Frosted-glass box blur host test (headers/wm_blur.h).
blur_test: tests/test_blur.c wm_blur.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/blur_test tests/test_blur.c

test-blur: blur_test
	$(TOOLS_DIR)/blur_test

# UTF-8 decoder host test (headers/utf8.h: valid forms, Latin-1 fallback).
utf8_test: tests/test_utf8.c $(PROGS_DIR)/utf8.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/utf8_test tests/test_utf8.c

test-utf8: utf8_test
	$(TOOLS_DIR)/utf8_test

# Fluid dock magnification host test (headers/wm_dock.h: bell, ramp, sampler).
dock_test: tests/test_dock.c wm_dock.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/dock_test tests/test_dock.c

test-dock: dock_test
	$(TOOLS_DIR)/dock_test

# README desktop image: boots the image headless, verifies the desktop is
# painted and only then rewrites docs/img/desktop.png (tools/test_readme_shot.py).
# deploynator runs it on every release through deploynator.toml.
readme-shot: os.img
	python3 tools/test_readme_shot.py

# Window manager geometry and event host test (header-only wm_geom.h + wm_events.h).
wm_test: tests/test_wm.c wm_geom.h wm_events.h wm_window.h wm_render.h wm_tiling.h wm_focus.h wm_layout.h wm_gfxview.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/wm_test tests/test_wm.c

# Start menu decisions and the interface font (docs/spec/desktop.md).
startmenu_test: tests/test_startmenu.c startmenu_model.h ui_font.h $(PROGS_DIR)/etc/ui.fnt $(PROGS_DIR)/etc/term.fnt | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/startmenu_test tests/test_startmenu.c

test-startmenu: startmenu_test
	$(TOOLS_DIR)/startmenu_test $(PROGS_DIR)/etc/ui.fnt $(PROGS_DIR)/etc/term.fnt

# System settings rules (docs/spec/desktop.md, "Settings").
settings_test: tests/test_settings.c settings_model.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/settings_test tests/test_settings.c

# DHCP messages against damaged and hostile replies (docs/spec/network.md).
dhcp_test: tests/test_dhcp.c headers/dhcp_msg.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -fsanitize=address,undefined -Iheaders -o $(TOOLS_DIR)/dhcp_test tests/test_dhcp.c

test-dhcp: dhcp_test
	$(TOOLS_DIR)/dhcp_test

test-settings: settings_test
	$(TOOLS_DIR)/settings_test

test-wm: wm_test
	$(TOOLS_DIR)/wm_test

# Wayland-mini wire/compositor host test (progs/wl/wl_mini.h, ADR-0024).
wl_test: tests/test_wl.c progs/wl/wl_mini.h progs/wl/wl_mbox.h progs/wl/wl_client.h progs/wl/wl_pixbuf.h progs/nk_palette.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/wl_test tests/test_wl.c

test-wl: wl_test
	$(TOOLS_DIR)/wl_test

# Wayland-mini desktop (ADR-0026, Fase 4): boot os.img, attach three demo
# clients over the mailbox transport and run wlcomp --server in the
# background, then attach the console for interactive use. Headless CI
# instead screendumps and powers off: WL_HEADLESS=1 WL_SHOT=out.png make wl.
wl: os.img
	python3 tools/boot_wl.py

# Fast host unit suites, one command for CI (excludes test-tls, which
# drives openssl servers, and the QEMU-backed BDD/MCP suites).
test-host: sync_test cred_test perm_test vma_test futex_test percpu_rq_test batch_test rcu_test sanitize_test tick_test cpu16_test pipe_test panic_test pci_test httpd_test sign_test hal_test driver_test ktime_test randmix_test wm_test fx_test jelly_test chrome_test blur_test dock_test utf8_test modifiers_test notify_test abi_test wl_test fat_test ext4_test lisp-host
	$(TOOLS_DIR)/sync_test
	$(TOOLS_DIR)/cred_test
	$(TOOLS_DIR)/perm_test
	$(TOOLS_DIR)/vma_test
	$(TOOLS_DIR)/futex_test
	$(TOOLS_DIR)/percpu_rq_test
	$(TOOLS_DIR)/batch_test
	$(TOOLS_DIR)/rcu_test
	$(TOOLS_DIR)/sanitize_test
	$(TOOLS_DIR)/tick_test
	$(TOOLS_DIR)/cpu16_test
	$(TOOLS_DIR)/dos_test
	$(TOOLS_DIR)/hal_test
	$(TOOLS_DIR)/driver_test
	$(TOOLS_DIR)/ktime_test
	$(TOOLS_DIR)/randmix_test
	$(TOOLS_DIR)/wm_test
	$(TOOLS_DIR)/fx_test
	$(TOOLS_DIR)/jelly_test
	$(TOOLS_DIR)/chrome_test
	$(TOOLS_DIR)/blur_test
	$(TOOLS_DIR)/dock_test
	$(TOOLS_DIR)/utf8_test
	$(TOOLS_DIR)/modifiers_test
	$(TOOLS_DIR)/notify_test
	$(TOOLS_DIR)/abi_test
	$(TOOLS_DIR)/wl_test
	$(TOOLS_DIR)/fat_test
	$(TOOLS_DIR)/ext4_test
	python3 tools/test_lisp.py --binary $(TOOLS_DIR)/lisp

# FAT32 loopback driver host test (tests/test_fat32.c + fs/fat32.c with
# stubbed kernel surface over a synthetic in-memory image).
fat_test: tests/test_fat32.c fs/fat32.c headers/fat32.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -Iheaders -Iprogs -o $(TOOLS_DIR)/fat_test tests/test_fat32.c

test-fat: fat_test
	$(TOOLS_DIR)/fat_test

# ext4 loopback driver host test (tests/test_ext4.c + fs/ext4.c with
# stubbed kernel surface over a synthetic in-memory image).
ext4_test: tests/test_ext4.c fs/ext4.c headers/ext4.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -Iheaders -Iprogs -o $(TOOLS_DIR)/ext4_test tests/test_ext4.c

test-ext4: ext4_test
	$(TOOLS_DIR)/ext4_test

# Phase 0.2/0.3 host test: pure TSC-to-microsecond conversion in ktime.h.
ktime_test: tests/test_ktime.c ktime.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/ktime_test tests/test_ktime.c

test-ktime: ktime_test
	$(TOOLS_DIR)/ktime_test

# Phase 0.5 host test: getrandom splitmix64 mixer in randmix.h.
randmix_test: tests/test_randmix.c randmix.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/randmix_test tests/test_randmix.c

test-randmix: randmix_test
	$(TOOLS_DIR)/randmix_test

# ── Ramdisk image ─────────────────────────────────────────────────
# The Makefile is a prerequisite because it carries the file list: editing
# PROGS must invalidate the image even when no individual file changed.
$(PROGS_DIR)/etc/abi: tools/abi_stamp.c progs/minios_abi.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -I. -o $(TOOLS_DIR)/abi_stamp tools/abi_stamp.c
	$(TOOLS_DIR)/abi_stamp > $@

# Defined before its first use: prerequisite lists expand when the line is read,
# so a later definition leaves ramdisk.bin packing the files before they are signed.
SIGNED_STAMP = $(TOOLS_DIR)/signed-stamp
ramdisk.bin: $(PROGS) $(DESKTOP_ART) $(SIGNED_STAMP) tools/mkramdisk.py Makefile
	python3 tools/mkramdisk.py $@ $(PROGS)

ramdisk_data.c: ramdisk.bin
	xxd -i $< | sed 's/ramdisk_bin/embedded_ramdisk/; s/unsigned char/const unsigned char/; s/\[\] =/[] __attribute__((section(".ramdisk"))) __attribute__((used)) =/' > $@

# ── Boot path ─────────────────────────────────────────────────────
stage1.o: arch/x86/boot/stage1.S $(BOOTDEFS)
	$(CC) $(CFLAGS_BOOT) -c $< -o $@

stage1.elf: stage1.o arch/x86/boot/stage1.ld
	$(LD) -m elf_i386 -T arch/x86/boot/stage1.ld $< -o $@

stage1.bin: stage1.elf
	$(OBJCOPY) -O binary $< $@

stage2.o: arch/x86/boot/stage2.S $(BOOTDEFS) kernel.bin $(KASLR_STAMP)
	$(CC) $(CFLAGS_BOOT) $(KASLR_FLAG) \
	      -DKERNEL_SECTORS=$$(( ($$(stat -c%s kernel.bin) + $(SECTOR_BYTES) - 1) / $(SECTOR_BYTES) )) \
	      -c $< -o $@

stage2.elf: stage2.o arch/x86/boot/stage2.ld
	$(LD) -m elf_i386 -T arch/x86/boot/stage2.ld $< -o $@

stage2.bin: stage2.elf
	$(OBJCOPY) -O binary $< $@

# ── UEFI stub (Phase 1 environment proof, boot/uefi_stub.c) ──────
# Freestanding PE32+ application: i386pep link, subsystem EFI (10),
# entry efi_main. No gnu-efi: the stub carries its own table types.
# uefi.img is a whole-disk FAT image (mtools superfloppy layout)
# OVMF boots as a hard disk; the BDD uefi slice asserts the banner.
uefi_stub.o: boot/uefi_stub.c headers/arch/x86/boot/bootdefs.h headers/arch/x86/boot/uefi_tramp.h
	$(CC) -m64 -ffreestanding -nostdlib -nostartfiles -nodefaultlibs -Wall -Os -fshort-wchar -mno-red-zone -fno-pic -fno-ident -mcmodel=large -Iheaders/arch/x86/boot -c $< -o $@

BOOTX64.EFI: uefi_stub.o
	$(LD) -m i386pep --subsystem 10 -e efi_main $< -o $@

# The same loader for 32-bit firmware on a 64-bit processor. The firmware
# aligns 64-bit fields to 8 bytes, which 32-bit GCC does only when told to, and
# ld loses the offsets into merged strings when it writes this format.
uefi_stub32.o: boot/uefi_stub.c headers/arch/x86/boot/bootdefs.h headers/arch/x86/boot/uefi_tramp.h
	$(CC) -m32 -malign-double -fno-merge-constants -ffreestanding -nostdlib -Wall -Os -fshort-wchar -fno-pic -fno-ident -fno-stack-protector -fcf-protection=none -mno-sse -Iheaders/arch/x86/boot -c $< -o $@

BOOTIA32.EFI: uefi_stub32.o
	$(LD) -m i386pe --subsystem 10 -e efi_main $< -o $@

uefi.img: BOOTX64.EFI kernel.bin tools/uefi_part.sfdisk
	rm -f $@
	dd if=/dev/zero of=$@ bs=1M count=32 status=none
	sfdisk $@ < tools/uefi_part.sfdisk > /dev/null 2>&1
	MTOOLS_SKIP_CHECK=1 mformat -i $@@@1048576 ::
	MTOOLS_SKIP_CHECK=1 mmd -i $@@@1048576 ::/EFI
	MTOOLS_SKIP_CHECK=1 mmd -i $@@@1048576 ::/EFI/BOOT
	MTOOLS_SKIP_CHECK=1 mcopy -o -i $@@@1048576 BOOTX64.EFI ::/EFI/BOOT/BOOTX64.EFI
	MTOOLS_SKIP_CHECK=1 mcopy -o -i $@@@1048576 kernel.bin ::/kernel.bin
	MTOOLS_SKIP_CHECK=1 mdir -i $@@@1048576 ::/EFI/BOOT | grep -q BOOTX64
	MTOOLS_SKIP_CHECK=1 mdir -i $@@@1048576 :: | grep -q kernel

uefi: uefi.img

# ── Kernel ────────────────────────────────────────────────────────
kernel.o: kernel.c net.h net/net_config.h settings.h acpi_hw.h acpi.h tty.h kernel.h minifs.h ide.h block.h sched.h pcache.h syscall_asm.h drivers/virtio_blk.h drivers/xhci.h drivers/usbhid.h drivers/usbblk.h drivers/ahci.h arch/x86/cpu_setup.h arch/x86/boot/bootdefs.h progs/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

console.o: kernel/console.c kernel.h sched.h vga_fb.h xxhash.h stb_api.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

shell.o: kernel/shell.c net/net_config.h settings.h startmenu.h acpi_hw.h acpi.h kernel.h net.h minifs.h sched.h vga_fb.h pcspk.h \
         sb16.h pcm2.h rtc.h drivers/kbd.h xxhash.h zip.h shell.h editor.h percpu_rq.h wm_notify.h minifetch.h kernel/console_in.h httpd.h drivers/virtio_blk.h drivers/virtio_net.h drivers/nvme.h drivers/ahci.h pcache.h drivers/xhci.h drivers/usbhid.h drivers/usbblk.h proc_sec.h spawn.h tlb.h $(PROGS_DIR)/minios_abi.h
# NOTE: -Os, not the kernel-wide -O1. shell.o is the largest TU (~40 KB)
# and the image ends just below USER_LOAD_BASE, so the check-size gate
# is binding: bytes matter more than compiler speed in the prompt,
# completion and builtin dispatch paths.
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

editor.o: kernel/editor.c kernel.h shell.h editor.h vga_fb.h kernel/console_in.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

console_in.o: kernel/console_in.c sched.h settings.h kernel.h drivers/kbd.h drivers/xhci.h drivers/usbhid.h vga_fb.h kernel/console_in.h tty.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@
pty.o: kernel/pty.c kernel.h pty.h tty.h pipe.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

tty.o: kernel/tty.c tty.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

vga_cursor.o: kernel/vga_cursor.c kernel.h vga_fb.h kernel/vga_cursor.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

serial.o: kernel/serial.c kernel.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

string.o: kernel/string.c kernel.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

ed25519.o: kernel/ed25519.c headers/sign.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

loader.o: kernel/loader.c kernel.h headers/ldso.h headers/pcache.h headers/minifs.h vga_fb.h sched.h headers/sign.h $(PROGS_DIR)/minios_abi.h
# NOTE: -Os, same pattern as shell.o (measured -2.2 KB vs -O1). Revalidate
# with the ELF/CVM load scenarios (cpl/kmem/nx/mmreuse/fib/w1) after change.
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

ldso_parse.o: kernel/ldso_parse.c headers/ldso.h
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

vma.o: vma.c vma.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

mm.o: kernel/mm.c kernel.h sched.h $(BOOTDEFS) $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

scrollback.o: kernel/scrollback.c kernel.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

paging.o: kernel/mm/paging.c kernel.h headers/ldso.h $(BOOTDEFS) vga_fb.h arch/x86/msr.h tlb.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

cow.o: kernel/mm/cow.c kernel.h $(BOOTDEFS) vga_fb.h tlb.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

swap.o: kernel/mm/swap.c kernel.h ide.h block.h lz4_kernel.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

ramdisk.o: fs/ramdisk.c kernel.h third_party/miniz/miniz.h
	$(CC) $(CFLAGS_KERN) -Ithird_party/miniz -c $< -o $@

time.o: kernel/time.c kernel.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

kbd.o: drivers/kbd.c kernel.h startmenu.h vga_fb.h drivers/kbd.h drivers/modifiers.h arch/x86/hal_io.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

mouse.o: drivers/mouse.c kernel.h arch/x86/hal_io.h drivers/mouse.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@
	$(CC) $(CFLAGS_KERN) -c $< -o $@

printf.o: kernel/printf.c kernel.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

klog.o: kernel/klog.c kernel.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

exec_image.o: kernel/exec_image.c exec_image.h kernel.h minifs.h perm.h sched.h spawn.h vma.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

exec.o: kernel/exec.c kernel.h $(BOOTDEFS) arch/x86/msr.h vga_fb.h sched.h drivers/kbd.h proc_sec.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

kfd_io.o: kernel/kfd_io.c kernel.h sched.h ksignal.h net.h pty.h
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

select.o: kernel/select.c kernel.h sanitize.h net.h select_map.h syscalls_desktop.h sched.h ksignal.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

syscalls_desktop.o: kernel/syscalls_desktop.c pledge.h kernel/console_in.h syscalls_desktop.h settings.h settings_model.h kernel.h sched.h minifs.h net.h vga_fb.h drivers/kbd.h arch/x86/hal_io.h sanitize.h sync.h ktime.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

syscalls.o: kernel/syscalls.c pledge.h syscalls_desktop.h kernel.h tty.h pty.h net.h tls.h $(BOOTDEFS) minifs.h ide.h block.h sched.h vga_fb.h pcspk.h sb16.h pcm2.h rtc.h lz4_kernel.h drivers/kbd.h arch/x86/hal_io.h arch/x86/msr.h zip.h futex.h batch.h rcu.h percpu_rq.h sanitize.h select_map.h syscalls_proc.h shell.h spawn.h driver.h pipe.h ktime.h randmix.h proc_sec.h tlb.h $(PROGS_DIR)/minios_abi.h
# NOTE: -Os, same pattern as shell.o (measured -3.5 KB vs -O1). The
# dispatcher is a large switch, cold paths dominate; revalidate with
# test_all.sh plus the syscall-heavy BDD scenarios after any change here.
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

spawn.o: kernel/spawn.c spawn.h kernel.h sched.h vma.h arch/x86/msr.h arena.h minifs.h vga_fb.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

syscalls_proc.o: kernel/syscalls_proc.c pledge.h kernel.h sched.h syscalls_proc.h proc_sec.h $(PROGS_DIR)/minios_abi.h ksignal.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

vfs.o: fs/vfs.c kernel.h fs/ramdisk.c
	$(CC) $(CFLAGS_KERN) -c $< -o $@

fat32.o: fs/fat32.c kernel.h minifs.h fat32.h fsimg.h block.h ide.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

ext4.o: fs/ext4.c kernel.h minifs.h ext4.h fsimg.h block.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

fsimg.o: fs/fsimg.c kernel.h minifs.h fsimg.h block.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

procfs.o: fs/procfs.c procfs.h kernel.h sched.h proc_sec.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

kfile.o: fs/kfile.c kernel.h pipe.h pty.h procfs.h sched.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

pcache.o: fs/pcache.c kernel.h pcache.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

redirect.o: kernel/redirect.c kernel.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

panic.o: kernel/panic.c kernel.h sched.h vga_fb.h panic.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

clip.o: kernel/clip.c kernel.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

symtab.o: kernel/symtab.c kernel.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

net.o: net/net.c net.h kernel.h sched.h net/rtl8139.h drivers/virtio_net.h drivers/intel_nic.h net/net_config.h dhcp_msg.h
# NOTE: -Os, same pattern as shell.o (measured -1.8 KB vs -O1). Revalidate
# with the net/freedom/tls BDD scenarios after any change here.
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

net_config.o: net/net_config.c net/net_config.h dhcp_msg.h net.h kernel.h randmix.h
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

rtl8139.o: net/rtl8139.c net.h net/rtl8139.h kernel.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

intel_nic.o: drivers/intel_nic.c kernel.h net.h sched.h drivers/pci.h drivers/intel_nic.h arch/x86/hal_io.h
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

virtio_net.o: drivers/virtio_net.c kernel.h net.h drivers/pci.h drivers/virtio_net.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

tls.o: net/tls.c tls.h tls_port.h tls_roots.h kernel.h net.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

tls_crypto.o: net/tls_crypto.c tls.h tls_port.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

tls_x509.o: net/tls_x509.c tls.h tls_port.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

ramdisk_data.o: ramdisk_data.c
	$(CC) $(CFLAGS_KERN) -c $< -o $@

ide.o: drivers/ide.c ide.h driver.h kernel.h drivers/pci.h arch/x86/hal_io.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

virtio_blk.o: drivers/virtio_blk.c kernel.h driver.h drivers/pci.h drivers/virtio_blk.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

nvme.o: drivers/nvme.c kernel.h driver.h drivers/pci.h drivers/nvme.h arch/x86/hal_io.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

ahci.o: drivers/ahci.c kernel.h driver.h drivers/pci.h drivers/ahci.h arch/x86/hal_io.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

xhci.o: drivers/xhci.c kernel.h drivers/pci.h drivers/xhci.h arch/x86/hal_io.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

usbhid.o: drivers/usbhid.c settings.h kernel.h drivers/xhci.h drivers/kbd.h vga_fb.h drivers/modifiers.h arch/x86/hal_io.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

usbblk.o: drivers/usbblk.c kernel.h driver.h drivers/xhci.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

block.o: drivers/block.c block.h minifs.h ide.h driver.h kernel.h drivers/virtio_blk.h drivers/nvme.h drivers/ahci.h drivers/usbblk.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

driver.o: drivers/driver.c driver.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

minifs.o: fs/minifs.c minifs.h block.h ide.h kernel.h pcache.h
# NOTE: -Os, same pattern as shell.o (measured -2.6 KB vs -O1). Revalidate
# with the filesystem-heavy suites (test_all.sh, lua/python suites writing
# through the MiniFS fallback) after any change here.
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

lz4_kernel.o: kernel/lz4_kernel.c lz4_kernel.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

# xxHash XXH64: pure integer, freestanding-safe, compiled straight into the
# kernel image. Exposed to ET_REL programs through the kernel symbol table
# ("XXH64") and to the shell through the `hash` builtin.  The full xxhash.c
# drags in XXH3/XXH128 which reference memcpy/memcmp/free; redirect those
# to the kernel's own implementations so the link resolves.
xxhash.o: third_party/xxhash/xxhash.c third_party/xxhash/xxhash.h
	$(CC) $(CFLAGS_UPSTREAM) -Dmemcpy=kmemcpy -Dmemmove=kmemmove -Dmemset=kmemset -Dmemcmp=kmemcmp -Dmalloc=kmalloc -Dfree=kfree -c $< -o $@

# stb image API: the single-header decode library compiled into the kernel
# with PNG/TGA codecs only and the allocator redirected to the kernel heap.
# -Wno-unused-function silences the JPEG-only static helpers that stb_image.h
# carries even when STBI_NO_JPEG is set.  STBI_ASSERT is redirected to a
# kernel panic so the freestanding build does not need libc assert.
stb_impl.o: third_party/stb/stb_impl.c third_party/stb/stb_image.h \
            third_party/stb/stb_api.h kernel.h
	$(CC) $(CFLAGS_UPSTREAM) -Wno-unused-function -c $< -o $@

# miniz zip library: the amalgamated 3.0.2 compiled into the kernel with the
# allocator redirected to the kernel heap and stdio/time stripped (see
# miniz_impl.c). The unzip/zip builtins in zip.c call its public API.
miniz_impl.o: third_party/miniz/miniz_impl.c third_party/miniz/miniz.h \
              third_party/miniz/miniz.c kernel.h
	$(CC) $(CFLAGS_UPSTREAM) -Ithird_party/miniz -c $< -o $@

zip.o: fs/zip.c zip.h kernel.h third_party/miniz/miniz.h
	$(CC) $(CFLAGS_KERN) -Ithird_party/miniz -c $< -o $@

# dlmalloc: Doug Lea's malloc compiled into the kernel as a private mspace
# over the fixed heap (HAVE_MORECORE/HAVE_MMAP disabled, ONLY_MSPACES so no
# global malloc/free symbols are emitted). kernel.c delegates kmalloc/kfree/
# realloc/calloc to it via the dlmalloc_* accessors in dlmalloc_impl.c.
dlmalloc_impl.o: third_party/dlmalloc/dlmalloc_impl.c third_party/dlmalloc/malloc.c kernel.h spinlock.h
	$(CC) $(CFLAGS_UPSTREAM) -Wno-unused-but-set-variable -c $< -o $@

# Desktop icon PNGs: terminal is pixel art generated from
# tools/gen_icons.py; doom/quake2/nuklear/piano/vedit/pokemon are custom art
# converted from user-supplied sources (animegirl.png wallpaper + icon PNGs in
# DESKTOP_SRC_DIR) by tools/gen_desktop_pngs.py. The two generators own
# disjoint target sets so neither ever clobbers the other's output. The
# art rule is a grouped target (&:): one generator run writes every file, so
# a parallel make never starts it once per target racing on its .tmp files.
$(PROGS_DIR)/icons/terminal.png: tools/gen_icons.py
	python3 tools/gen_icons.py $(PROGS_DIR)/icons/ terminal

# Custom desktop art: location of the user sources is overridable and
# defaults to images/; nothing assumes an absolute path.
DESKTOP_SRC_DIR = images
DESKTOP_SRCS = $(DESKTOP_SRC_DIR)/animegirl.png $(DESKTOP_SRC_DIR)/doom.png \
               $(DESKTOP_SRC_DIR)/doomedit.png \
               $(DESKTOP_SRC_DIR)/quake2.png $(DESKTOP_SRC_DIR)/piano.png \
               $(DESKTOP_SRC_DIR)/nuklear.png $(DESKTOP_SRC_DIR)/vedit.png \
               $(DESKTOP_SRC_DIR)/pokemon.png \
               $(DESKTOP_SRC_DIR)/file.png $(DESKTOP_SRC_DIR)/shell.png \
               $(DESKTOP_SRC_DIR)/paint.png $(DESKTOP_SRC_DIR)/minicraft.png \
               $(DESKTOP_SRC_DIR)/freedom.png \
               $(DESKTOP_SRC_DIR)/folder.png $(DESKTOP_SRC_DIR)/files.png \
               $(DESKTOP_SRC_DIR)/image.png $(DESKTOP_SRC_DIR)/object.png
DESKTOP_ART = $(PROGS_DIR)/icons/doom.png $(PROGS_DIR)/icons/doomedit.png \
              $(PROGS_DIR)/icons/quake2.png \
              $(PROGS_DIR)/icons/piano.png $(PROGS_DIR)/icons/nuklear.png \
              $(PROGS_DIR)/icons/vedit.png $(PROGS_DIR)/icons/pokemon.png \
              $(PROGS_DIR)/icons/file.png $(PROGS_DIR)/icons/shell.png \
              $(PROGS_DIR)/icons/paint.png $(PROGS_DIR)/icons/minicraft.png \
              $(PROGS_DIR)/icons/freedom.png \
              $(PROGS_DIR)/icons/folder.png $(PROGS_DIR)/icons/files.png \
              $(PROGS_DIR)/icons/image.png $(PROGS_DIR)/icons/settings.png $(PROGS_DIR)/icons/object.png \
              $(PROGS_DIR)/wall/wallpaper.png
$(DESKTOP_ART) &: tools/gen_desktop_pngs.py $(DESKTOP_SRCS)
	python3 tools/gen_desktop_pngs.py --src-dir $(DESKTOP_SRC_DIR) --repo .

# Explicit entry point so a first build after `make clean` never boots
# art-less: `make art && make all`. DESKTOP_ART is also a prerequisite of
# both images (ramdisk packs the 4 icons it ships, minifs packs the whole
# icons/ + wall/ dirs), so the dependency chain alone already guarantees
# fresh art; this target just makes the step visible and runnable alone.
.PHONY: art
art: $(DESKTOP_ART)

# Zip test fixtures: host-produced archives for the unzip builtin. host.zip
# proves interop with a reference writer; hostile.zip carries escaping entry
# names and must extract without writing outside the extraction root.
$(PROGS_DIR)/etc/host.zip $(PROGS_DIR)/etc/hostile.zip: tools/gen_zip_fixtures.py
	python3 tools/gen_zip_fixtures.py $(PROGS_DIR)/etc/

# FAT32 loopback fixture for the fat builtin: host-produced image proving
# interop with a reference writer (mkfs.vfat + mtools). Fixed volume ID
# and label keep it reproducible; content is one short file, one
# multi-cluster file (chain-walk proof) and one empty file (EOF path).
$(PROGS_DIR)/etc/fat.img:
	rm -f $@
	dd if=/dev/zero of=$@ bs=1M count=64 status=none
	mkfs.vfat -F 32 -i 0x12345678 -n MINIFAT $@ > /dev/null
	printf 'hello from fat32\n' > build/fat_hello.txt
	: > build/fat_empty.txt
	awk 'BEGIN{for(i=0;i<150;i++)print "fat32 note line"}' > build/fat_note.txt
	MTOOLS_SKIP_CHECK=1 mcopy -i $@ build/fat_hello.txt ::HELLO.TXT
	MTOOLS_SKIP_CHECK=1 mcopy -i $@ build/fat_empty.txt ::EMPTY.TXT
	MTOOLS_SKIP_CHECK=1 mmd -i $@ ::SUB
	MTOOLS_SKIP_CHECK=1 mcopy -i $@ build/fat_note.txt ::SUB/NOTE.TXT
	rm -f build/fat_hello.txt build/fat_empty.txt build/fat_note.txt

# ext4 loopback fixture for the ext4 builtin: host-produced image
# proving interop with the reference writer (mkfs.ext4). Fixed UUID
# and label keep it reproducible; the feature set is the minimal
# modern one the driver serves (extents, 1K blocks, no journal, no
# htree, no 64bit, no checksums). Content mirrors the FAT fixture:
# one short file, one multi-block file (extent proof) and one empty
# file (EOF path), plus a subdirectory.
$(PROGS_DIR)/etc/ext4.img:
	rm -rf build/ext4stage
	mkdir -p build/ext4stage/sub
	printf 'hello from ext4\n' > build/ext4stage/hello.txt
	: > build/ext4stage/empty.txt
	awk 'BEGIN{for(i=0;i<150;i++)print "ext4 note line"}' > build/ext4stage/note.txt
	cp build/ext4stage/note.txt build/ext4stage/sub/note.txt
	mkfs.ext4 -q -F -b 1024 -U 12345678-1234-1234-1234-123456789abc -L MINIEXT -O ^has_journal,^dir_index,^64bit,^metadata_csum,^metadata_csum_seed -d build/ext4stage $@ 32M
	rm -rf build/ext4stage

# sched.o reserves the callee-saved registers (ADR-0014): the voluntary
# switch saves schedule()'s live registers, not its caller's, so a
# thread resumed in its caller must still find its own rbx/r12-r15.
# With these fixed the compiler cannot use them inside schedule(), and
# the caller's set survives every voluntary switch by construction.
# Removing a flag reopens the lost-waitpid-pid hang; check_abi_numbers
# does not cover it, the thdemo/fptest BDD scenarios do.
sched.o: kernel/sched.c pledge.h exec_image.h procfs.h settings.h sched.h ksignal.h kernel.h $(BOOTDEFS) arch/x86/hal_io.h drivers/mouse.h tick.h vga_fb.h sb16.h pcm2.h pcspk.h futex.h percpu_rq.h rcu.h proc_sec.h tlb.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -ffixed-rbx -ffixed-r12 -ffixed-r13 -ffixed-r14 -ffixed-r15 -c $< -o $@

tick.o: kernel/tick.c tick.h drivers/xhci.h drivers/usbhid.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

ui_font.o: kernel/ui_font.c ui_font.h vga_fb.h kernel.h wm_chrome.h $(PROGS_DIR)/utf8.h
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

bochs_vbe.o: arch/x86/bochs_vbe.c drivers/bochs_vbe.h arch/x86/hal_io.h
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

settings.o: kernel/settings.c net/net_config.h rtc.h sched.h settings.h settings_model.h kernel.h vga_fb.h minifs.h wm_layout.h pcspk.h drivers/kbd.h
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

startmenu.o: kernel/startmenu.c startmenu.h startmenu_model.h ui_font.h vga_fb.h kernel.h
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

vga_fb.o: kernel/vga_fb.c settings.h settings_model.h ui_font.h startmenu.h vga_fb.h kernel.h rtc.h pcspk.h desktop_shortcuts.h \
           third_party/stb/stb_api.h wm_geom.h wm_events.h wm_window.h wm_render.h wm_tiling.h wm_focus.h wm_notify.h wm_chrome.h wm_blur.h wm_dock.h avatar_data.h vga_fx.h wm_jelly.h kernel/vga_cursor.h $(PROGS_DIR)/minios_abi.h $(PROGS_DIR)/utf8.h $(PROGS_DIR)/font_ext.h
# NOTE: -Os, same pattern as shell.o (measured -6.2 KB vs -O1). Revalidate
# with test_gui_wm.py + test_gui_fashion.py (pixel proof) after any change.
	$(CC) $(CFLAGS_KERN) -Os -c $< -o $@

vga_fx.o: kernel/vga_fx.c vga_fb.h vga_fx.h kernel.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

pcspk.o: drivers/pcspk.c pcspk.h driver.h kernel.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

sb16.o: drivers/sb16.c sb16.h pcm2.h kernel.h driver.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

pcm2.o: drivers/pcm2.c pcm2.h pcm_ring.h sb16.h kernel.h sched.h spinlock.h $(BOOTDEFS)
	$(CC) $(CFLAGS_KERN) -c $< -o $@

rtc.o: drivers/rtc.c rtc.h kernel.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

isr_stubs.o: arch/x86/isr_stubs.S
	$(CC) -c -m64 $< -o $@

ctx_sw.o: arch/x86/ctx_sw.S headers/sched.h
	$(CC) -c -m64 $< -o $@

# TLB shootdown (docs/spec/smp-sched.md): the NMI receiver and the issuer.
tlb_nmi.o: arch/x86/tlb_nmi.S
	$(CC) -c -m64 $< -o $@

tlb.o: kernel/mm/tlb.c tlb.h kernel.h sched.h smp.h spinlock.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

# SYSCALL trampoline (was inline asm in kernel.c): dedicated assembly so
# it gets .cfi unwind info and no optimizer interaction. Needs -Iheaders
# for syscall_asm.h, the numeric contract it shares with kernel.c.
syscall_entry.o: arch/x86/syscall_entry.S headers/syscall_asm.h
	$(CC) -c -m64 -Iheaders $< -o $@

# ── SMP AP bootstrap stub ───────────────────────────────────────────────
# A flat binary the BSP copies to AP_STUB_ADDR (0x6000) and wakes every AP
# with.  Placed at its real-mode address by ap_entry.ld, then extracted with
# objcopy and embedded as a C array plus the runtime patch offset.
ap_stub.bin: arch/x86/ap_entry.S arch/x86/ap_entry.ld $(BOOTDEFS)
	$(CC) -c -m64 -Iheaders/arch/x86/boot arch/x86/ap_entry.S -o ap_entry.o
	$(LD) -m elf_x86_64 -T arch/x86/ap_entry.ld ap_entry.o -o ap_entry.elf
	$(OBJCOPY) -O binary ap_entry.elf ap_stub.bin

headers/ap_stub.h: ap_stub.bin
	@echo "/* generated from ap_stub.bin - do not edit */" > $@
	@echo "static const unsigned char ap_stub_blob[] = {" >> $@
	@xxd -i ap_stub.bin | awk '/^  0x/{print "    "$$0}' >> $@
	@echo "};" >> $@
	@echo "static const unsigned int ap_stub_len = $$(stat -c%s ap_stub.bin);" >> $@
	@echo "static const unsigned long ap_patch_off = $$(( 0x$$(nm ap_entry.elf | awk '/ap_patch_slot/{print $$1}') - 0x6000 ));" >> $@

smp.o: smp.c smp.h acpi_hw.h acpi.h kernel.h arch/x86/boot/bootdefs.h headers/ap_stub.h arch/x86/cpu_setup.h spinlock.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

sync.o: kernel/sync.c sync.h sched.h spinlock.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

cred.o: kernel/cred.c cred.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

perm.o: kernel/perm.c perm.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

futex.o: kernel/futex.c futex.h sync.h sched.h spinlock.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

seccomp_bpf.o: kernel/seccomp_bpf.c seccomp_bpf.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

pledge.o: kernel/pledge.c pledge.h pledge_calls.h kernel.h sched.h sanitize.h syscalls_proc.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

proc_sec.o: kernel/proc_sec.c proc_sec.h pledge.h seccomp_bpf.h kernel.h sched.h sanitize.h syscalls_proc.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

signal.o: kernel/signal.c ksignal.h kernel.h sched.h sanitize.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

percpu_rq.o: kernel/percpu_rq.c percpu_rq.h sched.h spinlock.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

batch.o: kernel/batch.c batch.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

rcu.o: kernel/rcu.c rcu.h sched.h spinlock.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

abi.o: kernel/abi.c abi.h kernel.h progs/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

acpi.o: kernel/acpi.c acpi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

acpi_hw.o: kernel/acpi_hw.c acpi.h acpi_hw.h kernel.h arch/x86/boot/bootdefs.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

minifetch.o: kernel/minifetch.c minifetch.h kernel.h net.h minifs.h sched.h stb_api.h vga_fb.h rtc.h $(PROGS_DIR)/minios_abi.h
	$(CC) $(CFLAGS_KERN) -c $< -o $@

kernel.elf: kernel.o cred.o perm.o console.o console_in.o tty.o pty.o serial.o string.o loader.o ldso_parse.o vma.o mm.o scrollback.o paging.o cow.o tlb.o tlb_nmi.o swap.o ramdisk.o time.o kbd.o mouse.o printf.o klog.o exec.o exec_image.o syscalls.o syscalls_desktop.o select.o kfd_io.o spawn.o syscalls_proc.o shell.o editor.o vfs.o kfile.o procfs.o redirect.o panic.o clip.o symtab.o net.o net_config.o rtl8139.o virtio_net.o intel_nic.o pcache.o $(KERN_TLS_OBJS) ramdisk_data.o ide.o virtio_blk.o nvme.o ahci.o xhci.o usbhid.o usbblk.o block.o driver.o minifs.o fat32.o fsimg.o ext4.o lz4_kernel.o sched.o tick.o isr_stubs.o ctx_sw.o syscall_entry.o vga_fb.o ui_font.o startmenu.o settings.o bochs_vbe.o vga_fx.o vga_cursor.o pcspk.o sb16.o pcm2.o rtc.o xxhash.o stb_impl.o miniz_impl.o zip.o dlmalloc_impl.o smp.o sync.o futex.o seccomp_bpf.o pledge.o proc_sec.o signal.o percpu_rq.o batch.o rcu.o abi.o minifetch.o ed25519.o acpi.o acpi_hw.o kernel.ld
	$(LD) -m elf_x86_64 -T kernel.ld kernel.o cred.o perm.o console.o console_in.o tty.o pty.o serial.o string.o loader.o ldso_parse.o vma.o mm.o scrollback.o paging.o cow.o tlb.o tlb_nmi.o swap.o ramdisk.o time.o kbd.o mouse.o printf.o klog.o exec.o exec_image.o syscalls.o syscalls_desktop.o select.o kfd_io.o spawn.o syscalls_proc.o shell.o editor.o vfs.o kfile.o procfs.o redirect.o panic.o clip.o symtab.o net.o net_config.o rtl8139.o virtio_net.o intel_nic.o pcache.o $(KERN_TLS_OBJS) \
	      ramdisk_data.o ide.o virtio_blk.o nvme.o ahci.o xhci.o usbhid.o usbblk.o block.o driver.o minifs.o fat32.o fsimg.o ext4.o lz4_kernel.o \
	      sched.o tick.o isr_stubs.o ctx_sw.o syscall_entry.o vga_fb.o ui_font.o startmenu.o settings.o bochs_vbe.o vga_fx.o vga_cursor.o pcspk.o sb16.o pcm2.o rtc.o xxhash.o \
	      stb_impl.o miniz_impl.o zip.o dlmalloc_impl.o smp.o sync.o futex.o seccomp_bpf.o pledge.o proc_sec.o signal.o percpu_rq.o batch.o rcu.o abi.o minifetch.o ed25519.o acpi.o acpi_hw.o -o $@

kernel.bin: kernel.elf | check-size
	$(OBJCOPY) -O binary $< $@

# ── Image budget gate (fail closed at build time, not as a black
# screen at boot) ─────────────────────────────────────────────────
# The kernel image (code + data + embedded ramdisk + .bss) must end
# below USER_LOAD_BASE: mm_setup_protections refuses the whole user
# window setup otherwise (no framebuffer mapping, no user page
# tables). The limit comes from progs/minios_abi.h, the same header
# the kernel derives its layout from, so the two cannot disagree.
KERNEL_END_MAX = $(shell sed -n 's/^#define[ \t]*MINIOS_USER_LOAD_BASE[ \t]*0[xX]\([0-9a-fA-F]*\).*/0x\1/p' $(PROGS_DIR)/minios_abi.h)

# Linker-mirror proof: _user_win_lo/hi in kernel.ld must equal the ABI
# header (ring-3 source of truth). The linker ASSERT already fences the
# image; this gate fences the mirrors themselves, so editing the window
# in one file without the other fails here, never at boot.
LD_MIRROR_LO = $(shell sed -n 's/^_MINIOS_USER_BASE *= *0[xX]\([0-9a-fA-F]*\).*/0x\1/p' kernel.ld)
LD_MIRROR_HI = $(shell sed -n 's/^_MINIOS_USER_END *= *0[xX]\([0-9a-fA-F]*\).*/0x\1/p' kernel.ld)
ABI_WIN_LO = $(shell sed -n 's/^#define[ \t]*MINIOS_USER_LOAD_BASE[ \t]*0[xX]\([0-9a-fA-F]*\).*/0x\1/p' $(PROGS_DIR)/minios_abi.h)
ABI_WIN_HI = $(shell sed -n 's/^#define[ \t]*MINIOS_USER_LOAD_END[ \t]*0[xX]\([0-9a-fA-F]*\).*/0x\1/p' $(PROGS_DIR)/minios_abi.h)

.PHONY: check-size
check-size: kernel.elf
	@if [ -z "$(LD_MIRROR_LO)" ] || [ $$(($(LD_MIRROR_LO))) -ne $$(($(ABI_WIN_LO))) ]; then \
	    printf 'error: kernel.ld _MINIOS_USER_BASE (%s) != minios_abi.h MINIOS_USER_LOAD_BASE (%s)\n' "$(LD_MIRROR_LO)" "$(ABI_WIN_LO)" >&2; \
	    exit 1; \
	fi; \
	if [ -z "$(LD_MIRROR_HI)" ] || [ $$(($(LD_MIRROR_HI))) -ne $$(($(ABI_WIN_HI))) ]; then \
	    printf 'error: kernel.ld _MINIOS_USER_END (%s) != minios_abi.h MINIOS_USER_LOAD_END (%s)\n' "$(LD_MIRROR_HI)" "$(ABI_WIN_HI)" >&2; \
	    exit 1; \
	fi; \
	end=0x$$(nm kernel.elf | awk '$$3 == "_kernel_end" {print $$1}'); \
	max=$$(($(KERNEL_END_MAX))); \
	end=$$((end)); \
	if [ $$end -gt $$max ]; then \
	    printf 'error: kernel image ends at 0x%x, over budget 0x%x (USER_LOAD_BASE)\n' $$end $$max >&2; \
	    printf 'see the memory-layout hazard contract: shrink the image or grow the layout\n' >&2; \
	    exit 1; \
	fi; \
	printf 'image budget ok: end 0x%x < 0x%x (%d bytes spare)\n' $$end $$max $$((max - end))

# ── Disk image ────────────────────────────────────────────────────
# MiniFS image: 512 MB filesystem appended after the kernel, contains DOOM,
# Quake 2 (pak0 alone is 184 MB) and the Pokemon Crystal port (88 MB ELF).
# FreeDom readiness growth: 768 MB to host browser assets and fonts.
# Disk-only change: user and kernel memory addresses derive from
# progs/minios_abi.h and never move with this number.
MINIFS_BLOCKS ?= 196608

# Persistent guest data: everything the user saves at runtime lives under
# saves/ on MiniFS (Pokemon battery .sav/.rtc and .state savestates).
# Regenerating the images must not wipe it: minifs_saves.py extracts the
# live saves/ out of the previous os.img into a staging dir that mkfs
# packs back in. Both rules below preserve saves the same way, because a
# kernel-only rebuild re-embeds minifs.bin and would otherwise clobber the
# live partition with the stale build artifact.
SAVES_STAGE = .minifs-saves-stage

# MiniFS content list lives in this Makefile too, so editing it must
# invalidate the filesystem image exactly like ramdisk.bin.
# The stamp also covers the ramdisk payload: its user ELFs (cp, mtop)
# execute under the same gate, and ramdisk.bin is ordered after the
# stamp so it embeds the signed bytes, never stale unsigned ones.
$(SIGNED_STAMP): $(MINIFS_FILES) $(PROGS) tools/sign_elf.py | $(TOOLS_DIR)
	python3 tools/sign_elf.py $(MINIFS_FILES) $(PROGS)
	python3 tools/sign_elf.py --check $(MINIFS_FILES) $(PROGS)
	touch $@
minifs.bin: $(MINIGCC_BIN) $(LD_TOOL) $(SIGNED_STAMP) $(MINIFS_FILES) $(DESKTOP_ART) $(if $(Q2G_AVAILABLE),$(PROGS_DIR)/baseq2/pak1.pak) tools/mkfs.minifs.py tools/minifs_fsck.py Makefile tools/minifs_saves.py
	@STAGE="$(SAVES_STAGE)"; \
	rm -rf "$$STAGE"; \
	python3 tools/minifs_saves.py backup os.img "$$STAGE"; \
	if [ ! -d "$$STAGE/saves" ] && [ -d saves-backup/saves ]; then \
	  mkdir -p "$$STAGE"; cp -r saves-backup/saves "$$STAGE/saves"; \
	  echo "minifs_saves: reseeded from saves-backup/"; \
	fi; \
	EXTRA=""; \
	if [ -d "$$STAGE/saves" ]; then EXTRA="$$STAGE/saves"; fi; \
	python3 tools/mkfs.minifs.py $@ $(MINIFS_BLOCKS) $(MINIFS_FILES) $$EXTRA \
	  && python3 tools/minifs_fsck.py $@ \
	  || { rm -rf "$$STAGE"; rm -f $@; echo "minifs.bin: mkfs or fsck failed"; exit 1; }; \
	rm -rf "$$STAGE"

# UEFI system partition: the loader and the same kernel the BIOS path reads.
# mformat writes a fresh filesystem over any earlier one.
esp.img: BOOTX64.EFI BOOTIA32.EFI kernel.bin
	truncate -s $$(( $(ESP_SECTORS) * $(SECTOR_BYTES) )) $@
	MTOOLS_SKIP_CHECK=1 mformat -i $@ -v MINIOSBOOT ::
	MTOOLS_SKIP_CHECK=1 mmd -i $@ ::/EFI ::/EFI/BOOT
	MTOOLS_SKIP_CHECK=1 mcopy -i $@ BOOTX64.EFI BOOTIA32.EFI ::/EFI/BOOT/
	MTOOLS_SKIP_CHECK=1 mcopy -i $@ kernel.bin ::/kernel.bin

os.img: stage1.bin stage2.bin kernel.bin minifs.bin esp.img tools/mbr_table.py $(PROGS_DIR)/etc/fat.img $(PROGS_DIR)/etc/ext4.img
	@STAGE="$(SAVES_STAGE)"; \
	rm -rf "$$STAGE"; \
	if [ -f os.img ]; then python3 tools/minifs_saves.py backup os.img "$$STAGE"; fi; \
	if [ ! -d "$$STAGE/saves" ] && [ -d saves-backup/saves ]; then \
	  mkdir -p "$$STAGE"; cp -r saves-backup/saves "$$STAGE/saves"; \
	  echo "minifs_saves: reseeded from saves-backup/"; \
	fi; \
	if [ -d "$$STAGE/saves" ]; then \
	  python3 tools/mkfs.minifs.py minifs.bin $(MINIFS_BLOCKS) $(MINIFS_FILES) "$$STAGE/saves"; \
	fi; \
	rm -rf "$$STAGE"
	@ksec=$$(( ($$(stat -c%s kernel.bin) + $(SECTOR_BYTES) - 1) / $(SECTOR_BYTES) )); \
	 total=$$(( $(KERNEL_LBA) + ksec )); \
	 img=$$(( (total + $(DISK_ALIGN_SECTORS) - 1) / $(DISK_ALIGN_SECTORS) * $(DISK_ALIGN_SECTORS) )); \
	 fsec=$$(( ($$(stat -c%s minifs.bin) + $(SECTOR_BYTES) - 1) / $(SECTOR_BYTES) )); \
	 swap=131072; \
	 fatsec=$$(( ($$(stat -c%s $(PROGS_DIR)/etc/fat.img) + $(SECTOR_BYTES) - 1) / $(SECTOR_BYTES) )); \
	 extsec=$$(( ($$(stat -c%s $(PROGS_DIR)/etc/ext4.img) + $(SECTOR_BYTES) - 1) / $(SECTOR_BYTES) )); \
	 esp=$$(( (img + fsec + swap + fatsec + extsec + $(DISK_ALIGN_SECTORS) - 1) / $(DISK_ALIGN_SECTORS) * $(DISK_ALIGN_SECTORS) )); \
	 final=$$(( esp + $(ESP_SECTORS) )); \
	 : > $@; truncate -s $$(( final * $(SECTOR_BYTES) )) $@; \
	 dd if=stage1.bin of=$@ conv=notrunc status=none; \
	 dd if=stage2.bin of=$@ bs=$(SECTOR_BYTES) seek=$(STAGE2_LBA) conv=notrunc status=none; \
	 dd if=kernel.bin of=$@ bs=$(SECTOR_BYTES) seek=$(KERNEL_LBA) conv=notrunc status=none; \
	 dd if=minifs.bin of=$@ bs=$(SECTOR_BYTES) seek=$$img conv=notrunc,sparse status=none; \
	 dd if=$(PROGS_DIR)/etc/fat.img of=$@ bs=$(SECTOR_BYTES) seek=$$(( img + fsec + swap )) conv=notrunc status=none; \
	 dd if=$(PROGS_DIR)/etc/ext4.img of=$@ bs=$(SECTOR_BYTES) seek=$$(( img + fsec + swap + fatsec )) conv=notrunc status=none; \
	 dd if=esp.img of=$@ bs=$(SECTOR_BYTES) seek=$$esp conv=notrunc,sparse status=none; \
	 python3 tools/mbr_table.py $@ 7f:$$img:$$fsec:boot 82:$$(( img + fsec )):$$swap \
	   83:$$(( img + fsec + swap + fatsec )):$$extsec ef:$$esp:$(ESP_SECTORS) || exit 1; \
	 echo "=== os.img built ==="; \
	 echo "stage1:  $$(stat -c%s stage1.bin) bytes at LBA 0"; \
	 echo "stage2:  $$(stat -c%s stage2.bin) bytes at LBA $(STAGE2_LBA)"; \
	 echo "kernel:  $$(stat -c%s kernel.bin) bytes ($$ksec sectors) at LBA $(KERNEL_LBA)"; \
	 echo "minifs:  $$(stat -c%s minifs.bin) bytes ($$fsec sectors) at LBA $$img"; \
	 echo "swap:    $$swap sectors (64 MB) before the fat tail"; \
	 echo "fat:     $$fatsec sectors at LBA $$(( img + fsec + swap )) (superfloppy, no MBR entry)"; \
	 echo "ext4:    $$extsec sectors at LBA $$(( img + fsec + swap + fatsec )) (superfloppy, no MBR entry)"; \
	 echo "image:   $$final sectors"

# ── USB bootable image (MBR partition table + boot chain) ───────────
# os.img already carries a partition table (tools/mbr_table.py) and a
# UEFI system partition; this name is kept for the USB workflow.  Tools like Rufus write
# this image to USB in DD mode and the BIOS boots it via INT 13h LBA.
os.usb.img: os.img
	cp --reflink=auto $< $@

# ── ISO image (distribution + USB bootable via DD) ──────────────────
# The kernel reads the ramdisk from absolute LBAs (LBA 2048+), which
# is incompatible with ISO9660 disc layout, so there is no El Torito
# CD boot and no UEFI loader: this file is the raw MBR disk image
# (built from os.usb.img) renamed for distribution.  Write it in DD
# mode (dd, Rufus DD, Balena) and the BIOS boots it via INT 13h LBA,
# identical to os.img itself.  Do NOT attach it as a VirtualBox
# optical drive (a CD device expects ISO9660): use `make vdi` and
# attach the VDI as a hard disk instead.
os.iso: os.usb.img
	cp $< $@
	@echo "=== os.iso built (raw disk image for USB, NOT El Torito) ==="; \
	 echo "Write to USB:  make usb USB=/dev/sdX  (or Rufus in DD mode)"; \
	 echo "VirtualBox:    make vdi, attach os.vdi as hard disk (not CD)"; \
	 echo "Boot in QEMU:  make run-iso"

# Boot in QEMU (IDE drive, same as real hardware USB boot)
run-iso: os.usb.img
	$(QEMU) -drive file=$<,format=raw,if=ide $(QEMU_MEM) $(QEMU_NIC) $(QEMU_ACCEL) $(QEMU_AUDIO)

# Boot the partitioned image in QEMU over USB-HDD emulation
run-usb: os.usb.img
	$(QEMU) -drive file=$<,format=raw,if=none,id=usb0 -usb -device usb-storage,drive=usb0 $(QEMU_MEM) $(QEMU_NIC) $(QEMU_ACCEL) $(QEMU_AUDIO)

# Test FAT32 pendrive image (64 MB, MBR + one FAT32 partition at LBA 2048
# with HELLO.TXT and README.TXT). Rootless: the FAT is formatted in a
# sidecar file and copied to its partition offset with dd.
pendrive.img:
	rm -f $@ $@.part
	dd if=/dev/zero of=$@ bs=1M count=64 status=none
	printf 'label: dos\nstart=2048, type=c\n' | sfdisk $@ > /dev/null
	dd if=/dev/zero of=$@.part bs=512 count=129024 status=none
	mkfs.vfat -F 32 -n MINIOSUSB $@.part > /dev/null
	printf 'hello from USB\r\n' | mcopy -i $@.part - ::/HELLO.TXT
	printf 'MiniOS USB stick\r\n' | mcopy -i $@.part - ::/README.TXT
	dd if=$@.part of=$@ bs=512 seek=2048 conv=notrunc status=none
	rm -f $@.part

# Forma 1: pendrive falso. El sistema arranca de IDE y el pendrive FAT32
# cuelga del xHCI; dentro de MiniOS se lee con `fat ls hd0`.
# (El disco USB pasa a ser el backend: minifs de IDE queda en sombra.)
run-usb-fake: os.img pendrive.img
	$(QEMU) -drive file=os.img,format=raw,if=ide $(QEMU_MEM) $(QEMU_NIC) $(QEMU_ACCEL) \
		-device nec-usb-xhci -device usb-kbd \
		-drive file=pendrive.img,format=raw,if=none,id=stick0 -device usb-storage,drive=stick0 \
		-display none -serial stdio -no-reboot

# Forma 2: pendrive fisico por passthrough. BUS y ADDR salen de `lsusb`
# (necesita permisos sobre el USB, tipicamente sudo o grupo plugdev).
run-usb-host: os.img
	@if [ -z "$(BUS)" -o -z "$(ADDR)" ]; then echo "uso: make run-usb-host BUS=2 ADDR=5  # (ver con lsusb)"; exit 1; fi
	$(QEMU) -drive file=os.img,format=raw,if=ide $(QEMU_MEM) $(QEMU_NIC) $(QEMU_ACCEL) \
		-device nec-usb-xhci -device usb-kbd \
		-device usb-host,hostbus=$(BUS),hostaddr=$(ADDR) \
		-display none -serial stdio -no-reboot

# Forma 3: arrancar desde USB. os.usb.img es el disco del sistema por xHCI
# (sin IDE): backend=usb con minifs propio. Para hardware real y
# VirtualBox (arranque USB-HDD); el SeaBIOS de QEMU no arranca de xHCI,
# asi que en QEMU esta forma no llega al kernel.
run-usb-boot: os.usb.img
	$(QEMU) -drive file=$<,format=raw,if=none,id=usb0 -device nec-usb-xhci -device usb-storage,drive=usb0 \
		$(QEMU_MEM) $(QEMU_NIC) $(QEMU_ACCEL) -display none -serial stdio -no-reboot

# List candidate target devices for `make usb`.  The image must be
# written in DD mode (raw LBA layout); ISO-mode writers and Ventoy
# cannot boot it because there is no ISO9660/El Torito on it.
usb-list:
	@echo "=== candidate devices (check SIZE + MODEL, unplug/replug to identify) ==="; \
	 lsblk -d -o NAME,SIZE,MODEL,TRAN,RM,HOTPLUG | grep -v 'loop\|sr0'; \
	 echo ""; \
	 echo "Use as:  make usb USB=/dev/sdX   (whole disk, never a partition like sdX1)"

# Write the bootable image to a USB pendrive (DD mode, same bytes QEMU boots).
# Usage:  make usb USB=/dev/sdX   (preferred, non-interactive)
#         make usb                (lists devices and asks)
# Safety: refuses non-block devices, mounted system disks and targets
# smaller than the image; always asks for YES before writing.
USB ?=
usb: os.usb.img
	@if [ -n "$(USB)" ]; then dev="$(USB)"; \
	 else echo "=== USB writer (this DESTROYS all data on the target) ==="; \
	   lsblk -d -o NAME,SIZE,MODEL,TRAN,RM | grep -v 'loop\|sr0'; echo ""; \
	   read -p "Enter USB device (e.g. /dev/sdb): " dev; fi; \
	 case "$$dev" in /dev/*) ;; *) dev="/dev/$$dev";; esac; \
	 if [ ! -b "$$dev" ]; then echo "Error: $$dev is not a block device"; exit 1; fi; \
	 if findmnt -no SOURCE / | grep -q "^$$dev"; then \
	   echo "Error: $$dev holds the running root filesystem, refusing"; exit 1; fi; \
	 if findmnt -no SOURCE /home 2>/dev/null | grep -q "^$$dev"; then \
	   echo "Error: $$dev holds /home, refusing"; exit 1; fi; \
	 need=$$(stat -c%s os.usb.img); \
	 have=$$(lsblk -dbno SIZE "$$dev"); \
	 if [ "$$have" -lt "$$need" ]; then \
	   echo "Error: $$dev ($$have bytes) is smaller than os.usb.img ($$need bytes)"; exit 1; fi; \
	 echo "About to write os.usb.img ($$need bytes) to $$dev ($$have bytes)."; \
	 echo "ALL DATA on $$dev will be DESTROYED."; \
	 read -p "Type YES to continue: " ok; \
	 if [ "$$ok" != "YES" ]; then echo "Aborted."; exit 1; fi; \
	 sudo dd if=os.usb.img of="$$dev" bs=4M status=progress conv=fsync; \
	 sync; \
	 echo "=== written to $$dev ==="; \
	 echo "Boot on hardware: enable Legacy/CSM boot, disable Secure Boot,"; \
	 echo "  select the USB stick as boot device (USB-HDD). No UEFI entry exists."; \
	 echo "Rufus alternative: select os.iso in DD mode (NOT ISO mode)."

# VirtualBox disk for the "os.iso does not boot" case: the image is a raw
# MBR hard disk, so it must be attached as a hard disk (IDE/SATA), never
# as an optical CD/DVD drive.  Converts without reprogramming anything.
vdi: os.usb.img
	VBoxManage closemedium disk "$(abspath os.vdi)" --delete 2>/dev/null || true; \
	rm -f os.vdi; \
	VBoxManage convertfromraw $< os.vdi --format VDI
	@echo "=== os.vdi built ==="; \
	 echo "VirtualBox: create VM (Linux 64-bit, 1G RAM), attach os.vdi as"; \
	 echo "  hard disk on IDE/SATA, boot. Do NOT mount os.iso as optical."

# ── VirtualBox boot (mirrors `run`, no kernel/boot changes) ──────────
# `make vb` boots the same image QEMU boots, converted to VDI and attached
# as an IDE hard disk, then starts the VM.  Nothing in the boot path, the
# kernel or os.img is touched, so QEMU keeps booting exactly as before.
# Mapping to the QEMU flags in `run`: 1G RAM, 2 CPUs (-smp 2), IDE disk
# (primary master PIO, which drivers/ide.c speaks), SB16 audio (0x220/IRQ5/
# DMA1, which drivers/sb16.c speaks) and VBoxVGA (VESA VBE, which stage2
# probes).  Known gap, stated up front: VirtualBox 7 dropped the rtl8139
# NIC type, so the guest NIC is the default NAT device, drivers/rtl8139.c
# reports the NIC absent (fail closed) and networking is unavailable under
# VirtualBox.  Everything else (console, MiniFS, audio, graphics) is
# unchanged.  Usage: `make vb` (GUI, like `run`), `make vb VB_TYPE=headless`
# for a headless start.  Override the VM name with `make vb VB_VM=myvm`.
VB_VM   ?= miniOS
VB_VDI  ?= os.vdi
VB_CPUS ?= 2
VB_RAM  ?= 1024
VB_VRAM ?= 16
VB_TYPE ?= gui
vb: os.usb.img
	@command -v VBoxManage >/dev/null 2>&1 || { echo "Error: VBoxManage not found, install VirtualBox"; exit 1; }; \
	if VBoxManage showvminfo "$(VB_VM)" 2>/dev/null | grep -q 'State:.*running'; then \
	  echo "=== $(VB_VM) already running (power it off to boot a fresh image) ==="; \
	  exit 0; \
	fi; \
	VBoxManage storageattach "$(VB_VM)" --storagectl IDE --port 0 --device 0 \
	  --type hdd --medium none 2>/dev/null || true; \
	VBoxManage closemedium disk "$(abspath $(VB_VDI))" --delete 2>/dev/null || true; \
	rm -f "$(VB_VDI)"; \
	VBoxManage convertfromraw os.usb.img "$(VB_VDI)" --format VDI || exit 1; \
	if ! VBoxManage showvminfo "$(VB_VM)" >/dev/null 2>&1; then \
	  VBoxManage createvm --name "$(VB_VM)" --ostype Linux_64 --register || exit 1; \
	fi; \
	VBoxManage modifyvm "$(VB_VM)" --memory $(VB_RAM) --cpus $(VB_CPUS) --vram $(VB_VRAM) \
	  --acpi on --ioapic on --pae on --chipset piix3 \
	  --boot1 disk --boot2 none --boot3 none --boot4 none \
	  --nic1 nat --audio-enabled on --audio-controller sb16 --audio-codec sb16 \
	  --mouse ps2 --keyboard ps2 \
	  --graphicscontroller vboxvga || exit 1; \
	if ! VBoxManage showvminfo "$(VB_VM)" --machinereadable 2>/dev/null | grep -qi '^storagecontrollername.*="IDE"'; then \
	  VBoxManage storagectl "$(VB_VM)" --name IDE --add ide --controller PIIX4 || { \
	    VBoxManage showvminfo "$(VB_VM)" --machinereadable 2>/dev/null | grep -qi '^storagecontrollername.*="IDE"' || exit 1; \
	  }; \
	fi; \
	VBoxManage storageattach "$(VB_VM)" --storagectl IDE --port 0 --device 0 \
	  --type hdd --medium "$(abspath $(VB_VDI))" || exit 1; \
	VBoxManage startvm "$(VB_VM)" --type $(VB_TYPE)

run: os.img
	$(QEMU) $(QEMU_DRIVE) $(QEMU_MEM) $(QEMU_NIC) $(QEMU_ACCEL) $(QEMU_AUDIO)

# Run with KVM acceleration. (Cannot use QEMU_ACCEL=-accel kvm on the command
# line: the space splits the value.) Useful to compare KVM vs TCG.
run-kvm: os.img
	$(QEMU) $(QEMU_DRIVE) $(QEMU_MEM) $(QEMU_NIC) -accel kvm $(QEMU_AUDIO)

# Headless run over the serial console. QEMU's GUI mode renders the VESA
# framebuffer to the host by software, which is slow even under KVM (a ring-3
# GUI app that repaints a whole window each frame appears laggy for that
# reason alone). -display none -serial stdio drops the GUI window and gives a
# fast, interactive console; the SB16 audio backend is kept so tone/sbtone
# can still be heard on the host.
run-headless: os.img
	$(QEMU) $(QEMU_DRIVE) $(QEMU_MEM) $(QEMU_NIC) $(QEMU_ACCEL) \
		-display none -serial stdio $(QEMU_AUDIO)

debug: os.img
	$(QEMU) $(QEMU_DRIVE) $(QEMU_MEM) $(QEMU_NIC) $(QEMU_ACCEL) -monitor stdio -no-reboot

# Boot paused under the gdb stub. Attach with:
#   gdb -ex 'target remote :1234' -ex 'add-symbol-file kernel.elf 0x100000'
gdb: os.img
	$(QEMU) $(QEMU_DRIVE) $(QEMU_MEM) $(QEMU_NIC) -display none -serial stdio -s -S

serial: os.img
	$(QEMU) $(QEMU_DRIVE) $(QEMU_MEM) $(QEMU_NIC) -display none -serial stdio

test: os.img
	./tools/test_bdd.sh

# clean snapshots the guest saves first: the images are the only other
# copy of saves/, so deleting them without a backup would wipe them.
# saves-backup is a no-op (exit 0) when os.img is missing or carries no
# saves/, and saves-backup/ feeds the automatic reseed in the
# minifs.bin/os.img rules, so a clean + rebuild loses nothing.
clean: saves-backup
	rm -rf $(TOOLS_DIR)
	rm -f *.o *.elf *.bin *.img os.iso os.vdi ramdisk_data.c ramdisk.bin
	rm -f .kaslrflag .kaslrflag-* .mutate-state Makefile.bak
	rm -f *.log qemu.log qemu_trace.log qemu_trace2.log test_bdd.log
	rm -f $(OBJ_DIR)/*.o
	rm -f $(BIN_DIR)/lxhello.elf $(BIN_DIR)/lxpair.elf $(BIN_DIR)/lxpty.elf $(BIN_DIR)/lxsys $(BIN_DIR)/ldhello.elf \
	      $(BIN_DIR)/w1.elf $(BIN_DIR)/fib.elf $(BIN_DIR)/minigcc.elf \
	      $(BIN_DIR)/cpl.elf $(BIN_DIR)/kmem.elf $(BIN_DIR)/nx.elf $(BIN_DIR)/mprot.elf $(BIN_DIR)/pcmap.elf $(BIN_DIR)/scfuzz.elf $(BIN_DIR)/forktest.elf $(BIN_DIR)/sigtest.elf $(BIN_DIR)/idtest.elf $(BIN_DIR)/pgrptest.elf \
	      $(BIN_DIR)/mvrn.elf $(BIN_DIR)/execho.elf $(BIN_DIR)/aslr.elf $(BIN_DIR)/burn.elf $(BIN_DIR)/execthr.elf $(BIN_DIR)/mtop.elf \
	      $(BIN_DIR)/cp $(BIN_DIR)/mtop $(BIN_DIR)/freedom $(BIN_DIR)/freedom3 $(BIN_DIR)/freedom-mini \
	      $(BIN_DIR)/vedit.elf $(BIN_DIR)/vedit \
	      $(BIN_DIR)/lzss $(BIN_DIR)/unlzss \
	      $(BIN_DIR)/lz4 $(BIN_DIR)/unlz4 \
	      $(BIN_DIR)/json \
	      $(BIN_DIR)/aes $(BIN_DIR)/unaes \
	      $(BIN_DIR)/micropython.elf $(BIN_DIR)/micropython \
	      $(BIN_DIR)/lua.elf $(BIN_DIR)/lua \
	      $(BIN_DIR)/lisp.elf $(BIN_DIR)/lisp \
	      $(BIN_DIR)/nuklear.elf $(BIN_DIR)/nuklear \
	      $(BIN_DIR)/quake2generic.elf \
	      $(BIN_DIR)/doomgeneric.elf \
	      $(BIN_DIR)/doomedit.elf $(BIN_DIR)/doomedit \
	      $(BIN_DIR)/bx3dedit.elf $(BIN_DIR)/bx3dedit \
	      $(BIN_DIR)/bxplay.elf $(BIN_DIR)/bxplay
	rm -rf $(DOOM_DIR)/build $(Q2G_DIR)/build
	rm -f $(BIN_DIR)/opl3
	rm -f $(BIN_DIR)/sbtone
	rm -f $(BIN_DIR)/thdemo
	rm -f $(BIN_DIR)/fptest
	rm -f $(BIN_DIR)/piano.elf $(BIN_DIR)/piano
	rm -f $(PROGS_DIR)/icons/piano.png
	rm -f $(CVMOD_DIR)/fib.cvm $(CVMOD_DIR)/w1.cvm $(CVMOD_DIR)/minigcc.cvm
	rm -f $(CVMOD_DIR)/ride.cvm $(CVMOD_DIR)/trench.cvm $(CVMOD_DIR)/bob.cvm \
	      $(CVMOD_DIR)/bxexplore.cvm $(CVMOD_DIR)/bx3d_probe.cvm
	rm -f $(ASM_DIR)/fib.s $(ASM_DIR)/ldhello.s $(ASM_DIR)/w1.s \
	      $(ASM_DIR)/http.s $(ASM_DIR)/mtop.s $(ASM_DIR)/cp.s $(ASM_DIR)/lzss.s \
	      $(ASM_DIR)/lz4.s $(ASM_DIR)/json.s $(ASM_DIR)/aes.s \
	      $(ASM_DIR)/freedom.s
	rm -f ap_stub.bin headers/ap_stub.h ap_entry.o ap_entry.elf

.SECONDARY:

minifs-mkfs:
	python3 tools/mkfs.minifs.py minifs.bin $(MINIFS_BLOCKS) $(MINIFS_FILES)

minifs-dump:
	python3 tools/minifs_dump.py minifs.bin $(ARGS)

# Host backup of the guest saves/ dir (Pokemon battery + savestates).
# The images are the only other copy and `make clean` deletes them, so
# snapshot before any clean or fresh clone: the minifs.bin/os.img rules
# reseed the staging dir from saves-backup/ when os.img has no saves to
# carry forward. Usage: make saves-backup  (once, while saves are live)
saves-backup:
	python3 tools/minifs_saves.py backup os.img saves-backup

minifs-fsck:
	python3 tools/minifs_fsck.py minifs.bin

.PHONY: all run run-kvm run-headless run-iso run-usb run-usb-fake run-usb-host run-usb-boot clean debug gdb serial test \
        sources sources-update sources-status addons toolchain selfhost \
        update update-status update-list update-rollback \
        minifs-mkfs minifs-dump minifs-fsck saves-backup os.iso usb usb-list vdi os.usb.img pendrive.img

include arch/common/port.mk
