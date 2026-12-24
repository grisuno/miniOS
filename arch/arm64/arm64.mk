# AArch64 kernel (docs/spec/portability.md): `make arm64` builds
# arm64.img, a kernel in the arm64 Linux Image format; `make run-arm64` boots
# it on the QEMU virt machine with os.img as its disk. Cross-compiled by clang,
# no other toolchain needed.
ARM64_CC      ?= clang
ARM64_LD      ?= ld.lld
ARM64_OBJCOPY ?= llvm-objcopy
QEMU_ARM64    ?= qemu-system-aarch64
ARM64_BUILD    = build/arm64
ARM64_FLAGS    = --target=aarch64-none-elf -ffreestanding -fno-builtin -fno-pic \
                 -fno-stack-protector -mstrict-align -Wall -O2 -g -MMD -MP \
                 -DMINIZ_NO_TIME -isystem arch/arm64/libc -I. -Iheaders \
                 -Iheaders/arch/x86/boot -Ithird_party -Ithird_party/xxhash \
                 -Ithird_party/stb -Ithird_party/miniz -I$(PROGS_DIR)
# The kernel never touches floating-point registers: interrupts do not save
# them. The PNG decoder is the one exception, see regs.h CPACR_FP_ON.
ARM64_INT_ONLY = -mgeneral-regs-only
ARM64_XXHASH   = -Dmemcpy=kmemcpy -Dmemmove=kmemmove -Dmemset=kmemset \
                 -Dmemcmp=kmemcmp -Dmalloc=kmalloc -Dfree=kfree

