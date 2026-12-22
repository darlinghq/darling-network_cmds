#ifndef PING_REPLY_H
#define PING_REPLY_H

/*
 * has_ip is 0 for a reply read from a Linux ping socket (Darling's
 * unprivileged ICMP socket): it starts at the ICMP header, and its id is the
 * socket's port, as Linux only delivers the replies to that socket.
 */

/* Length of the IP header in front of the ICMP message, -1 if too short. */
static inline int
ping_reply_hlen(const unsigned char *buf, int cc, int has_ip)
{
	int hlen = (has_ip && cc > 0) ? (buf[0] & 0x0f) << 2 : 0;

	return cc < hlen + 8 /* ICMP_MINLEN */ ? -1 : hlen;
}

static inline int
ping_reply_is_ours(int id, int ident, int has_ip)
{
	return !has_ip || id == ident;
}

#endif
