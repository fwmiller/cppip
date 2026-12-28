#ifndef __DUMP_H
#define __DUMP_H

#include <stdint.h>

#define DUMP_CAPTURE 0x0001
#define DUMP_ETH 0x0002
#define DUMP_802_2 0x0004
#define DUMP_ARP 0x0008
#define DUMP_ICMP 0x0010
#define DUMP_IPV4 0x0020
#define DUMP_IPV6 0x0040
#define DUMP_UDP 0x0080
#define DUMP_DHCP 0x0100
#define DUMP_DNS 0x0200

class dump_flags {
private:
    uint16_t flags;

public:
    dump_flags();
    void clear_flags();
    uint16_t get_flags();
    void set_flag(uint16_t flag);
};

extern class dump_flags df;

#endif
