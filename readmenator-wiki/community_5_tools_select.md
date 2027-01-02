# tools: select

*Community 5 | 16 files | cohesion 0.60*

## Definition

This community groups 16 file(s) rooted at `tools` with dominant language py (cohesion 0.60). Central symbols: `Client`, `EPOLLERR`, `EPOLLET`, `EPOLLEXCLUSIVE`, `EPOLLHUP`, `EPOLLIN`, `EPOLLMSG`, `EPOLLNVAL`. Core file: `mcp/test_minios_mcp.py` (107 symbols). Documented purpose: Docstring: select_map.h -- fd_set <-> pollfd translation for select(2)..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/select_map.h` | h | utility | 16 | yes |
| `kernel/select.c` | c | utility | 46 | yes |
| `mcp/mcp_dbg_driver.py` | py | infrastructure | 6 | yes |
| `mcp/mcp_dogfood.py` | py | utility | 6 | yes |
| `mcp/test_minios_mcp.py` | py | testing | 107 | yes |
| `progs/lua/minios.c` | c | utility | 17 | no |
| `progs/micropython/variants/minios/lib/hello.py` | py | utility | 0 | yes |
| `progs/micropython/variants/minios/lib/mip.py` | py | utility | 15 | yes |
| `progs/src/shell.py` | py | utility | 3 | yes |
| `progs/src/test.py` | py | testing | 20 | yes |
| `progs/src/test_py.py` | py | testing | 5 | yes |
| `tools/boot_wl.py` | py | utility | 15 | yes |
| `tools/gdb_repro.py` | py | utility | 4 | yes |
| `tools/minios_cli.py` | py | utility | 6 | yes |
| `tools/minios_gui.py` | py | utility | 9 | yes |
| `tools/repro_gui.py` | py | utility | 10 | yes |

## Key Symbols

- `SELECT_MAP_H` (macro, `headers/select_map.h:2`) `#define SELECT_MAP_H`
- `SELECT_FD_SETSIZE` (macro, `headers/select_map.h:20`) `#define SELECT_FD_SETSIZE`
- `SELECT_FD_SET_BYTES` (macro, `headers/select_map.h:21`) `#define SELECT_FD_SET_BYTES`
- `SELECT_POLLIN` (macro, `headers/select_map.h:24`) `#define SELECT_POLLIN`
- `SELECT_POLLPRI` (macro, `headers/select_map.h:25`) `#define SELECT_POLLPRI`
- `SELECT_POLLOUT` (macro, `headers/select_map.h:26`) `#define SELECT_POLLOUT`
- `SELECT_POLLERR` (macro, `headers/select_map.h:27`) `#define SELECT_POLLERR`
- `SELECT_POLLHUP` (macro, `headers/select_map.h:28`) `#define SELECT_POLLHUP`
- `SELECT_POLLNVAL` (macro, `headers/select_map.h:29`) `#define SELECT_POLLNVAL`
- `select_pollfd_t` (struct, `headers/select_map.h:31`)
- `select_fd_isset` (function, `headers/select_map.h:37`) `static inline int select_fd_isset(const unsigned char *set, int fd)`
- `select_fd_put` (function, `headers/select_map.h:41`) `static inline void select_fd_put(unsigned char *set, int fd)`
- `select_poll_count` (function, `headers/select_map.h:46`) `static inline unsigned select_poll_count(const unsigned char *r,` - int fd; short events; short revents; } select_pollfd_t; static inline int select_fd_isset(const unsi
- `select_poll_build` (function, `headers/select_map.h:66`) `static inline unsigned select_poll_build(select_pollfd_t *pfd,` - Docstring: Build the pollfd array for the fds the sets request.  Entries come out in ascending fd or
- `select_poll_result` (function, `headers/select_map.h:95`) `static inline unsigned select_poll_result(unsigned char *rout,` - Docstring: Map poll revents into fresh result sets (Linux classes).  The "in" sets are the kernel-si
- `select_poll_badfd` (function, `headers/select_map.h:131`) `static inline int select_poll_badfd(const select_pollfd_t *pfd,` - (rv & (SELECT_POLLOUT \| SELECT_POLLERR))) { select_fd_put(wout, fd); any = 1; } if (eout && select_f
- `SELECT_EINVAL` (macro, `kernel/select.c:14`) `#define SELECT_EINVAL`
- `SELECT_ENOMEM` (macro, `kernel/select.c:15`) `#define SELECT_ENOMEM`
- `SELECT_EBADF` (macro, `kernel/select.c:16`) `#define SELECT_EBADF`
- `SELECT_NFDS_MAX` (macro, `kernel/select.c:26`) `#define SELECT_NFDS_MAX`
- `SELECT_TIMEVAL_BYTES` (macro, `kernel/select.c:27`) `#define SELECT_TIMEVAL_BYTES`
- `SELECT_TIMESPEC_BYTES` (macro, `kernel/select.c:28`) `#define SELECT_TIMESPEC_BYTES`
- `SELECT_TIMEOUT_MS_MAX` (macro, `kernel/select.c:31`) `#define SELECT_TIMEOUT_MS_MAX`
- `select_timeout_ms` (function, `kernel/select.c:37`) `static int select_timeout_ms(const long *t, int pselect, long *out)` - Convert a sanitized timeval/timespec to a net_sys_poll budget: 0 polls once, -1 waits forever (net_s
- `EPOLL_MAX_ITEMS` (macro, `kernel/select.c:122`) `#define EPOLL_MAX_ITEMS`
- `EPOLL_MAX_EVENTS` (macro, `kernel/select.c:123`) `#define EPOLL_MAX_EVENTS`
- `EPOLL_EVENT_BYTES` (macro, `kernel/select.c:124`) `#define EPOLL_EVENT_BYTES`
- `EPOLL_CTL_ADD` (macro, `kernel/select.c:125`) `#define EPOLL_CTL_ADD`
- `EPOLL_CTL_DEL` (macro, `kernel/select.c:126`) `#define EPOLL_CTL_DEL`
- `EPOLL_CTL_MOD` (macro, `kernel/select.c:127`) `#define EPOLL_CTL_MOD`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 15
- Cross-boundary resolved imports (EXTRACTED): 10

## Connections

- [EXTRACTED] depends_on community 0 <-> 5 (strength 0.9): Extracted import edge crosses communities: arch/common/linux_sys.c imports headers/select_map.h.
- [EXTRACTED] depends_on community 5 <-> 1 (strength 0.9): Extracted import edge crosses communities: progs/lua/minios.c imports progs/minios_call.h.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 1 file(s) lack file-level docs (e.g. `progs/lua/minios.c`)? What purpose do they serve?
- What would break if the most connected file in tools: select changed?
- Should tools: select be split, given cohesion 0.60?

## Sources

- `headers/select_map.h`
- `kernel/select.c`
- `mcp/mcp_dbg_driver.py`
- `mcp/mcp_dogfood.py`
- `mcp/test_minios_mcp.py`
- `progs/lua/minios.c`
- `progs/micropython/variants/minios/lib/hello.py`
- `progs/micropython/variants/minios/lib/mip.py`
- `progs/src/shell.py`
- `progs/src/test.py`
- `progs/src/test_py.py`
- `tools/boot_wl.py`
- `tools/gdb_repro.py`
- `tools/minios_cli.py`
- `tools/minios_gui.py`
- `tools/repro_gui.py`
