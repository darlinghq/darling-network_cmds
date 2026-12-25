/* Host test, not part of the build: cc ping_reply_test.c && ./a.out */
#undef NDEBUG
#include <assert.h>
#include <stdio.h>

#include "ping_reply.h"

int
main(void)
{
	unsigned char raw[28] = { 0x45 };		/* IPv4 header, then an echo reply */
	unsigned char options[32] = { 0x46 };		/* IPv4 header with 4 bytes of options */
	unsigned char bare[8] = { 0 };			/* echo reply without IP header */

	assert(ping_reply_hlen(raw, sizeof(raw), 1) == 20);
	assert(ping_reply_hlen(options, sizeof(options), 1) == 24);
	assert(ping_reply_hlen(raw, 27, 1) == -1);
	assert(ping_reply_hlen(bare, sizeof(bare), 0) == 0);
	assert(ping_reply_hlen(bare, 7, 0) == -1);
	assert(ping_reply_hlen(raw, 0, 1) == -1);

	assert(ping_reply_is_ours(42, 42, 1));
	assert(!ping_reply_is_ours(7, 42, 1));
	assert(ping_reply_is_ours(7, 42, 0));

	puts("PASS");
	return 0;
}
