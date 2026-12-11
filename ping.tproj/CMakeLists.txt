project(network_cmds-ping)

add_darling_executable(ping
	ping.c
	../network_cmds_lib/gmt2local.c
	../network_cmds_lib/network_cmds_lib.c
)

install(TARGETS netstat DESTINATION libexec/darling/sbin)

install(FILES ping.8 DESTINATION libexec/darling/usr/share/man/man8)
