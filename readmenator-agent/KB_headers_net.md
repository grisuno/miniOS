# Subsystem: headers_net

## headers/net/net_config.h
- Doc: Docstring: net_config.h - this machine's IPv4 configuration
- Layer: infrastructure
- Language: h
- Symbols:
  - `net_config_t` (struct, line 10)
  - `net_config_update` (function, line 23) `void net_config_update(int boot);`
  - `net_config_renew` (function, line 25) `int net_config_renew(void);`
  - `net_config_waiting` (function, line 27) `int net_config_waiting(void);`
  - `net_config_rx` (function, line 28) `void net_config_rx(const unsigned char *data, unsigned len);`
  - `net_config_prefer_dns` (function, line 30) `void net_config_prefer_dns(const unsigned char ip[4]);`
  - `net_config_dns` (function, line 32) `const unsigned char *net_config_dns(void);`
  - `connected` (function, line 36) `* cable is connected (yes when the card cannot tell);`
  - `net_link_mac` (function, line 37) `const unsigned char *net_link_mac(void);`
  - `net_link_send` (function, line 38) `int net_link_send(const unsigned char *frame, unsigned len);`
  - `net_link_poll` (function, line 39) `void net_link_poll(void);`
  - `net_link_up` (function, line 40) `int net_link_up(void);`
  - `net_link_forget` (function, line 41) `void net_link_forget(void);`
  - `net_checksum` (function, line 43) `unsigned short net_checksum(const void *data, unsigned len);`
  - `net_config` (variable, line 18) `extern net_config_t net_config;`
  - `NET_CONFIG_H` (macro, line 8) `#define NET_CONFIG_H`
- Imported by: `arch/common/main.c`, `kernel.c`, `kernel/settings.c`, `kernel/shell.c`, `net/net.c`, `net/net_config.c`

## headers/net/rtl8139.h
- Doc: rtl_present: rtl8139 NIC driver interface.
- Layer: utility
- Language: h
- Symbols:
  - `rtl_present` (function, line 18) `int rtl_present(void);`
  - `rtl_init` (function, line 21) `void rtl_init(void);`
  - `rtl_send` (function, line 25) `int rtl_send(const unsigned char *frame, unsigned len);`
  - `net_rx_handle_frame` (function, line 28) `* net_rx_handle_frame (the protocol demux in net.c). */ void rtl_poll(void);`
  - `rtl_get_mac` (function, line 32) `void rtl_get_mac(unsigned char out[NET_ETH_ALEN]);`
  - `rtl_iobase` (function, line 35) `unsigned short rtl_iobase(void);`
  - `rtl_counters` (function, line 38) `void rtl_counters(unsigned int *tx_frames, unsigned int *rx_frames);`
  - `RTL8139_H` (macro, line 2) `#define RTL8139_H`
- Depends on: `headers/net.h`
- Imported by: `net/net.c`, `net/rtl8139.c`
