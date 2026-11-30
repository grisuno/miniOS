# headers: minifs

headers: minifs groups 12 files (c, h) around MINIFS_H, MINIFS_MAGIC, MINIFS_VERSION, MINIFS_BLOCK_SIZE, MINIFS_MAX_FILENAME. ext_geo_t: Filesystem geometry from the superblock.

```mermaid
graph LR
    fs["fs"]
    headers["headers"]
    tests["tests"]
    fs -- "calls into" --> headers
    headers -- "calls into" --> fs
    tests -- "calls into" --> fs
    tests -- "depends on" --> headers
```

## fs (9.1)

fs groups 5 files (c) around fsimg_open_file, fsimg_open_dev, fsimg_dev_read, fsimg_read, fsimg_split. ext_geo_t: Filesystem geometry from the superblock.

## headers (9.2)

headers groups 5 files (h) around MINIFS_H, MINIFS_MAGIC, MINIFS_VERSION, MINIFS_BLOCK_SIZE, MINIFS_MAX_FILENAME. Block device abstraction for MiniFS.

## tests (9.3)

tests groups 2 files (c) around kmalloc, kfree, kstrlen, kstrncmp, kstrncpy. Docstring: Host test for the ext4 loopback driver (make test-ext4).

**Files**:

- fs/ext4.c
- fs/fat32.c
- fs/fsimg.c
- fs/kfile.c
- fs/vfs.c
- headers/block.h
- headers/ext4.h
- headers/fat32.h
- headers/fsimg.h
- headers/minifs.h
- tests/test_ext4.c
- tests/test_fat32.c
