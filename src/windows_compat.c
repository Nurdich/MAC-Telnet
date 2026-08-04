/*
	MAC-Telnet - Windows Compatibility Layer Implementation
	Copyright (C) 2024

	This program is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.
*/

#ifdef _WIN32

#include "windows_compat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

/* Static buffer for ether_ntoa */
static char ether_ntoa_buffer[18];

/* Static buffer for ether_aton */
static struct ether_addr ether_aton_buffer;

/* Initialize Windows Sockets */
int windows_init_sockets(void) {
	WSADATA wsa_data;
	return WSAStartup(MAKEWORD(2, 2), &wsa_data);
}

/* Cleanup Windows Sockets */
void windows_cleanup_sockets(void) {
	WSACleanup();
}

/* Get MAC address for Windows interface */
int windows_get_mac_address(const char *interface_name, unsigned char *mac) {
	IP_ADAPTER_ADDRESSES *adapter_addresses = NULL;
	IP_ADAPTER_ADDRESSES *adapter = NULL;
	ULONG buffer_size = 15000;
	ULONG result;
	int found = 0;

	adapter_addresses = (IP_ADAPTER_ADDRESSES *)malloc(buffer_size);
	if (adapter_addresses == NULL) {
		return -1;
	}

	result = GetAdaptersAddresses(AF_UNSPEC, 
		GAA_FLAG_INCLUDE_PREFIX,
		NULL,
		adapter_addresses,
		&buffer_size);

	if (result == ERROR_BUFFER_OVERFLOW) {
		free(adapter_addresses);
		adapter_addresses = (IP_ADAPTER_ADDRESSES *)malloc(buffer_size);
		if (adapter_addresses == NULL) {
			return -1;
		}
		result = GetAdaptersAddresses(AF_UNSPEC,
			GAA_FLAG_INCLUDE_PREFIX,
			NULL,
			adapter_addresses,
			&buffer_size);
	}

	if (result == NO_ERROR) {
		adapter = adapter_addresses;
		while (adapter) {
			if (adapter->PhysicalAddressLength == ETH_ALEN) {
				memcpy(mac, adapter->PhysicalAddress, ETH_ALEN);
				found = 1;
				break;
			}
			adapter = adapter->IfNext;
		}
	}

	free(adapter_addresses);
	return found ? 0 : -1;
}

/* Convert Ethernet address to string */
char *ether_ntoa(const struct ether_addr *addr) {
	snprintf(ether_ntoa_buffer, sizeof(ether_ntoa_buffer),
		"%02x:%02x:%02x:%02x:%02x:%02x",
		addr->ether_addr_octet[0], addr->ether_addr_octet[1],
		addr->ether_addr_octet[2], addr->ether_addr_octet[3],
		addr->ether_addr_octet[4], addr->ether_addr_octet[5]);
	return ether_ntoa_buffer;
}

/* Parse Ethernet address from string */
struct ether_addr *ether_aton(const char *asc) {
	int i;
	unsigned int values[ETH_ALEN];
	
	if (sscanf(asc, "%x:%x:%x:%x:%x:%x",
		&values[0], &values[1], &values[2],
		&values[3], &values[4], &values[5]) != ETH_ALEN) {
		return NULL;
	}

	for (i = 0; i < ETH_ALEN; i++) {
		ether_aton_buffer.ether_addr_octet[i] = (unsigned char)values[i];
	}

	return &ether_aton_buffer;
}

/* Get time of day */
int gettimeofday(struct timeval *tp, void *tzp) {
	FILETIME ft;
	ULARGE_INTEGER ui;
	__int64 t;

	if (tp == NULL) {
		return -1;
	}

	GetSystemTimeAsFileTime(&ft);
	ui.LowPart = ft.dwLowDateTime;
	ui.HighPart = ft.dwHighDateTime;

	/* Convert to microseconds */
	t = (ui.QuadPart - 116444736000000000LL) / 10;
	tp->tv_sec = (long)(t / 1000000);
	tp->tv_usec = (long)(t % 1000000);

	return 0;
}

/* Syslog compatibility (stub implementations) */
void openlog(const char *ident, int option, int facility) {
	/* Stub implementation */
}

void syslog(int priority, const char *format, ...) {
	va_list args;
	va_start(args, format);
	vfprintf(stderr, format, args);
	fprintf(stderr, "\n");
	va_end(args);
}

void closelog(void) {
	/* Stub implementation */
}

/* Terminal control stubs */
int tcgetattr(int fd, struct termios *termios_p) {
	/* Stub implementation */
	return 0;
}

