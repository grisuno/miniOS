/** Docstring: net_config.h - this machine's IPv4 configuration
 * (docs/spec/network.md, "Automatic address").
 *
 * net_config.c owns the address, netmask, gateway and name server and keeps
 * them current over DHCP; net.c reads them for every packet.
 */
#ifndef NET_CONFIG_H
#define NET_CONFIG_H

typedef struct {
    unsigned char ip[4];
    unsigned char mask[4];
    unsigned char router[4];   /* all zero: no way out of this network */
    unsigned char dns[4];
    int           leased;      /* 1: given by a DHCP server */
} net_config_t;

extern net_config_t net_config;

/** Docstring: Get or renew the address when it is time to. boot allows more
 * attempts. Process context, no locks held: it waits for the network and
 * writes etc/resolv.conf. */
void net_config_update(int boot);
/** Docstring: Ask again now (`net dhcp`). Returns 1 with a lease. */
int  net_config_renew(void);
/** Docstring: 1 while a DHCP reply is awaited; then give it here. */
int  net_config_waiting(void);
void net_config_rx(const unsigned char *data, unsigned len);
/** Docstring: Prefer this name server; all zero uses the network's. */
void net_config_prefer_dns(const unsigned char ip[4]);
/** Docstring: The name server in use. */
const unsigned char *net_config_dns(void);

/** Docstring: Provided by net.c: this machine's Ethernet address, 0 without a
 * network card; send a frame; take received ones; whether a
 * cable is connected (yes when the card cannot tell); forget known neighbours. */
const unsigned char *net_link_mac(void);
int  net_link_send(const unsigned char *frame, unsigned len);
void net_link_poll(void);
int  net_link_up(void);
void net_link_forget(void);
/** Docstring: Internet checksum in host order. */
unsigned short net_checksum(const void *data, unsigned len);

#endif
