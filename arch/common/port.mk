# Device-tree kernels (docs/spec/portability.md): `make arm64` builds arm64.img
# and `make riscv64` builds riscv64.img, kernels in the Linux Image format of
# their processor; `make run-arm64` and `make run-riscv64` boot them on QEMU's
# virt machine with os.img as the disk. clang and lld build both; no other
# toolchain is needed.
#
# Each port is built by this makefile called again with PORT set, so that one
# set of rules serves all. What differs is in arch/<port>/config.mk.
PORTS          = arm64 riscv64
QEMU_ARM64    ?= qemu-system-aarch64
QEMU_RISCV64  ?= qemu-system-riscv64
PORT_MK        = arch/common/port.mk
PORT_RUN_DEVICES = -m 1G -serial stdio \
	-device ramfb -device virtio-keyboard-device -device virtio-tablet-device \
	-drive file=os.img,format=raw,if=none,id=disk -device virtio-blk-device,drive=disk \
	-netdev user,id=net -device virtio-net-device,netdev=net -device virtio-rng-device

ifndef PORT
.PHONY: $(PORTS) $(addsuffix .img,$(PORTS)) run-arm64 run-riscv64 test-arm64 test-riscv64
$(PORTS): %: %.img
$(addsuffix .img,$(PORTS)): %.img:
	$(MAKE) --no-print-directory PORT=$* $@

run-arm64: arm64.img
	$(QEMU_ARM64) -M virt -cpu cortex-a72 -kernel arm64.img $(PORT_RUN_DEVICES)

run-riscv64: riscv64.img
	$(QEMU_RISCV64) -M virt -kernel riscv64.img $(PORT_RUN_DEVICES)

# Boots every supported machine variant (tools/test_port.py).
test-arm64: arm64.img
	QEMU_ARM64="$(QEMU_ARM64)" python3 tools/test_port.py arm64

test-riscv64: riscv64.img
	QEMU_RISCV64="$(QEMU_RISCV64)" python3 tools/test_port.py riscv64

# Device tree reader against hostile blobs (host, AddressSanitizer).
.PHONY: test-fdt
test-fdt: $(TOOLS_DIR)/fdt_test
	$(TOOLS_DIR)/fdt_test

$(TOOLS_DIR)/fdt_test: tests/test_fdt.c drivers/fdt.c headers/fdt.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -g -fsanitize=address,undefined -o $@ tests/test_fdt.c drivers/fdt.c
else
include arch/$(PORT)/config.mk

PORT_CC      ?= clang
PORT_LD      ?= ld.lld
PORT_OBJCOPY ?= llvm-objcopy
PORT_BUILD    = build/$(PORT)
PORT_FLAGS    = $(PORT_CPU_FLAGS) -ffreestanding -fno-builtin -fno-pic \
                 -fno-stack-protector -mstrict-align -Wall -O2 -g -MMD -MP \
                 -DMINIZ_NO_TIME -isystem arch/common/libc -I. -Iheaders \
                 -Iheaders/arch/x86/boot -Ithird_party -Ithird_party/xxhash \
                 -Ithird_party/stb -Ithird_party/miniz -I$(PROGS_DIR)
PORT_XXHASH   = -Dmemcpy=kmemcpy -Dmemmove=kmemmove -Dmemset=kmemset \
                 -Dmemcmp=kmemcmp -Dmalloc=kmalloc -Dfree=kfree

