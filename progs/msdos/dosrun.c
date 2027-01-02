/** Docstring: Command entry point that runs an MZ or COM program in MiniOS. */
#include "cpu16.h"
#include "dos.h"
#include "platform_minios.h"
#include "minios_abi.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define DOSRUN_SLICE 2000000u
#define DOSRUN_PATH_MAX 768u

struct minios_process_note {
    uint32_t namesz;
    uint32_t descsz;
    uint32_t type;
    char name[sizeof MINIOS_NOTE_NAME];
    uint32_t desc;
};

__attribute__((section(".note.minios.process"), used, aligned(4)))
static const struct minios_process_note dosrun_process_note = {
    sizeof MINIOS_NOTE_NAME, sizeof(uint32_t), MINIOS_NOTE_PROCESS,
    MINIOS_NOTE_NAME, 1u
};

static int load_program(const char *path, uint8_t **out, size_t *out_size) {
    FILE *file;
    long size;
    uint8_t *buffer;
    file = fopen(path, "rb");
    if (!file) {
        fprintf(stderr, "dosrun: cannot open %s\n", path);
        return -1;
    }
    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return -1;
    }
    size = ftell(file);
    if (size <= 0) {
        fclose(file);
        fprintf(stderr, "dosrun: empty program\n");
        return -1;
    }
    if (fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return -1;
    }
    buffer = (uint8_t *)malloc((size_t)size);
    if (!buffer) {
        fclose(file);
        fprintf(stderr, "dosrun: out of memory\n");
        return -1;
    }
    if (fread(buffer, 1, (size_t)size, file) != (size_t)size) {
        free(buffer);
        fclose(file);
        fprintf(stderr, "dosrun: read error\n");
        return -1;
    }
    fclose(file);
    *out = buffer;
    *out_size = (size_t)size;
    return 0;
}

static void enter_program_directory(const char *path) {
    char directory[DOSRUN_PATH_MAX];
    const char *slash;
    size_t n;
    slash = strrchr(path, '/');
    if (!slash) return;
    n = (size_t)(slash - path);
    if (n == 0) return;
    if (n >= sizeof(directory)) return;
    memcpy(directory, path, n);
    directory[n] = 0;
    (void)chdir(directory);
}

int main(int argc, char **argv) {
    const char *program;
    uint8_t *image = NULL;
    size_t image_size = 0;
    uint8_t *guest_memory;
    dos_platform_t platform;
    dos_t dos;
    char error[160];
    int rc;

    if (argc < 2) {
        fprintf(stderr, "usage: dosrun <program> [arguments...]\n");
        return 2;
    }
    program = argv[1];
    if (load_program(program, &image, &image_size) != 0)
        return 2;
    enter_program_directory(program);
    guest_memory = (uint8_t *)calloc(1, CPU16_MEMORY_SIZE);
    if (!guest_memory) {
        free(image);
        fprintf(stderr, "dosrun: out of memory\n");
        return 2;
    }
    platform_minios_init(&platform);
    dos_init(&dos, guest_memory, CPU16_MEMORY_SIZE, platform);
    error[0] = 0;
    if (image_size >= 2 && image[0] == 'M' && image[1] == 'Z') {
        rc = dos_load_mz(&dos, image, image_size, argc - 1, argv + 1,
                         error, sizeof(error));
    } else {
        rc = dos_load_com(&dos, image, image_size, argc - 1, argv + 1,
                          error, sizeof(error));
    }
    free(image);
    if (rc != 0) {
        fprintf(stderr, "dosrun: load failed: %s\n", error);
        platform_minios_shutdown();
        free(guest_memory);
        return 2;
    }
    do {
        rc = dos_run(&dos, DOSRUN_SLICE);
        platform_minios_present();
    } while (rc == CPU16_ERR_BUDGET);
    platform_minios_present();
    platform_minios_shutdown();
    if (rc < 0) {
        fprintf(stderr,
                "dosrun: execution failed (%d) at %04x:%04x op=%02x\n",
                rc, dos.cpu.fault_cs, dos.cpu.fault_ip,
                (unsigned)(dos.cpu.fault_opcode & 0xffu));
        rc = 1;
    } else {
        rc = dos.exit_code;
    }
    free(guest_memory);
    return rc;
}
