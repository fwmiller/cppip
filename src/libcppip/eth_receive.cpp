#include "cppip.h"
#include "dump.h"
#include "stats.h"

void
eth::receive() {
    uint16_t ethertype;
    buf_t hdr = this->frame + sizeof(struct eth_hdr);

    ethertype = this->get_ethertype();
    if (ethertype < ETH_MTU_SIZE) {
        stats.inc_ieee802_2_count();

        class ieee802_2 llc;
        llc.set_hdr(hdr);
        if (df.get_flags() & DUMP_802_2)
            llc.dump();
        llc.receive();
        return;
    }
    stats.inc_eth_count();

    switch (ethertype) {
    case ETHERTYPE_ARP:
    case ETHERTYPE_RARP: {
        if (ethertype == ETHERTYPE_ARP)
            stats.inc_arp_count();
        else if (ethertype == ETHERTYPE_RARP)
            stats.inc_rarp_count();

        class arp arp;
        arp.set_hdr(hdr);
        if (df.get_flags() & DUMP_ARP)
            arp.dump();
        arp.receive();
    } break;
    case ETHERTYPE_IPV4: {
        stats.inc_ipv4_count();

        class ipv4 ipv4;
        ipv4.set_hdr(hdr);
        if (df.get_flags() & DUMP_IPV4)
            ipv4.dump();
        ipv4.receive();
    } break;
    case ETHERTYPE_IPV6: {
        stats.inc_ipv6_count();

        class ipv6 ipv6;
        ipv6.set_hdr(hdr);
        if (df.get_flags() & DUMP_IPV6)
            ipv6.dump();
        ipv6.receive();
    } break;
    }
}