ARM64_PORT   = $(wildcard arch/arm64/*.c) drivers/fdt.c drivers/virtio_mmio.c
ARM64_SHARED = $(addprefix kernel/,string.c syscalls_desktop.c select.c kfd_io.c printf.c lz4_kernel.c klog.c symtab.c perm.c \
                 cred.c clip.c batch.c percpu_rq.c proc_sec.c redirect.c scrollback.c \
                 sync.c tick.c tty.c ui_font.c settings.c startmenu.c vga_cursor.c \
                 vga_fx.c vga_fb.c editor.c console.c console_in.c shell.c minifetch.c \
                 rcu.c abi.c pty.c panic.c mm.c ed25519.c seccomp_bpf.c) \
               $(addprefix fs/,minifs.c pcache.c kfile.c vfs.c fsimg.c fat32.c ext4.c \
                 ramdisk.c zip.c) \
               drivers/block.c drivers/driver.c drivers/kbd.c net/net.c net/net_config.c vma.c
ARM64_VENDOR = third_party/stb/stb_impl.c third_party/miniz/miniz_impl.c \
               third_party/xxhash/xxhash.c third_party/dlmalloc/dlmalloc_impl.c
ARM64_OBJS   = $(patsubst %.c,$(ARM64_BUILD)/%.o,$(ARM64_PORT) $(ARM64_SHARED) $(ARM64_VENDOR)) \
               $(ARM64_BUILD)/arch/arm64/start.o $(ARM64_BUILD)/arch/arm64/ramdisk.o
# The ramdisk is staged in $(ARM64_BUILD)/root: data files, the self test, and
# any static arm64 Linux executables given in ARM64_PROGRAMS, for example
# `make arm64 ARM64_PROGRAMS=/path/to/busybox` (the programs on the x86 ramdisk
# are x86 machine code).
ARM64_PROGRAMS ?=
# Programs of this repository built for arm64, when the cross C library is
# installed (Debian: libc6-dev-arm64-cross and libgcc-*-dev-arm64-cross).
# Without it the image is built without them.
ARM64_SYSROOT ?= /usr/aarch64-linux-gnu
# tools/arm64_deps.sh fetches what the system lacks: libgcc, lexbor and the
# libraries of the full browser.
ARM64_DEPS     = build/arm64-deps
ARM64_GCC_DIR ?= $(lastword $(sort $(wildcard /usr/lib/gcc-cross/aarch64-linux-gnu/* $(ARM64_DEPS)/root/usr/lib/gcc-cross/aarch64-linux-gnu/*)))
ARM64_LEXBOR  ?= $(firstword $(wildcard $(ARM64_SYSROOT)/lib/liblexbor_static.a $(ARM64_DEPS)/root/usr/lib/aarch64-linux-gnu/liblexbor_static.a))
ARM64_LEXBOR_CFLAGS ?= $(if $(filter $(ARM64_DEPS)/%,$(ARM64_LEXBOR)),-idirafter $(ARM64_DEPS)/root/usr/include)
# The full browser is built when its libraries and its sources are there.
ARM64_FREEDOM_GUI := $(and $(FREEDOM_GUI_SEAM),$(wildcard $(ARM64_DEPS)/prefix/lib/libcairo.a),$(wildcard $(ARM64_DEPS)/prefix/lib/libcurl.a))
ARM64_FREEDOM_BUILD = $(abspath $(ARM64_BUILD))/freedom
ARM64_HAVE_LIBC := $(and $(wildcard $(ARM64_SYSROOT)/lib/libc.a),$(wildcard $(ARM64_GCC_DIR)/libgcc.a))
ARM64_USER_LD_CC = $(ARM64_CC) --target=aarch64-linux-gnu -isystem $(ARM64_SYSROOT)/include
ARM64_USER_CC  = $(ARM64_CC) --target=aarch64-linux-gnu -isystem $(ARM64_SYSROOT)/include \
                 -static -nostdlib -fuse-ld=lld -Wl,-z,max-page-size=65536,--image-base=0x400000 -O2 -Wall
ARM64_CRT      = $(ARM64_SYSROOT)/lib/crt1.o $(ARM64_SYSROOT)/lib/crti.o
ARM64_LIBS     = -L$(ARM64_SYSROOT)/lib -L$(ARM64_GCC_DIR) -Wl,--start-group -lm -lc -lgcc -lgcc_eh \
                 -Wl,--end-group $(ARM64_SYSROOT)/lib/crtn.o
ARM64_OWN      = $(if $(ARM64_HAVE_LIBC),a64proc settings vedit file paint minicraft \
    lisp doomgeneric.elf $(if $(wildcard $(LUA_DIR)/lua.h),lua) \
    $(if $(wildcard $(MICROPYTHON_DIR)/ports/unix/main.c),micropython) $(if $(and $(wildcard $(ARM64_LEXBOR)),$(wildcard $(FREEDOM_DIR)/src/url.c)),freedomui) \
    $(if $(ARM64_FREEDOM_GUI),freedom-gui))
ARM64_OWN_BIN  = $(addprefix $(ARM64_BUILD)/bin/,$(ARM64_OWN))
# Without the full browser the light one takes its place in the dock and menu.
ARM64_MENU_ALIAS = $(if $(filter freedom-gui,$(ARM64_OWN)),,$(if $(filter freedomui,$(ARM64_OWN)),freedom-gui=freedomui))
ARM64_USER_INC = -I. -Iheaders -I$(NUKLEAR_DIR) -I$(PROGS_DIR)/nuklear -I$(PROGS_DIR)
ARM64_ROOT     = $(ARM64_BUILD)/root
ARM64_ETC      = $(addprefix $(PROGS_DIR)/etc/,abi alias init shortcuts startmenu ui.fnt term.fnt association)

.PHONY: arm64 run-arm64
arm64: arm64.img

$(ARM64_BUILD)/third_party/stb/%.o: third_party/stb/%.c
	@mkdir -p $(@D)
	$(ARM64_CC) $(ARM64_FLAGS) -w -DSTBI_NO_SIMD -c $< -o $@

$(ARM64_BUILD)/third_party/xxhash/%.o: third_party/xxhash/%.c
	@mkdir -p $(@D)
	$(ARM64_CC) $(ARM64_FLAGS) $(ARM64_INT_ONLY) $(ARM64_XXHASH) -w -c $< -o $@

$(ARM64_BUILD)/third_party/%.o: third_party/%.c
	@mkdir -p $(@D)
	$(ARM64_CC) $(ARM64_FLAGS) $(ARM64_INT_ONLY) -w -c $< -o $@

$(ARM64_BUILD)/%.o: %.c
	@mkdir -p $(@D)
	$(ARM64_CC) $(ARM64_FLAGS) $(ARM64_INT_ONLY) -c $< -o $@

$(ARM64_BUILD)/%.o: %.S
	@mkdir -p $(@D)
	$(ARM64_CC) $(ARM64_FLAGS) -c $< -o $@

$(ARM64_BUILD)/a64test: $(PROGS_DIR)/arm64/a64test.c $(PROGS_DIR)/minios_abi.h arch/arm64/arm64.mk
	@mkdir -p $(@D)
	$(ARM64_CC) --target=aarch64-none-elf -ffreestanding -fno-builtin -nostdlib -Wall -Wextra -O2 \
	    -fuse-ld=lld -static -Wl,-z,max-page-size=65536,--image-base=0x400000 -I$(PROGS_DIR) -o $@ $(PROGS_DIR)/arm64/a64test.c

$(ARM64_BUILD)/bin/settings: $(SETTINGS_SRCS)
$(ARM64_BUILD)/bin/vedit: $(VEDIT_SRCS)
$(ARM64_BUILD)/bin/file: $(FILE_SRCS)
$(ARM64_BUILD)/bin/paint: $(PAINT_SRCS)
$(ARM64_BUILD)/bin/minicraft: $(MINICRAFT_SRCS)
$(ARM64_BUILD)/bin/settings $(ARM64_BUILD)/bin/vedit $(ARM64_BUILD)/bin/file $(ARM64_BUILD)/bin/paint \
    $(ARM64_BUILD)/bin/minicraft: \
    $(NUKLEAR_DIR)/nuklear.h $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h arch/arm64/arm64.mk
	@mkdir -p $(@D)
	$(ARM64_USER_CC) -std=c99 -D_DEFAULT_SOURCE -Wno-unused-function -DSTBI_NO_SIMD $(ARM64_USER_INC) \
	    -Ithird_party/stb -o $@ $(ARM64_CRT) $(filter %.c,$^) $(ARM64_LIBS)

$(ARM64_BUILD)/bin/freedomui: $(FREEDOMUI_SRCS) $(ARM64_LEXBOR) $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h arch/arm64/arm64.mk
	@mkdir -p $(@D)
	$(ARM64_USER_CC) -std=c11 -DFREEDOM_RING3_LIBC -DTLS_RING3 -D_POSIX_C_SOURCE=200809L \
	    $(ARM64_USER_INC) -I$(FREEDOM_DIR)/include $(ARM64_LEXBOR_CFLAGS) \
	    -o $@ $(ARM64_CRT) $(FREEDOMUI_SRCS) $(ARM64_LEXBOR) $(ARM64_LIBS)

# FreeDom's own Makefile builds it, as on x86-64. Three of its files must not
# be made its way: two generators that run on this machine, and the WebAssembly
# call bridge, which it has for x86-64 only. They are built here first and
# passed with -o, "do not remake". -W makes it link again: it does not know
# that the platform sources include minios_abi.h.
$(ARM64_BUILD)/bin/freedom-gui: $(FREEDOM_GUI_PLATFORM) $(FREEDOMUI_DIR)/ps2_keymap.h $(FREEDOMUI_DIR)/wasm_call_arm64.S \
    $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h \
    $(wildcard $(FREEDOM_DIR)/gui/*.c $(FREEDOM_DIR)/gui/*.h $(FREEDOM_DIR)/src/*.c $(FREEDOM_DIR)/include/*.h) arch/arm64/arm64.mk
	@mkdir -p $(@D) $(ARM64_FREEDOM_BUILD)
	$(CC) -std=c11 -O2 -o $(ARM64_FREEDOM_BUILD)/gen_psl $(FREEDOM_DIR)/tools/gen_psl.c
	$(CC) -std=c11 -O2 -o $(ARM64_FREEDOM_BUILD)/gen_shims $(FREEDOM_DIR)/tools/gen_shims.c
	$(ARM64_DEPS)/cc -c $(FREEDOMUI_DIR)/wasm_call_arm64.S -o $(ARM64_FREEDOM_BUILD)/wamr_invokeNative_em64.o
	PKG_CONFIG_PATH= PKG_CONFIG_LIBDIR=$(abspath $(ARM64_DEPS))/prefix/lib/pkgconfig:$(abspath $(ARM64_DEPS))/pkgconfig \
	$(MAKE) -C $(FREEDOM_DIR) CC=$(abspath $(ARM64_DEPS))/cc AR=llvm-ar LEXBOR_CFLAGS=-I$(abspath $(ARM64_DEPS))/prefix/include \
	  -o $(ARM64_FREEDOM_BUILD)/gen_psl -o $(ARM64_FREEDOM_BUILD)/gen_shims \
	  -o $(ARM64_FREEDOM_BUILD)/wamr_invokeNative_em64.o -W $(firstword $(FREEDOM_GUI_PLATFORM)) \
	  $(call freedom_gui_vars,$(ARM64_FREEDOM_BUILD),$(abspath $(ARM64_DEPS))/pkg-config,$(abspath $(ARM64_LEXBOR)),) \
	  $(ARM64_FREEDOM_BUILD)/freedom
	llvm-strip -o $@ $(ARM64_FREEDOM_BUILD)/freedom

$(ARM64_BUILD)/bin/a64proc: $(PROGS_DIR)/arm64/a64proc.c arch/arm64/arm64.mk
	@mkdir -p $(@D)
	$(ARM64_USER_CC) -std=c17 -Wextra -o $@ $(ARM64_CRT) $(PROGS_DIR)/arm64/a64proc.c $(ARM64_LIBS)

# DOOM reads bin/DOOM1.WAD from the disk. These sources were written where char
# is signed; on arm64 it is not unless asked.
$(ARM64_BUILD)/bin/doomgeneric.elf: $(addprefix $(DOOM_DIR)/,$(DOOM_SRCS)) $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h arch/arm64/arm64.mk
	@mkdir -p $(@D)
	$(ARM64_USER_CC) $(CFLAGS_DOOM) -fsigned-char -w -I$(DOOM_DIR) -I$(PROGS_DIR) \
	    -o $@ $(ARM64_CRT) $(filter %.c,$^) $(ARM64_LIBS)

$(ARM64_BUILD)/bin/lua: $(addprefix $(LUA_DIR)/,$(LUA_LIB_SRCS)) $(LUA_APP_SRCS) $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h arch/arm64/arm64.mk
	@mkdir -p $(@D)
	$(ARM64_USER_CC) -std=gnu99 -DLUA_USE_LINUX -I$(LUA_DIR) -I$(PROGS_DIR) \
	    -o $@ $(ARM64_CRT) $(filter %.c,$^) $(ARM64_LIBS)

$(ARM64_BUILD)/bin/lisp: $(LISP_SRCS) $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h arch/arm64/arm64.mk
	@mkdir -p $(@D)
	$(ARM64_USER_CC) -std=c17 -fsigned-char -I$(PROGS_DIR) -o $@ $(ARM64_CRT) $(LISP_SRCS) $(ARM64_LIBS)

# The build directory is ours, so the checkout keeps only its x86-64 build.
$(ARM64_BUILD)/bin/micropython: $(wildcard $(PROGS_DIR)/micropython/variants/minios/*) $(PROGS_DIR)/minios_call.h $(PROGS_DIR)/minios_abi.h arch/arm64/arm64.mk | $(MPY_CROSS)
	@mkdir -p $(@D)
	$(MAKE) -C $(MICROPYTHON_DIR)/ports/unix VARIANT_DIR=$(MPY_VARIANT_DIR) \
	    BUILD=$(abspath $(ARM64_BUILD))/micropython CC="$(ARM64_USER_LD_CC)" \
	    STRIP=llvm-strip SIZE=llvm-size OBJCOPY=$(ARM64_OBJCOPY) CFLAGS_EXTRA="-I$(abspath $(PROGS_DIR)) -Wno-double-promotion" \
	    LDFLAGS_EXTRA="-static -nostdlib -fuse-ld=lld -Wl,-z,max-page-size=65536,--image-base=0x400000 $(ARM64_CRT) $(ARM64_LIBS)"
	cp $(ARM64_BUILD)/micropython/micropython $@

$(ARM64_BUILD)/arm64-ramdisk.bin: $(SRC_DIR)/test_py.py $(ARM64_ETC) $(ARM64_BUILD)/a64test $(ARM64_OWN_BIN) $(ARM64_PROGRAMS) tools/mkramdisk.py tools/filter_menu.py arch/arm64/arm64.mk
	@mkdir -p $(ARM64_ROOT)/etc $(ARM64_ROOT)/bin $(ARM64_ROOT)/src
	cp $(SRC_DIR)/test_py.py $(ARM64_ROOT)/src/
	cp $(ARM64_ETC) $(ARM64_ROOT)/etc/
	python3 tools/filter_menu.py $(ARM64_ROOT)/etc/shortcuts $(ARM64_ROOT)/etc/startmenu -- \
	    $(notdir $(ARM64_OWN) $(ARM64_PROGRAMS)) $(ARM64_MENU_ALIAS)
	cp $(ARM64_BUILD)/a64test $(ARM64_OWN_BIN) $(ARM64_PROGRAMS) $(ARM64_ROOT)/bin/
	python3 tools/mkramdisk.py $@ $(addprefix $(ARM64_ROOT)/etc/,$(notdir $(ARM64_ETC))) \
	    $(ARM64_ROOT)/src/test_py.py $(addprefix $(ARM64_ROOT)/bin/,a64test $(ARM64_OWN) $(notdir $(ARM64_PROGRAMS)))

$(ARM64_BUILD)/arch/arm64/ramdisk.o: arch/arm64/ramdisk.S $(ARM64_BUILD)/arm64-ramdisk.bin
	@mkdir -p $(@D)
	$(ARM64_CC) $(ARM64_FLAGS) -I$(ARM64_BUILD) -c $< -o $@

$(ARM64_BUILD)/kernel.elf: $(ARM64_OBJS) arch/arm64/kernel.ld
	$(ARM64_LD) -T arch/arm64/kernel.ld $(ARM64_OBJS) -o $@

arm64.img: $(ARM64_BUILD)/kernel.elf
	$(ARM64_OBJCOPY) -O binary $< $@

run-arm64: arm64.img
	$(QEMU_ARM64) -M virt -cpu cortex-a72 -m 1G -serial stdio -kernel arm64.img \
	    -device ramfb -device virtio-keyboard-device -device virtio-tablet-device \
	    -drive file=os.img,format=raw,if=none,id=disk -device virtio-blk-device,drive=disk \
	    -netdev user,id=net -device virtio-net-device,netdev=net -device virtio-rng-device

# Boots every supported machine variant (tools/test_arm64.py).
.PHONY: test-arm64
test-arm64: arm64.img
	QEMU_ARM64="$(QEMU_ARM64)" python3 tools/test_arm64.py

-include $(ARM64_OBJS:.o=.d)

# Device tree reader against hostile blobs (host, AddressSanitizer).
.PHONY: test-fdt
test-fdt: $(TOOLS_DIR)/fdt_test
	$(TOOLS_DIR)/fdt_test

$(TOOLS_DIR)/fdt_test: tests/test_fdt.c drivers/fdt.c headers/fdt.h | $(TOOLS_DIR)
	$(CC) $(CFLAGS_HOST) -g -fsanitize=address,undefined -o $@ tests/test_fdt.c drivers/fdt.c
