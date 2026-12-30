#pragma once

namespace fast_io
{

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline void posix_connect(basic_posix_family_io_observer<fam, ch_type> h, void const *addr, posix_socklen_t addrlen)
	FAST_IO_HERBCEPTIONS_THROWS
{
	details::posix_connect_posix_socket_impl(h.fd, addr, addrlen);
}

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline void posix_bind(basic_posix_family_io_observer<fam, ch_type> h, void const *addr, posix_socklen_t addrlen)
	FAST_IO_HERBCEPTIONS_THROWS
{
	details::posix_bind_posix_socket_impl(h.fd, addr, addrlen);
}

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline void socket_shutdown(basic_posix_family_io_observer<fam, ch_type> h, shutdown_mode mode)
	FAST_IO_HERBCEPTIONS_THROWS
{
	details::posix_shutdown_posix_socket_impl(h.fd, static_cast<int>(mode));
}

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline void posix_listen(basic_posix_family_io_observer<fam, ch_type> h, int backlog)
	FAST_IO_HERBCEPTIONS_THROWS
{
	details::posix_listen_posix_socket_impl(h.fd, backlog);
}

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline ::std::ptrdiff_t posix_recvfrom(basic_posix_family_io_observer<fam, ch_type> h, void *buf, ::std::size_t len, int flags, void *src_addr, posix_socklen_t *addrlen)
	FAST_IO_HERBCEPTIONS_THROWS
{
	return details::posix_recvfrom_posix_socket_impl(h.fd, buf, len, flags, src_addr, addrlen);
}

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline ::std::ptrdiff_t posix_sendto(basic_posix_family_io_observer<fam, ch_type> h, void const *buf, ::std::size_t len, int flags, void const *src_addr, posix_socklen_t addrlen)
	FAST_IO_HERBCEPTIONS_THROWS
{
	return details::posix_sendto_posix_socket_impl(h.fd, buf, len, flags, src_addr, addrlen);
}

namespace details
{
inline ::fast_io::ip posix_sockaddr_to_ip_impl(posix_sockaddr const *sa) noexcept;
}

inline constexpr int posix_sockopt_level_socket{
#ifdef SOL_SOCKET
	SOL_SOCKET
#else
	1
#endif
};
inline constexpr int posix_sockopt_level_ip{
#ifdef IPPROTO_IP
	IPPROTO_IP
#else
	0
#endif
};
inline constexpr int posix_sockopt_level_ipv6{
#ifdef IPPROTO_IPV6
	IPPROTO_IPV6
#else
	41
#endif
};
inline constexpr int posix_sockopt_reuseaddr{
#ifdef SO_REUSEADDR
	SO_REUSEADDR
#else
	2
#endif
};
inline constexpr int posix_sockopt_reuseport{
#ifdef SO_REUSEPORT
	SO_REUSEPORT
#else
	15
#endif
};
inline constexpr int posix_sockopt_mark{
#ifdef SO_MARK
	SO_MARK
#else
	36
#endif
};
inline constexpr int posix_sockopt_transparent{
#ifdef IP_TRANSPARENT
	IP_TRANSPARENT
#else
	19
#endif
};
inline constexpr int posix_sockopt_ipv6_transparent{
#ifdef IPV6_TRANSPARENT
	IPV6_TRANSPARENT
#else
	75
#endif
};
inline constexpr int posix_sockopt_recv_orig_dst{
#ifdef IP_RECVORIGDSTADDR
	IP_RECVORIGDSTADDR
#else
	20
#endif
};
inline constexpr int posix_sockopt_ipv6_recv_orig_dst{
#ifdef IPV6_RECVORIGDSTADDR
	IPV6_RECVORIGDSTADDR
#else
	20
#endif
};
inline constexpr int posix_sockopt_ipv6_v6only{
#ifdef IPV6_V6ONLY
	IPV6_V6ONLY
#else
	26
#endif
};
inline constexpr int posix_sockopt_original_dst{80};

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline void posix_setsockopt(basic_posix_family_io_observer<fam, ch_type> h, int level, int optname,
							 void const *optval, posix_socklen_t optlen) FAST_IO_HERBCEPTIONS_THROWS
{
	details::posix_setsockopt_posix_socket_impl(h.fd, level, optname, optval, optlen);
}

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline void posix_getsockopt(basic_posix_family_io_observer<fam, ch_type> h, int level, int optname,
							 void *optval, posix_socklen_t *optlen) FAST_IO_HERBCEPTIONS_THROWS
{
	details::posix_getsockopt_posix_socket_impl(h.fd, level, optname, optval, optlen);
}

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline void posix_set_socket_option_int(basic_posix_family_io_observer<fam, ch_type> h, int level,
										int optname, int value) FAST_IO_HERBCEPTIONS_THROWS
{
	details::posix_setsockopt_posix_socket_impl(h.fd, level, optname, __builtin_addressof(value),
													 static_cast<posix_socklen_t>(sizeof(value)));
}

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline int posix_get_socket_option_int(basic_posix_family_io_observer<fam, ch_type> h, int level,
										int optname) FAST_IO_HERBCEPTIONS_THROWS
{
	int value{};
	posix_socklen_t length{static_cast<posix_socklen_t>(sizeof(value))};
	details::posix_getsockopt_posix_socket_impl(h.fd, level, optname, __builtin_addressof(value),
													 __builtin_addressof(length));
	return value;
}

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline posix_socklen_t posix_getsockname(basic_posix_family_io_observer<fam, ch_type> h, void *addr,
										 posix_socklen_t *addrlen) FAST_IO_HERBCEPTIONS_THROWS
{
	details::posix_getsockname_posix_socket_impl(h.fd, addr, addrlen);
	return *addrlen;
}

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline ::fast_io::ip posix_getsockname(basic_posix_family_io_observer<fam, ch_type> h)
	FAST_IO_HERBCEPTIONS_THROWS
{
	posix_sockaddr_storage sa{};
	posix_socklen_t addrlen{static_cast<posix_socklen_t>(sizeof(sa))};
	details::posix_getsockname_posix_socket_impl(h.fd, __builtin_addressof(sa),
												  __builtin_addressof(addrlen));
	return details::posix_sockaddr_to_ip_impl(
		reinterpret_cast<posix_sockaddr const *>(__builtin_addressof(sa)));
}

inline void posix_connect(basic_posix_family_io_observer<::fast_io::posix_family::native_sock, char> h,
						  ipv4 v4) FAST_IO_HERBCEPTIONS_THROWS
{
	constexpr auto inet{to_posix_sock_family(sock_family::inet)};
	posix_sockaddr_in in{.sin_family = inet,
						 .sin_port = big_endian(static_cast<::std::uint_least16_t>(v4.port)),
						 .sin_addr = v4.address};
	details::posix_connect_posix_socket_impl(h.fd, __builtin_addressof(in), sizeof(in));
}

inline void posix_connect(basic_posix_family_io_observer<::fast_io::posix_family::native_sock, char> h,
						  ipv6 v6) FAST_IO_HERBCEPTIONS_THROWS
{
	constexpr auto inet6{to_posix_sock_family(sock_family::inet6)};
	posix_sockaddr_in6 in6{.sin6_family = inet6,
						   .sin6_port = big_endian(static_cast<::std::uint_least16_t>(v6.port)),
						   .sin6_addr = v6.address};
	details::posix_connect_posix_socket_impl(h.fd, __builtin_addressof(in6), sizeof(in6));
}

namespace details
{
inline int posix_tcp_connect_finish_impl(int fd, open_mode m) FAST_IO_HERBCEPTIONS_THROWS;
}

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline void posix_finish_connect(basic_posix_family_io_observer<fam, ch_type> h, open_mode m)
	FAST_IO_HERBCEPTIONS_THROWS
{
	(void)details::posix_tcp_connect_finish_impl(h.fd, m);
}

inline void posix_bind(basic_posix_family_io_observer<::fast_io::posix_family::native_sock, char> h,
					   ipv4 v4) FAST_IO_HERBCEPTIONS_THROWS
{
	constexpr auto inet{to_posix_sock_family(sock_family::inet)};
	posix_sockaddr_in in{.sin_family = inet,
						 .sin_port = big_endian(static_cast<::std::uint_least16_t>(v4.port)),
						 .sin_addr = v4.address};
	details::posix_bind_posix_socket_impl(h.fd, __builtin_addressof(in), sizeof(in));
}

inline void posix_bind(basic_posix_family_io_observer<::fast_io::posix_family::native_sock, char> h,
					   ipv6 v6) FAST_IO_HERBCEPTIONS_THROWS
{
	constexpr auto inet6{to_posix_sock_family(sock_family::inet6)};
	posix_sockaddr_in6 in6{.sin6_family = inet6,
						   .sin6_port = big_endian(static_cast<::std::uint_least16_t>(v6.port)),
						   .sin6_addr = v6.address};
	details::posix_bind_posix_socket_impl(h.fd, __builtin_addressof(in6), sizeof(in6));
}

inline ::std::ptrdiff_t posix_sendto(
	basic_posix_family_io_observer<::fast_io::posix_family::native_sock, char> h, void const *buf,
	::std::size_t len, int flags, ipv4 v4) FAST_IO_HERBCEPTIONS_THROWS
{
	constexpr auto inet{to_posix_sock_family(sock_family::inet)};
	posix_sockaddr_in in{.sin_family = inet,
						 .sin_port = big_endian(static_cast<::std::uint_least16_t>(v4.port)),
						 .sin_addr = v4.address};
	return details::posix_sendto_posix_socket_impl(h.fd, buf, len, flags, __builtin_addressof(in),
												  sizeof(in));
}

inline ::std::ptrdiff_t posix_sendto(
	basic_posix_family_io_observer<::fast_io::posix_family::native_sock, char> h, void const *buf,
	::std::size_t len, int flags, ipv6 v6) FAST_IO_HERBCEPTIONS_THROWS
{
	constexpr auto inet6{to_posix_sock_family(sock_family::inet6)};
	posix_sockaddr_in6 in6{.sin6_family = inet6,
						   .sin6_port = big_endian(static_cast<::std::uint_least16_t>(v6.port)),
						   .sin6_addr = v6.address};
	return details::posix_sendto_posix_socket_impl(h.fd, buf, len, flags, __builtin_addressof(in6),
												  sizeof(in6));
}

struct posix_udp_packet
{
	posix_sockaddr_storage source{};
	posix_sockaddr_storage original_destination{};
	posix_socklen_t source_length{};
	bool has_original_destination{};
};

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline ::std::size_t posix_recvmsg_udp(basic_posix_family_io_observer<fam, ch_type> h, void *buffer,
									   ::std::size_t size, int flags, posix_udp_packet &packet)
	FAST_IO_HERBCEPTIONS_THROWS
{
	struct iovec iov{.iov_base = buffer, .iov_len = size};
	alignas(::std::uint_least64_t) unsigned char control[256]{};
	struct msghdr msg{};
	msg.msg_name = __builtin_addressof(packet.source);
	msg.msg_namelen = static_cast<posix_socklen_t>(sizeof(packet.source));
	msg.msg_iov = __builtin_addressof(iov);
	msg.msg_iovlen = 1;
	msg.msg_control = control;
	msg.msg_controllen = sizeof(control);
	auto const received{details::posix_recvmsg_posix_socket_impl(h.fd, __builtin_addressof(msg), flags)};
	packet.source_length = msg.msg_namelen;
	packet.has_original_destination = false;
	for (struct cmsghdr *cmsg = CMSG_FIRSTHDR(__builtin_addressof(msg)); cmsg != nullptr;
		 cmsg = CMSG_NXTHDR(__builtin_addressof(msg), cmsg))
	{
		if (cmsg->cmsg_level == posix_sockopt_level_ip &&
			cmsg->cmsg_type == posix_sockopt_recv_orig_dst &&
			cmsg->cmsg_len >= CMSG_LEN(sizeof(posix_sockaddr_in)))
		{
			::fast_io::details::my_memcpy(
				__builtin_addressof(packet.original_destination), CMSG_DATA(cmsg),
				sizeof(posix_sockaddr_in));
			packet.has_original_destination = true;
			break;
		}
		if (cmsg->cmsg_level == posix_sockopt_level_ipv6 &&
			cmsg->cmsg_type == posix_sockopt_ipv6_recv_orig_dst &&
			cmsg->cmsg_len >= CMSG_LEN(sizeof(posix_sockaddr_in6)))
		{
			::fast_io::details::my_memcpy(
				__builtin_addressof(packet.original_destination), CMSG_DATA(cmsg),
				sizeof(posix_sockaddr_in6));
			packet.has_original_destination = true;
			break;
		}
	}
	return static_cast<::std::size_t>(received);
}

struct posix_pollfd
{
	int fd{};
	short events{};
	short revents{};
};

inline constexpr short posix_poll_in{
#ifdef POLLIN
	POLLIN
#else
	0x001
#endif
};
inline constexpr short posix_poll_out{
#ifdef POLLOUT
	POLLOUT
#else
	0x004
#endif
};
inline constexpr short posix_poll_err{
#ifdef POLLERR
	POLLERR
#else
	0x008
#endif
};
inline constexpr short posix_poll_hup{
#ifdef POLLHUP
	POLLHUP
#else
	0x010
#endif
};

inline int posix_poll(posix_pollfd *fds, ::std::size_t count, int timeout) FAST_IO_HERBCEPTIONS_THROWS
{
#if __has_include(<poll.h>)
	int ret{::fast_io::noexcept_call(::poll, reinterpret_cast<struct pollfd *>(fds),
									  static_cast<nfds_t>(count), timeout)};
	if (ret == -1)
	{
		throw_posix_error();
	}
	return ret;
#else
	(void)fds;
	(void)count;
	(void)timeout;
	throw_posix_error(ENOSYS);
#endif
}

inline ::fast_io::ip posix_sockaddr_storage_to_ip(posix_sockaddr_storage const &sa) noexcept
{
	return details::posix_sockaddr_to_ip_impl(
		reinterpret_cast<posix_sockaddr const *>(__builtin_addressof(sa)));
}

namespace details
{

/* a no_block stream still connects synchronously, and an async-scheduled
 * posix socket needs no O_NONBLOCK at all — a would-block io_uring op on a
 * nonblocking socket reports EAGAIN instead of staying pending. Strip the
 * flag entirely for connected sockets; it is purely an async-capability
 * marker (WSA_FLAG_OVERLAPPED) on the win32 side. tcp_listen keeps it —
 * the drain pattern needs nonblocking accept */
inline int posix_tcp_connect_finish_impl(int fd, open_mode m) FAST_IO_HERBCEPTIONS_THROWS
{
#if defined(FAST_IO_FORCE_POSIX_THREAD_POOL)
	/* the thread-pool backend parks a worker by polling a nonblocking fd;
	   mark it nonblocking after the synchronous connect so the worker never
	   sleeps inside read/write without the pool accounting for it */
	if ((m & open_mode::no_block) == open_mode::no_block)
	{
#if defined(F_GETFL) && defined(F_SETFL) && defined(O_NONBLOCK)
		int const flags{::fast_io::details::sys_fcntl(fd, F_GETFL)};
		::fast_io::details::sys_fcntl(fd, F_SETFL, flags | O_NONBLOCK);
#endif
	}
#else
	(void)fd;
	(void)m;
#endif
	return fd;
}

/* a no_block stream still connects synchronously, and an async-scheduled
 * posix socket needs no O_NONBLOCK at all — a would-block io_uring op on a
 * nonblocking socket reports EAGAIN instead of staying pending. Strip the
 * flag entirely for connected sockets; it is purely an async-capability
 * marker (WSA_FLAG_OVERLAPPED) on the win32 side. tcp_listen keeps it —
 * the drain pattern needs nonblocking accept */
inline int posix_tcp_connect_v4_impl(ipv4 v4, open_mode m)
	FAST_IO_HERBCEPTIONS_THROWS
{
	posix_file soc(sock_family::inet, sock_type::stream, m & ~open_mode::no_block,
				   sock_protocol::tcp);
	constexpr auto inet{to_posix_sock_family(sock_family::inet)};
	posix_sockaddr_in in{.sin_family = inet,
						 .sin_port = big_endian(static_cast<::std::uint_least16_t>(v4.port)),
						 .sin_addr = v4.address};
	posix_connect(soc, __builtin_addressof(in), sizeof(in));
	return posix_tcp_connect_finish_impl(soc.release(), m);
}

inline int posix_tcp_connect_v6_impl(ipv6 v6, open_mode m)
	FAST_IO_HERBCEPTIONS_THROWS
{
	posix_file soc(sock_family::inet6, sock_type::stream, m & ~open_mode::no_block,
				   sock_protocol::tcp);
	constexpr auto inet6{to_posix_sock_family(sock_family::inet6)};
	posix_sockaddr_in6 in6{.sin6_family = inet6,
						   .sin6_port = big_endian(static_cast<::std::uint_least16_t>(v6.port)),
						   .sin6_addr = v6.address};
	posix_connect(soc, __builtin_addressof(in6), sizeof(in6));
	return posix_tcp_connect_finish_impl(soc.release(), m);
}

inline int posix_tcp_connect_ip_impl(ip v, open_mode m)
	FAST_IO_HERBCEPTIONS_THROWS
{
	posix_file soc(v.address.isv4 ? sock_family::inet : sock_family::inet6, sock_type::stream,
				   m & ~open_mode::no_block, sock_protocol::tcp);
	if (v.address.isv4)
	{
		constexpr auto inet{to_posix_sock_family(sock_family::inet)};
		posix_sockaddr_in in{.sin_family = inet, .sin_port = big_endian(v.port), .sin_addr = v.address.address.v4};
		posix_connect(soc, __builtin_addressof(in), sizeof(in));
	}
	else
	{
		constexpr auto inet6{to_posix_sock_family(sock_family::inet6)};
		posix_sockaddr_in6 in6{
			.sin6_family = inet6, .sin6_port = big_endian(v.port), .sin6_addr = v.address.address.v6};
		posix_connect(soc, __builtin_addressof(in6), sizeof(in6));
	}
	return posix_tcp_connect_finish_impl(soc.release(), m);
}

inline ::fast_io::ip posix_sockaddr_to_ip_impl(posix_sockaddr const *sa) noexcept
{
	::fast_io::ip ret;
	if (sa == nullptr)
	{
		return ret;
	}
	switch (sa->sa_family)
	{
	case AF_INET:
	{
		auto const *in{reinterpret_cast<posix_sockaddr_in const *>(sa)};
		::fast_io::details::my_memcpy(__builtin_addressof(ret.address.address.v4.address),
									  __builtin_addressof(in->sin_addr), sizeof(posix_in_addr));
		ret.address.isv4 = true;
		ret.port = big_endian(in->sin_port);
		break;
	}
	case AF_INET6:
	{
		auto const *in6{reinterpret_cast<posix_sockaddr_in6 const *>(sa)};
		::fast_io::details::my_memcpy(__builtin_addressof(ret.address.address.v6.address),
									  __builtin_addressof(in6->sin6_addr), sizeof(posix_in6_addr));
		ret.port = big_endian(in6->sin6_port);
		break;
	}
	}
	return ret;
}

inline void posix_tcp_listen_reuse_impl(int fd) FAST_IO_HERBCEPTIONS_THROWS
{
	constexpr int one{1};
	/* rebind must succeed even while sessions accepted by a previous
	 * listener on this port linger in TIME_WAIT — otherwise a supervisor
	 * that recreates a dead listener would spin on EADDRINUSE.
	 * SO_REUSEADDR=2 / SOL_SOCKET=1 on linux; BSD/macOS/Solaris use 4 /
	 * 0xffff — prefer the header constants when they are visible */
#ifdef SO_REUSEADDR
	constexpr int sol_socket_v{SOL_SOCKET};
	constexpr int so_reuseaddr_v{SO_REUSEADDR};
#elif defined(__linux__)
	constexpr int sol_socket_v{1};
	constexpr int so_reuseaddr_v{2};
#else
	constexpr int sol_socket_v{0xffff};
	constexpr int so_reuseaddr_v{4};
#endif
	posix_setsockopt_posix_socket_impl(fd, sol_socket_v, so_reuseaddr_v,
									   __builtin_addressof(one), sizeof(one));
}

inline int posix_tcp_listen_impl(ipv4 v4, open_mode m)
	FAST_IO_HERBCEPTIONS_THROWS
{
	posix_file soc(sock_family::inet, sock_type::stream, m, sock_protocol::tcp);
	posix_tcp_listen_reuse_impl(soc.fd);
	constexpr auto inet{to_posix_sock_family(sock_family::inet)};
	posix_sockaddr_in in{.sin_family = inet, .sin_port = big_endian(v4.port), .sin_addr = v4.address};
	posix_bind_posix_socket_impl(soc.fd, __builtin_addressof(in), sizeof(in));
	posix_listen_posix_socket_impl(soc.fd, 128);
	return soc.release();
}

inline int posix_tcp_listen_v6_impl(ipv6 v6, open_mode m)
	FAST_IO_HERBCEPTIONS_THROWS
{
	posix_file soc(sock_family::inet6, sock_type::stream, m, sock_protocol::tcp);
	posix_tcp_listen_reuse_impl(soc.fd);
	/* keep the v6 socket v6-only — a companion v4 listener owns the v4
	 * traffic, so nothing arrives v4-mapped on the wrong socket */
#ifdef IPV6_V6ONLY
	constexpr int one{1};
	posix_setsockopt_posix_socket_impl(soc.fd, IPPROTO_IPV6, IPV6_V6ONLY,
									   __builtin_addressof(one), sizeof(one));
#endif
	constexpr auto inet6{to_posix_sock_family(sock_family::inet6)};
	posix_sockaddr_in6 in6{
		.sin6_family = inet6, .sin6_port = big_endian(v6.port), .sin6_addr = v6.address};
	posix_bind_posix_socket_impl(soc.fd, __builtin_addressof(in6), sizeof(in6));
	posix_listen_posix_socket_impl(soc.fd, 128);
	return soc.release();
}

/* dual-stack: an AF_INET6 socket bound to :: with V6ONLY off accepts
 * both families on one fd — the same shape node's server.listen(port)
 * gets by binding ::. Systems without v6 or where V6ONLY can't be
 * cleared (OpenBSD pins it on) fall back to the v4 socket */
inline int posix_tcp_listen_dual_impl(::std::uint_least16_t port, open_mode m)
	FAST_IO_HERBCEPTIONS_THROWS
{
	FAST_IO_HERBCEPTIONS_TRY
	{
		posix_file soc(sock_family::inet6, sock_type::stream, m, sock_protocol::tcp);
		posix_tcp_listen_reuse_impl(soc.fd);
#ifdef IPV6_V6ONLY
		constexpr int zero{};
		posix_setsockopt_posix_socket_impl(soc.fd, IPPROTO_IPV6, IPV6_V6ONLY,
										   __builtin_addressof(zero), sizeof(zero));
#endif
		constexpr auto inet6{to_posix_sock_family(sock_family::inet6)};
		posix_sockaddr_in6 in6{.sin6_family = inet6, .sin6_port = big_endian(port), .sin6_addr = {}};
		posix_bind_posix_socket_impl(soc.fd, __builtin_addressof(in6), sizeof(in6));
		posix_listen_posix_socket_impl(soc.fd, 128);
		return soc.release();
	}
	FAST_IO_HERBCEPTIONS_CATCH_ALL
	{
	}
	return posix_tcp_listen_impl(ipv4{.port = port}, m);
}

} // namespace details

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline posix_file_factory posix_accept(basic_posix_family_io_observer<fam, ch_type> h, void *addr, posix_socklen_t *addrlen)
	FAST_IO_HERBCEPTIONS_THROWS
{
	return posix_file_factory{details::posix_accept_posix_socket_impl(h.fd, addr, addrlen)};
}

template <::fast_io::posix_family fam, ::std::integral ch_type>
inline posix_file_factory tcp_accept(basic_posix_family_io_observer<fam, ch_type> h)
	FAST_IO_HERBCEPTIONS_THROWS
{
	return posix_file_factory{details::posix_accept_posix_socket_impl(h.fd, nullptr, nullptr)};
}

inline posix_file_factory posix_tcp_connect(ipv4 v4, open_mode m = open_mode{})
	FAST_IO_HERBCEPTIONS_THROWS
{
	return posix_file_factory{details::posix_tcp_connect_v4_impl(v4, m)};
}

inline posix_file_factory posix_tcp_connect(ipv6 v6, open_mode m = open_mode{})
	FAST_IO_HERBCEPTIONS_THROWS
{
	return posix_file_factory{details::posix_tcp_connect_v6_impl(v6, m)};
}

inline posix_file_factory posix_tcp_connect(ip v, open_mode m = open_mode{})
	FAST_IO_HERBCEPTIONS_THROWS
{
	return posix_file_factory{details::posix_tcp_connect_ip_impl(v, m)};
}

inline posix_file_factory tcp_connect(ipv4 v4, open_mode m = open_mode{})
	FAST_IO_HERBCEPTIONS_THROWS
{
	return posix_file_factory{details::posix_tcp_connect_v4_impl(v4, m)};
}
inline posix_file_factory tcp_connect(ipv6 v6, open_mode m = open_mode{})
	FAST_IO_HERBCEPTIONS_THROWS
{
	return posix_file_factory{details::posix_tcp_connect_v6_impl(v6, m)};
}
inline posix_file_factory tcp_connect(ip v, open_mode m = open_mode{})
	FAST_IO_HERBCEPTIONS_THROWS
{
	return posix_file_factory{details::posix_tcp_connect_ip_impl(v, m)};
}
inline posix_file_factory tcp_listen(::std::uint_least16_t port, open_mode m = open_mode{})
	FAST_IO_HERBCEPTIONS_THROWS
{
	return posix_file_factory{details::posix_tcp_listen_dual_impl(port, m)};
}
template <::fast_io::posix_family fam, ::std::integral ch_type>
inline void getpeername(basic_posix_family_io_observer<fam, ch_type> h, void *addr, posix_socklen_t *addrlen)
	FAST_IO_HERBCEPTIONS_THROWS
{
	details::posix_getpeername_posix_socket_impl(h.fd, addr, addrlen);
}
template <::fast_io::posix_family fam, ::std::integral ch_type>
inline ::fast_io::ip getpeername(basic_posix_family_io_observer<fam, ch_type> h)
	FAST_IO_HERBCEPTIONS_THROWS
{
	posix_sockaddr_storage sa{};
	posix_socklen_t addrlen{static_cast<posix_socklen_t>(sizeof(sa))};
	details::posix_getpeername_posix_socket_impl(h.fd, __builtin_addressof(sa),
												 __builtin_addressof(addrlen));
	return details::posix_sockaddr_to_ip_impl(
		reinterpret_cast<posix_sockaddr const *>(__builtin_addressof(sa)));
}
/* WICG local-network-access on the peer: classify the connected
 * socket's source address into its address space, and the containment
 * check `peer_space <= max` as one call */
template <::fast_io::posix_family fam, ::std::integral ch_type>
inline ::fast_io::ip_address_space lna_classify(basic_posix_family_io_observer<fam, ch_type> h)
	FAST_IO_HERBCEPTIONS_THROWS
{
	return ::fast_io::lna_classify(getpeername(h).address);
}
template <::fast_io::posix_family fam, ::std::integral ch_type>
inline bool lna_allows(basic_posix_family_io_observer<fam, ch_type> h, ::fast_io::ip_address_space max)
	FAST_IO_HERBCEPTIONS_THROWS
{
	return ::fast_io::lna_classify(h) <= max;
}
inline posix_file_factory tcp_listen(ipv4 v4, open_mode m = open_mode{})
	FAST_IO_HERBCEPTIONS_THROWS
{
	return posix_file_factory{details::posix_tcp_listen_impl(v4, m)};
}
inline posix_file_factory tcp_listen(ipv6 v6, open_mode m = open_mode{})
	FAST_IO_HERBCEPTIONS_THROWS
{
	return posix_file_factory{details::posix_tcp_listen_v6_impl(v6, m)};
}

template <::std::integral ch_type>
using basic_native_socket_io_observer = ::fast_io::basic_posix_socket_io_observer<ch_type>;
template <::std::integral ch_type>
using basic_native_socket_file = ::fast_io::basic_posix_socket_file<ch_type>;
using net_service = ::fast_io::posix_empty_network_service;

namespace operations
{

/*
 * async_connect convenience overloads: build the peer sockaddr from a
 * fast_io address exactly like tcp_connect does, then forward to the raw
 * pointer-and-length form. The backend copies the address at submission,
 * so the local does not need to outlive the call.
 */
template <typename async_scheduler_type, typename streamtype>
inline auto async_connect(async_scheduler_type &&scheduler,
						  ::fast_io::posix_statx_timestamp_opt timeout, streamtype &&stm,
						  ipv4 v4) noexcept
{
	constexpr auto inet{to_posix_sock_family(sock_family::inet)};
	posix_sockaddr_in in{.sin_family = inet,
						 .sin_port = big_endian(static_cast<::std::uint_least16_t>(v4.port)),
						 .sin_addr = v4.address};
	return async_connect(::fast_io::freestanding::forward<async_scheduler_type>(scheduler),
						 timeout, ::fast_io::freestanding::forward<streamtype>(stm),
						 __builtin_addressof(in), sizeof(in));
}

template <typename async_scheduler_type, typename streamtype>
inline auto async_connect(async_scheduler_type &&scheduler,
						  ::fast_io::posix_statx_timestamp_opt timeout, streamtype &&stm,
						  ipv6 v6) noexcept
{
	constexpr auto inet6{to_posix_sock_family(sock_family::inet6)};
	posix_sockaddr_in6 in6{.sin6_family = inet6,
						   .sin6_port = big_endian(static_cast<::std::uint_least16_t>(v6.port)),
						   .sin6_addr = v6.address};
	return async_connect(::fast_io::freestanding::forward<async_scheduler_type>(scheduler),
						 timeout, ::fast_io::freestanding::forward<streamtype>(stm),
						 __builtin_addressof(in6), sizeof(in6));
}

template <typename async_scheduler_type, typename streamtype>
inline auto async_connect(async_scheduler_type &&scheduler,
						  ::fast_io::posix_statx_timestamp_opt timeout, streamtype &&stm,
						  ip v) noexcept
{
	if (v.is_ipv4())
	{
		return async_connect(::fast_io::freestanding::forward<async_scheduler_type>(scheduler),
							 timeout, ::fast_io::freestanding::forward<streamtype>(stm),
							 ipv4{.address = v.address.address.v4, .port = v.port});
	}
	return async_connect(::fast_io::freestanding::forward<async_scheduler_type>(scheduler),
						 timeout, ::fast_io::freestanding::forward<streamtype>(stm),
						 ipv6{.address = v.address.address.v6, .port = v.port});
}

} // namespace operations

#if defined(__HERBCEPTIONS__)
/*
 * The owning file type an async accept yields for a posix listen-stream
 * observer — a property of the stream type, shared by every posix async
 * backend (io_uring, the thread-pool fallback, ...).
 */
template <::fast_io::posix_family family, ::std::integral char_type>
struct ::fast_io::operations::decay::defines::async_accept_file_type<
	::fast_io::basic_posix_family_io_observer<family, char_type>>
{
	using type = ::fast_io::basic_posix_family_file<family, char_type>;
};
#endif
} // namespace fast_io
