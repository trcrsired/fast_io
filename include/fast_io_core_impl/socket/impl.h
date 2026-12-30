#pragma once

#include "sock_family.h"
#include "sock_protocol.h"
#include "sock_type.h"
#include "posix_sockaddr.h"
#include "ip.h"

#include "addrprt.h"
#include "addrscn.h"
#include "lna.h"

namespace fast_io
{
enum class shutdown_mode : int
{
	read = 0,
	write = 1,
	both = 2,
};

struct
#if __has_cpp_attribute(maybe_unused)
	[[maybe_unused]]
#endif
	posix_empty_network_service
{
	inline explicit posix_empty_network_service(::fast_io::net_service_flags =
													::fast_io::net_service_flags::none) noexcept
	{
	}
};
// a dummy service to make serivce work with windows at a cross platform level

} // namespace fast_io
