#include <iostream>
using namespace std;
#include <stdio.h>        // fprintf / perror for error reporting
#include <stdlib.h>       // exit
#include <string.h>       // memset (CLEAR), strncpy/strcpy, strerror() descriptions of errno   [oai_citation:0‡GeeksforGeeks](https://www.geeksforgeeks.org/c/memset-c-example/?utm_source=chatgpt.com) [oai_citation:1‡Man7](https://man7.org/linux/man-pages/man3/strerror.3.html?utm_source=chatgpt.com)
#include <errno.h>        // errno itself   [oai_citation:2‡Man7](https://man7.org/linux/man-pages/man3/strerror.3.html?utm_source=chatgpt.com)
#include <fcntl.h>        // open, O_RDWR flags   [oai_citation:3‡Open Group Publications](https://pubs.opengroup.org/onlinepubs/009604499/basedefs/fcntl.h.html?utm_source=chatgpt.com)
#include <unistd.h>       // close (and read/write if used)   [oai_citation:4‡gnu.org](https://www.gnu.org/software/libc/manual/html_node/Opening-and-Closing-Files.html?utm_source=chatgpt.com)
#include <sys/ioctl.h>    // ioctl   [oai_citation:5‡Man7](https://man7.org/linux/man-pages/man7/netdevice.7.html?utm_source=chatgpt.com)
#include <linux/if.h>     // struct ifreq (interface request)   [oai_citation:6‡Man7](https://man7.org/linux/man-pages/man7/netdevice.7.html?utm_source=chatgpt.com)
#include <linux/if_tun.h> // IFF_TAP, IFF_NO_PI, TUNSETIFF, etc.   [oai_citation:7‡backreference.org](https://backreference.org/2010/03/26/tuntap-interface-tutorial/index.html?utm_source=chatgpt.com) [oai_citation:8‡kernel.org](https://www.kernel.org/doc/Documentation/networking/tuntap.txt?utm_source=chatgpt.com)
#include <linux/if_ether.h>

#define CLEAR(x) memset(&(x), 0, sizeof(x))

struct eth_hdr
{
    unsigned char dmac[6];
    unsigned char smac[6];
    uint16_t ethertype;
    unsigned char payload[];
} __attribute__((packed));

int tun_aloc(char *dev){
    struct ifreq ifr;
    int fd, err;

    if( (fd = open("/dev/net/tap", O_RDWR)) <0 ){
        cout << "Cannot open TUN/TAP dev\n";
        exit(1);
    }

    CLEAR(ifr);

    ifr.ifr_flags = IFF_TAP | IFF_NO_PI;

    if( *dev ){
        strncpy(ifr.ifr_name, dev, IFNAMSIZ);
    }

    if( (err = ioctl(fd, TUNSETIFF, (void *) &ifr)) < 0){
        cout << "ERR: Could not ioctl tun: " << strerror(errno) << "/n";
        close(fd);
        return err;
    }

    strcpy(dev, ifr.ifr_name);
    return fd;
}