PORT_PORT   = $(wildcard arch/common/*.c arch/$(PORT)/*.c) drivers/fdt.c drivers/virtio_mmio.c
PORT_SHARED = $(addprefix kernel/,string.c syscalls_desktop.c select.c kfd_io.c printf.c lz4_kernel.c klog.c symtab.c perm.c \
                 cred.c clip.c batch.c percpu_rq.c proc_sec.c pledge.c redirect.c scrollback.c \
                 sync.c tick.c tty.c ui_font.c settings.c startmenu.c vga_cursor.c \
                 vga_fx.c vga_fb.c editor.c console.c console_in.c shell.c minifetch.c \
                 rcu.c abi.c pty.c panic.c mm.c ed25519.c seccomp_bpf.c) \
               $(addprefix fs/,minifs.c pcache.c kfile.c procfs.c vfs.c fsimg.c fat32.c ext4.c \
                 ramdisk.c zip.c) \
               drivers/block.c drivers/driver.c drivers/kbd.c net/net.c net/net_config.c vma.c
PORT_VENDOR = third_party/stb/stb_impl.c third_party/miniz/miniz_impl.c \
               third_party/xxhash/xxhash.c third_party/dlmalloc/dlmalloc_impl.c
PORT_OBJS   = $(patsubst %.c,$(PORT_BUILD)/%.o,$(PORT_PORT) $(PORT_SHARED) $(PORT_VENDOR)) \
               $(PORT_BUILD)/arch/$(PORT)/start.o $(PORT_BUILD)/arch/common/ramdisk.o
# The ramdisk is staged in $(PORT_BUILD)/root: data files, the self test, and
# any static Linux executables given in PORT_PROGRAMS, for example
# `make arm64 ARM64_PROGRAMS=/path/to/busybox` (the programs on the x86 ramdisk
# are x86 machine code).
PORT_GCC_DIR ?= $(lastword $(sort $(wildcard /usr/lib/gcc-cross/$(PORT_TRIPLET)/* $(PORT_SYSROOT)/../lib/gcc-cross/$(PORT_TRIPLET)/* $(PORT_DEPS)/root/usr/lib/gcc-cross/$(PORT_TRIPLET)/*)))
PORT_LEXBOR  ?= $(firstword $(wildcard $(PORT_SYSROOT)/lib/liblexbor_static.a $(PORT_DEPS)/root/usr/lib/$(PORT_TRIPLET)/liblexbor_static.a))
PORT_LEXBOR_CFLAGS ?= $(if $(filter $(PORT_DEPS)/%,$(PORT_LEXBOR)),-idirafter $(PORT_DEPS)/root/usr/include)
# The full browser is built when its libraries and its sources are there.
PORT_FREEDOM_GUI := $(and $(FREEDOM_GUI_SEAM),$(wildcard $(PORT_DEPS)/prefix/lib/libcairo.a),$(wildcard $(PORT_DEPS)/prefix/lib/libcurl.a))
PORT_FREEDOM_BUILD = $(abspath $(PORT_BUILD))/freedom
PORT_HAVE_LIBC := $(and $(wildcard $(PORT_SYSROOT)/lib/libc.a),$(wildcard $(PORT_GCC_DIR)/libgcc.a))
PORT_USER_LD_CC = $(PORT_CC) --target=$(PORT_TRIPLET) $(PORT_USER_FLAGS) -isystem $(PORT_SYSROOT)/include
PORT_USER_CC  = $(PORT_CC) --target=$(PORT_TRIPLET) $(PORT_USER_FLAGS) -isystem $(PORT_SYSROOT)/include \
                 -static -nostdlib -fuse-ld=lld -Wl,-z,max-page-size=65536,--image-base=0x400000 -O2 -Wall
PORT_CRT      = $(PORT_SYSROOT)/lib/crt1.o $(PORT_SYSROOT)/lib/crti.o
PORT_LIBS     = -L$(PORT_SYSROOT)/lib -L$(PORT_GCC_DIR) -Wl,--start-group -lm -lc -lgcc -lgcc_eh \
                 -Wl,--end-group $(PORT_SYSROOT)/lib/crtn.o
PORT_OWN      = $(if $(PORT_HAVE_LIBC),portproc bsdsec settings vedit file paint minicraft \
    lisp doomgeneric.elf $(if $(wildcard $(LUA_DIR)/lua.h),lua) \
    $(if $(wildcard $(MICROPYTHON_DIR)/ports/unix/main.c),micropython) $(if $(and $(wildcard $(PORT_LEXBOR)),$(wildcard $(FREEDOM_DIR)/src/url.c)),freedomui) \
    $(if $(PORT_FREEDOM_GUI),freedom-gui))
PORT_OWN_BIN  = $(addprefix $(PORT_BUILD)/bin/,$(PORT_OWN))
# Without the full browser the light one takes its place in the dock and menu.
PORT_MENU_ALIAS = $(if $(filter freedom-gui,$(PORT_OWN)),,$(if $(filter freedomui,$(PORT_OWN)),freedom-gui=freedomui))
# Nuklear guesses the size of a pointer from a list of processors.
PORT_USER_INC = "-DNK_SIZE_TYPE=unsigned long" "-DNK_POINTER_TYPE=unsigned long" -I. -Iheaders -I$(NUKLEAR_DIR) -I$(PROGS_DIR)/nuklear -I$(PROGS_DIR)
PORT_ROOT     = $(PORT_BUILD)/root
PORT_ETC      = $(addprefix $(PROGS_DIR)/etc/,abi alias init shortcuts startmenu ui.fnt term.fnt association)


$(PORT_BUILD)/third_party/stb/%.o: third_party/stb/%.c
	@mkdir -p $(@D)
	$(PORT_CC) $(PORT_FLAGS) -w -DSTBI_NO_SIMD -c $< -o $@

$(PORT_BUILD)/third_party/xxhash/%.o: third_party/xxhash/%.c
	@mkdir -p $(@D)
	$(PORT_CC) $(PORT_FLAGS) $(PORT_INT_ONLY) $(PORT_XXHASH) -w -c $< -o $@

$(PORT_BUILD)/third_party/%.o: third_party/%.c
	@mkdir -p $(@D)
	$(PORT_CC) $(PORT_FLAGS) $(PORT_INT_ONLY) -w -c $< -o $@

$(PORT_BUILD)/%.o: %.c
	@mkdir -p $(@D)
	$(PORT_CC) $(PORT_FLAGS) $(PORT_INT_ONLY) -c $< -o $@

$(PORT_BUILD)/%.o: %.S
	@mkdir -p $(@D)
	$(PORT_CC) $(PORT_FLAGS) -c $< -o $@

$(PORT_BUILD)/porttest: $(PROGS_DIR)/port/porttest.c $(PROGS_DIR)/minios_abi.h $(PORT_MK)
	@mkdir -p $(@D)
	$(PORT_CC) $(PORT_TEST_FLAGS) -ffreestanding -fno-builtin -nostdlib -Wall -Wextra -O2 \
	    -fuse-ld=lld -static -Wl,-z,max-page-size=65536,--image-base=$(PORT_TEST_BASE) -I$(PROGS_DIR) -o $@ $(PROGS_DIR)/port/porttest.c

$(PORT_BUILD)/bin/settings: $(SETTINGS_SRCS)
$(PORT_BUILD)/bin/vedit: $(VEDIT_SRCS)
$(PORT_BUILD)/bin/file: $(FILE_SRCS)
$(PORT_BUILD)/bin/paint: $(PAINT_SRCS)
$(PORT_BUILD)/bin/minicraft: $(MINICRAFT_SRCS)
$(PORT_BUILD)/bin/settings $(PORT_BUILD)/bin/vedit $(PORT_BUILD)/bin/file $(PORT_BUILD)/bin/paint \
    $(PORT_BUILD)/bin/minicraft: \
    $(NUKLEAR_DIR)/nuklear.h $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h $(PORT_MK)
	@mkdir -p $(@D)
	$(PORT_USER_CC) -std=c99 -D_DEFAULT_SOURCE -Wno-unused-function -DSTBI_NO_SIMD $(PORT_USER_INC) \
	    -Ithird_party/stb -o $@ $(PORT_CRT) $(filter %.c,$^) $(PORT_LIBS)

$(PORT_BUILD)/bin/freedomui: $(FREEDOMUI_SRCS) $(PORT_LEXBOR) $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h $(PORT_MK)
	@mkdir -p $(@D)
	$(PORT_USER_CC) -std=c11 -DFREEDOM_RING3_LIBC -DTLS_RING3 -D_POSIX_C_SOURCE=200809L \
	    $(PORT_USER_INC) -I$(FREEDOM_DIR)/include $(PORT_LEXBOR_CFLAGS) \
	    -o $@ $(PORT_CRT) $(FREEDOMUI_SRCS) $(PORT_LEXBOR) $(PORT_LIBS)

# FreeDom's own Makefile builds it, as on x86-64. Three of its files must not
# be made its way: two generators that run on this machine, and the WebAssembly
# call bridge, which it has for x86-64 only. They are built here first and
# passed with -o, "do not remake". -W makes it link again: it does not know
# that the platform sources include minios_abi.h.
$(PORT_BUILD)/bin/freedom-gui: $(FREEDOM_GUI_PLATFORM) $(FREEDOMUI_DIR)/ps2_keymap.h $(FREEDOMUI_DIR)/wasm_call_arm64.S \
    $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h \
    $(wildcard $(FREEDOM_DIR)/gui/*.c $(FREEDOM_DIR)/gui/*.h $(FREEDOM_DIR)/src/*.c $(FREEDOM_DIR)/include/*.h) $(PORT_MK)
	@mkdir -p $(@D) $(PORT_FREEDOM_BUILD)
	$(CC) -std=c11 -O2 -o $(PORT_FREEDOM_BUILD)/gen_psl $(FREEDOM_DIR)/tools/gen_psl.c
	$(CC) -std=c11 -O2 -o $(PORT_FREEDOM_BUILD)/gen_shims $(FREEDOM_DIR)/tools/gen_shims.c
	$(PORT_DEPS)/cc -c $(FREEDOMUI_DIR)/wasm_call_arm64.S -o $(PORT_FREEDOM_BUILD)/wamr_invokeNative_em64.o
	PKG_CONFIG_PATH= PKG_CONFIG_LIBDIR=$(abspath $(PORT_DEPS))/prefix/lib/pkgconfig:$(abspath $(PORT_DEPS))/pkgconfig \
	$(MAKE) -C $(FREEDOM_DIR) CC=$(abspath $(PORT_DEPS))/cc AR=llvm-ar LEXBOR_CFLAGS=-I$(abspath $(PORT_DEPS))/prefix/include \
	  -o $(PORT_FREEDOM_BUILD)/gen_psl -o $(PORT_FREEDOM_BUILD)/gen_shims \
	  -o $(PORT_FREEDOM_BUILD)/wamr_invokeNative_em64.o -W $(firstword $(FREEDOM_GUI_PLATFORM)) \
	  $(call freedom_gui_vars,$(PORT_FREEDOM_BUILD),$(abspath $(PORT_DEPS))/pkg-config,$(abspath $(PORT_LEXBOR)),) \
	  $(PORT_FREEDOM_BUILD)/freedom
	llvm-strip -o $@ $(PORT_FREEDOM_BUILD)/freedom

$(PORT_BUILD)/bin/bsdsec: $(SRC_DIR)/bsdsec.c $(PROGS_DIR)/bsdsec.h $(PROGS_DIR)/minios_abi.h $(PORT_MK)
	@mkdir -p $(@D)
	$(PORT_USER_CC) -std=gnu17 -Wextra -I$(PROGS_DIR) -o $@ $(PORT_CRT) $(SRC_DIR)/bsdsec.c $(PORT_LIBS)

$(PORT_BUILD)/bin/portproc: $(PROGS_DIR)/port/portproc.c $(PORT_MK)
	@mkdir -p $(@D)
	$(PORT_USER_CC) -std=c17 -Wextra -o $@ $(PORT_CRT) $(PROGS_DIR)/port/portproc.c $(PORT_LIBS)

# DOOM reads bin/DOOM1.WAD from the disk. These sources were written where char
# is signed; on arm64 it is not unless asked.
$(PORT_BUILD)/bin/doomgeneric.elf: $(addprefix $(DOOM_DIR)/,$(DOOM_SRCS)) $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h $(PORT_MK)
	@mkdir -p $(@D)
	$(PORT_USER_CC) $(CFLAGS_DOOM) -fsigned-char -w -I$(DOOM_DIR) -I$(PROGS_DIR) \
	    -o $@ $(PORT_CRT) $(filter %.c,$^) $(PORT_LIBS)

$(PORT_BUILD)/bin/lua: $(addprefix $(LUA_DIR)/,$(LUA_LIB_SRCS)) $(LUA_APP_SRCS) $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h $(PORT_MK)
	@mkdir -p $(@D)
	$(PORT_USER_CC) -std=gnu99 -DLUA_USE_LINUX -I$(LUA_DIR) -I$(PROGS_DIR) \
	    -o $@ $(PORT_CRT) $(filter %.c,$^) $(PORT_LIBS)

$(PORT_BUILD)/bin/lisp: $(LISP_SRCS) $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h $(PORT_MK)
	@mkdir -p $(@D)
	$(PORT_USER_CC) -std=c17 -fsigned-char -I$(PROGS_DIR) -o $@ $(PORT_CRT) $(LISP_SRCS) $(PORT_LIBS)

# The build directory is ours, so the checkout keeps only its x86-64 build.
$(PORT_BUILD)/bin/micropython: $(wildcard $(PROGS_DIR)/micropython/variants/minios/*) $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h $(PORT_MK) | $(MPY_CROSS)
	@mkdir -p $(@D)
	$(MAKE) -C $(MICROPYTHON_DIR)/ports/unix VARIANT_DIR=$(MPY_VARIANT_DIR) \
	    BUILD=$(abspath $(PORT_BUILD))/micropython CC="$(PORT_USER_LD_CC)" \
	    STRIP=llvm-strip SIZE=llvm-size OBJCOPY=$(PORT_OBJCOPY) CFLAGS_EXTRA="-I$(abspath $(PROGS_DIR)) -Wno-double-promotion $(PORT_MPY_FLAGS)" \
	    LDFLAGS_EXTRA="-static -nostdlib -fuse-ld=lld -Wl,-z,max-page-size=65536,--image-base=0x400000 $(PORT_CRT) $(PORT_LIBS)"
	cp $(PORT_BUILD)/micropython/micropython $@

# The names of the programs in the image. Every target of this makefile is
# secondary, so a program that is missing would not by itself rebuild the
# image: a changed list does.
$(PORT_BUILD)/programs.list: FORCE
	@mkdir -p $(@D)
	@echo '$(PORT_OWN) $(PORT_PROGRAMS)' | cmp -s - $@ || echo '$(PORT_OWN) $(PORT_PROGRAMS)' > $@
.PHONY: FORCE

$(PORT_BUILD)/port-ramdisk.bin: $(PORT_BUILD)/programs.list $(SRC_DIR)/test_py.py $(PORT_ETC) $(PORT_BUILD)/porttest $(PORT_OWN_BIN) $(PORT_PROGRAMS) tools/mkramdisk.py tools/filter_menu.py $(PORT_MK)
	@mkdir -p $(PORT_ROOT)/etc $(PORT_ROOT)/bin $(PORT_ROOT)/src
	cp $(SRC_DIR)/test_py.py $(PORT_ROOT)/src/
	cp $(PORT_ETC) $(PORT_ROOT)/etc/
	python3 tools/filter_menu.py $(PORT_ROOT)/etc/shortcuts $(PORT_ROOT)/etc/startmenu -- \
	    $(notdir $(PORT_OWN) $(PORT_PROGRAMS)) $(PORT_MENU_ALIAS)
	cp $(PORT_BUILD)/porttest $(PORT_OWN_BIN) $(PORT_PROGRAMS) $(PORT_ROOT)/bin/
	python3 tools/mkramdisk.py $@ $(addprefix $(PORT_ROOT)/etc/,$(notdir $(PORT_ETC))) \
	    $(PORT_ROOT)/src/test_py.py $(addprefix $(PORT_ROOT)/bin/,porttest $(PORT_OWN) $(notdir $(PORT_PROGRAMS)))

$(PORT_BUILD)/arch/common/ramdisk.o: arch/common/ramdisk.S $(PORT_BUILD)/port-ramdisk.bin
	@mkdir -p $(@D)
	$(PORT_CC) $(PORT_FLAGS) -I$(PORT_BUILD) -c $< -o $@

$(PORT_BUILD)/kernel.elf: $(PORT_OBJS) arch/$(PORT)/kernel.ld
	$(PORT_LD) -T arch/$(PORT)/kernel.ld $(PORT_OBJS) -o $@

$(PORT).img: $(PORT_BUILD)/kernel.elf
	$(PORT_OBJCOPY) -O binary $< $@

-include $(PORT_OBJS:.o=.d)
endif
