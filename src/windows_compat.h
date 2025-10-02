/*
	MAC-Telnet - Windows Compatibility Layer
	Copyright (C) 2024

	This program is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.
*/

#ifndef WINDOWS_COMPAT_H
#define WINDOWS_COMPAT_H

#ifdef _WIN32

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iphlpapi.h>
#include <stdio.h>
#include <time.h>

/* Unix-like types for Windows */
typedef int socklen_t;
typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;

/* Ethernet definitions */
#define ETH_ALEN 6
#define ETH_FRAME_LEN 1514
#define ETH_P_ALL 0x0003

/* Socket options compatibility */
#ifndef SO_REUSEPORT
#define SO_REUSEPORT SO_REUSEADDR
#endif

/* Endian conversion macros for Windows */
#if BYTE_ORDER == LITTLE_ENDIAN
#define htole16(x) (x)
#define htole32(x) (x)
#define le16toh(x) (x)
#define le32toh(x) (x)
#define htobe16(x) _byteswap_ushort(x)
#define htobe32(x) _byteswap_ulong(x)
#define be16toh(x) _byteswap_ushort(x)
#define be32toh(x) _byteswap_ulong(x)
#else
#define htole16(x) _byteswap_ushort(x)
#define htole32(x) _byteswap_ulong(x)
#define le16toh(x) _byteswap_ushort(x)
#define le32toh(x) _byteswap_ulong(x)
#define htobe16(x) (x)
#define htobe32(x) (x)
#define be16toh(x) (x)
#define be32toh(x) (x)
#endif

/* POSIX compatibility functions */

/* Initialize Windows sockets */
int windows_init_sockets(void);

/* Cleanup Windows sockets */
void windows_cleanup_sockets(void);

/* Get MAC address for Windows */
int windows_get_mac_address(const char *interface_name, unsigned char *mac);

/* Ethernet address structure */
struct ether_addr {
	unsigned char ether_addr_octet[ETH_ALEN];
};

/* Convert Ethernet address to string */
char *ether_ntoa(const struct ether_addr *addr);

/* Parse Ethernet address from string */
struct ether_addr *ether_aton(const char *asc);

/* String case-insensitive comparison */
#define strcasecmp _stricmp
#define strncasecmp _strnicmp

/* Get time of day */
int gettimeofday(struct timeval *tp, void *tzp);

/* Sleep function */
#define sleep(x) Sleep((x) * 1000)
#define usleep(x) Sleep((x) / 1000)

/* Process and user functions */
#define getpid() GetCurrentProcessId()
#define getuid() 0
#define geteuid() 0

/* File path separator */
#define PATH_SEPARATOR '\\'

/* Syslog compatibility (stub implementations) */
#define LOG_ERR     3
#define LOG_WARNING 4
#define LOG_NOTICE  5
#define LOG_INFO    6
#define LOG_DEBUG   7

void openlog(const char *ident, int option, int facility);
void syslog(int priority, const char *format, ...);
void closelog(void);

/* Unix signal handling stubs */
#define SIGHUP  1
#define SIGALRM 14
#define SIGTERM 15

/* Gettext stubs for Windows (if not using proper gettext) */
#ifndef ENABLE_NLS
#define gettext(x) (x)
#define _(x) (x)
#define textdomain(x)
#define bindtextdomain(x, y)
#endif

/* Terminal control stubs */
#define ECHO 0x0001
#define ICANON 0x0002
struct termios {
	unsigned int c_lflag;
};
int tcgetattr(int fd, struct termios *termios_p);
int tcsetattr(int fd, int optional_actions, const struct termios *termios_p);
#define TCSANOW 0

/* Password reading */
char *getpass(const char *prompt);

/* Alarm function stub */
unsigned int alarm(unsigned int seconds);

/* Fork stub (not supported on Windows) */
#define fork() (-1)

/* Network interface enumeration for Windows */
struct ifaddrs {
	struct ifaddrs *ifa_next;
	char *ifa_name;
	unsigned int ifa_flags;
	struct sockaddr *ifa_addr;
	struct sockaddr *ifa_netmask;
	struct sockaddr *ifa_dstaddr;
	void *ifa_data;
};

int getifaddrs(struct ifaddrs **ifap);
void freeifaddrs(struct ifaddrs *ifa);

/* Interface flags */
#define IFF_UP          0x1
#define IFF_BROADCAST   0x2
#define IFF_LOOPBACK    0x8
#define IFF_RUNNING     0x40

/* bzero compatibility */
#define bzero(b, len) memset((b), 0, (len))

/* Unix domain socket address (stub for Windows) */
struct sockaddr_ll {
	unsigned short sll_family;
	unsigned short sll_protocol;
	int sll_ifindex;
	unsigned short sll_hatype;
	unsigned char sll_pkttype;
	unsigned char sll_halen;
	unsigned char sll_addr[8];
};

#define AF_PACKET 17
#define PF_PACKET AF_PACKET

/* ioctl compatibility */
#define SIOCGIFHWADDR 0x8927

/* Interface request structure */
struct ifreq {
	char ifr_name[16];
	union {
		struct sockaddr ifr_addr;
		struct sockaddr ifr_hwaddr;
		int ifr_ifindex;
	};
};

#endif /* _WIN32 */

#endif /* WINDOWS_COMPAT_H */