int tcsetattr(int fd, int optional_actions, const struct termios *termios_p) {
	/* Stub implementation */
	return 0;
}

/* Password reading */
char *getpass(const char *prompt) {
	static char password[256];
	int i = 0;
	int ch;

	printf("%s", prompt);
	fflush(stdout);

	while (i < sizeof(password) - 1) {
		ch = _getch();
		if (ch == '\r' || ch == '\n') {
			break;
		} else if (ch == '\b' && i > 0) {
			i--;
			printf("\b \b");
		} else if (ch >= 32 && ch <= 126) {
			password[i++] = ch;
			printf("*");
		}
	}
	password[i] = '\0';
	printf("\n");

	return password;
}

/* Alarm function stub */
unsigned int alarm(unsigned int seconds) {
	/* Not implemented on Windows */
	return 0;
}

/* Network interface enumeration for Windows */
int getifaddrs(struct ifaddrs **ifap) {
	IP_ADAPTER_ADDRESSES *adapter_addresses = NULL;
	IP_ADAPTER_ADDRESSES *adapter = NULL;
	ULONG buffer_size = 15000;
	ULONG result;
	struct ifaddrs *ifa = NULL;
	struct ifaddrs *ifa_prev = NULL;
	struct ifaddrs *ifa_first = NULL;

	adapter_addresses = (IP_ADAPTER_ADDRESSES *)malloc(buffer_size);
	if (adapter_addresses == NULL) {
		return -1;
	}

	result = GetAdaptersAddresses(AF_UNSPEC,
		GAA_FLAG_INCLUDE_PREFIX,
		NULL,
		adapter_addresses,
		&buffer_size);

	if (result == ERROR_BUFFER_OVERFLOW) {
		free(adapter_addresses);
		adapter_addresses = (IP_ADAPTER_ADDRESSES *)malloc(buffer_size);
		if (adapter_addresses == NULL) {
			return -1;
		}
		result = GetAdaptersAddresses(AF_UNSPEC,
			GAA_FLAG_INCLUDE_PREFIX,
			NULL,
			adapter_addresses,
			&buffer_size);
	}

	if (result != NO_ERROR) {
		free(adapter_addresses);
		return -1;
	}

	adapter = adapter_addresses;
	while (adapter) {
		IP_ADAPTER_UNICAST_ADDRESS *unicast = adapter->FirstUnicastAddress;
		
		while (unicast) {
			ifa = (struct ifaddrs *)calloc(1, sizeof(struct ifaddrs));
			if (ifa == NULL) {
				freeifaddrs(ifa_first);
				free(adapter_addresses);
				return -1;
			}

			/* Copy interface name */
			ifa->ifa_name = (char *)malloc(256);
			if (ifa->ifa_name) {
				WideCharToMultiByte(CP_UTF8, 0, adapter->FriendlyName, -1,
					ifa->ifa_name, 256, NULL, NULL);
			}

			/* Set flags */
			ifa->ifa_flags = 0;
			if (adapter->OperStatus == IfOperStatusUp) {
				ifa->ifa_flags |= IFF_UP | IFF_RUNNING;
			}
			if (adapter->IfType == IF_TYPE_SOFTWARE_LOOPBACK) {
				ifa->ifa_flags |= IFF_LOOPBACK;
			}

			/* Copy address */
			if (unicast->Address.lpSockaddr) {
				ifa->ifa_addr = (struct sockaddr *)malloc(sizeof(struct sockaddr_storage));
				if (ifa->ifa_addr) {
					memcpy(ifa->ifa_addr, unicast->Address.lpSockaddr,
						unicast->Address.iSockaddrLength);
				}
			}

			/* Link to list */
			if (ifa_prev) {
				ifa_prev->ifa_next = ifa;
			} else {
				ifa_first = ifa;
			}
			ifa_prev = ifa;

			unicast = unicast->Next;
		}

		adapter = adapter->IfNext;
	}

	free(adapter_addresses);
	*ifap = ifa_first;
	return 0;
}

void freeifaddrs(struct ifaddrs *ifa) {
	struct ifaddrs *next;

	while (ifa) {
		next = ifa->ifa_next;
		if (ifa->ifa_name) free(ifa->ifa_name);
		if (ifa->ifa_addr) free(ifa->ifa_addr);
		if (ifa->ifa_netmask) free(ifa->ifa_netmask);
		if (ifa->ifa_dstaddr) free(ifa->ifa_dstaddr);
		free(ifa);
		ifa = next;
	}
}

#endif /* _WIN32 */
