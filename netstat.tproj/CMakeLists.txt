project(network_cmds-netstat)

# netstat stays at network_cmds-606.140.1: the 741.100.2 sources need private
# xnu networking headers (xbpf_d, xunpcb_n, rtstat_64, os_channel and more)
# that Darling does not have.
add_compile_definitions(
	INET6
	IPSEC
)

add_darling_executable(netstat
	data.c
	if.c
	inet.c
	inet6.c
	ipsec.c
	main.c
	mbuf.c
	mcast.c
	misc.c
	mptcp.c
	route.c
	systm.c
	tp_astring.c
	unix.c
	vsock.c
)

install(TARGETS netstat DESTINATION libexec/darling/usr/sbin)

install(FILES netstat.1 DESTINATION libexec/darling/usr/share/man/man1)
