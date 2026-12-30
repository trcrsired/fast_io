export namespace fast_io
{

using ::fast_io::fast_terminate;

#if defined(_WIN32) || defined(__CYGWIN__)
using ::fast_io::win32_family;
using ::fast_io::nt_family;

using ::fast_io::basic_nt_family_io_observer;
using ::fast_io::basic_nt_family_file;

using ::fast_io::basic_nt_io_observer;
using ::fast_io::basic_nt_file;

using ::fast_io::nt_io_observer;
using ::fast_io::nt_file;
using ::fast_io::wnt_io_observer;
using ::fast_io::wnt_file;
using ::fast_io::u8nt_io_observer;
using ::fast_io::u8nt_file;
using ::fast_io::u16nt_io_observer;
using ::fast_io::u16nt_file;
using ::fast_io::u32nt_io_observer;
using ::fast_io::u32nt_file;

using ::fast_io::nt_stdin;
using ::fast_io::nt_stdout;
using ::fast_io::nt_stderr;

using ::fast_io::basic_zw_io_observer;
using ::fast_io::basic_zw_file;

using ::fast_io::zw_io_observer;
using ::fast_io::zw_file;
using ::fast_io::wzw_io_observer;
using ::fast_io::wzw_file;
using ::fast_io::u8zw_io_observer;
using ::fast_io::u8zw_file;
using ::fast_io::u16zw_io_observer;
using ::fast_io::u16zw_file;
using ::fast_io::u32zw_io_observer;
using ::fast_io::u32zw_file;

using ::fast_io::zw_stdin;
using ::fast_io::zw_stdout;
using ::fast_io::zw_stderr;

using ::fast_io::basic_win32_family_io_observer;
using ::fast_io::basic_win32_family_file;

using ::fast_io::basic_win32_io_observer;
using ::fast_io::basic_win32_file;

using ::fast_io::win32_io_observer;
using ::fast_io::win32_file;
using ::fast_io::wwin32_io_observer;
using ::fast_io::wwin32_file;
using ::fast_io::u8win32_io_observer;
using ::fast_io::u8win32_file;
using ::fast_io::u16win32_io_observer;
using ::fast_io::u16win32_file;
using ::fast_io::u32win32_io_observer;
using ::fast_io::u32win32_file;

using ::fast_io::win32_stdin;
using ::fast_io::win32_stdout;
using ::fast_io::win32_stderr;

#endif

using ::fast_io::basic_posix_family_io_observer;
using ::fast_io::basic_posix_family_file;

using ::fast_io::posix_io_observer;
using ::fast_io::posix_file;
using ::fast_io::wposix_io_observer;
using ::fast_io::wposix_file;
using ::fast_io::u8posix_io_observer;
using ::fast_io::u8posix_file;
using ::fast_io::u16posix_io_observer;
using ::fast_io::u16posix_file;
using ::fast_io::u32posix_io_observer;
using ::fast_io::u32posix_file;

using ::fast_io::native_file;
using ::fast_io::native_io_observer;
using ::fast_io::wnative_file;
using ::fast_io::wnative_io_observer;
using ::fast_io::u8native_file;
using ::fast_io::u8native_io_observer;
using ::fast_io::u16native_file;
using ::fast_io::u16native_io_observer;
using ::fast_io::u32native_file;
using ::fast_io::u32native_io_observer;

using ::fast_io::at;
using ::fast_io::drt;
using ::fast_io::current;
using ::fast_io::recursive;

using ::fast_io::native_file_loader;

using ::fast_io::in;
using ::fast_io::out;
using ::fast_io::err;
using ::fast_io::u8in;
using ::fast_io::u8out;
using ::fast_io::u8err;

using ::fast_io::posix_stdin;
using ::fast_io::posix_stdout;
using ::fast_io::posix_stderr;

#if(defined(_WIN32) || defined(__CYGWIN__)) || ((!defined(_WIN32) || defined(__WINE__)) && (defined(__CYGWIN__) || (!defined(__NEWLIB__) && !defined(__wasi__))))
using ::fast_io::native_dll_file;
using ::fast_io::dll_mode;
using ::fast_io::dll_load_symbol;
#endif

#if defined(__linux__)
using ::fast_io::system_call;
#endif

using ::fast_io::posix_clock_id;
using ::fast_io::posix_clock_gettime;
using ::fast_io::posix_clock_getres;

using ::fast_io::native_mutex;

using ::fast_io::native_readlinkat;
using ::fast_io::native_symlinkat;
using ::fast_io::native_unlinkat;
using ::fast_io::native_renameat;
using ::fast_io::native_mkdirat;
using ::fast_io::native_fstatat;
using ::fast_io::native_at_flags;
using ::fast_io::native_utimensat;
using ::fast_io::native_linkat;

#ifndef __wasm__
using ::fast_io::native_socklen_t;
using ::fast_io::posix_accept;
using ::fast_io::posix_connect;
using ::fast_io::posix_bind;
using ::fast_io::posix_listen;
#endif

using ::fast_io::begin;
using ::fast_io::end;
using ::fast_io::current;
using ::fast_io::u8filename;
using ::fast_io::inode_ul64;
using ::fast_io::type;
using ::fast_io::is_dot;

using ::fast_io::status;
using ::fast_io::file_type;
using ::fast_io::posix_file_status;

using ::fast_io::truncate;

using ::fast_io::native_white_hole;
using ::fast_io::ibuf_white_hole;
using ::fast_io::wnative_white_hole;
using ::fast_io::wibuf_white_hole;
using ::fast_io::u16native_white_hole;
using ::fast_io::u16ibuf_white_hole;
using ::fast_io::u32native_white_hole;
using ::fast_io::u32ibuf_white_hole;
using ::fast_io::u8ibuf_white_hole;

using ::fast_io::ipv4;
using ::fast_io::ipv6;

#ifndef __wasm__
using ::fast_io::native_socket_file;
using ::fast_io::native_socket_io_observer;
using ::fast_io::u8native_socket_file;
using ::fast_io::u8native_socket_io_observer;
using ::fast_io::wnative_socket_file;
using ::fast_io::wnative_socket_io_observer;
using ::fast_io::u16native_socket_file;
using ::fast_io::u16native_socket_io_observer;
using ::fast_io::u32native_socket_file;
using ::fast_io::u32native_socket_io_observer;
using ::fast_io::native_dns_file;
using ::fast_io::to_ip;
using ::fast_io::to_ip_address;
#endif

using ::fast_io::io_kernel;

using ::fast_io::u8native_white_hole;

#ifndef __wasm__
using ::fast_io::net_service;
using ::fast_io::tcp_listen;
using ::fast_io::tcp_connect;
using ::fast_io::io_async;
using ::fast_io::io_async_t;
using ::fast_io::io_async_scheduler;
using ::fast_io::io_async_observer;
using ::fast_io::io_async_wait;
using ::fast_io::io_async_wait_timeout;
using ::fast_io::io_async_peek;
using ::fast_io::posix_recvfrom;
using ::fast_io::posix_sendto;
using ::fast_io::socket_shutdown;
using ::fast_io::shutdown_mode;
using ::fast_io::posix_setsockopt;
using ::fast_io::posix_getsockopt;
using ::fast_io::posix_getsockname;
using ::fast_io::getpeername;
using ::fast_io::posix_finish_connect;
using ::fast_io::posix_set_socket_option_int;
using ::fast_io::posix_get_socket_option_int;
using ::fast_io::posix_sockopt_level_socket;
using ::fast_io::posix_sockopt_level_ip;
using ::fast_io::posix_sockopt_level_ipv6;
using ::fast_io::posix_sockopt_reuseaddr;
using ::fast_io::posix_sockopt_reuseport;
using ::fast_io::posix_sockopt_mark;
using ::fast_io::posix_sockopt_transparent;
using ::fast_io::posix_sockopt_ipv6_transparent;
using ::fast_io::posix_sockopt_recv_orig_dst;
using ::fast_io::posix_sockopt_ipv6_recv_orig_dst;
using ::fast_io::posix_sockopt_original_dst;
using ::fast_io::posix_sockopt_ipv6_v6only;
using ::fast_io::posix_udp_packet;
using ::fast_io::posix_recvmsg_udp;
using ::fast_io::posix_pollfd;
using ::fast_io::posix_poll_in;
using ::fast_io::posix_poll_out;
using ::fast_io::posix_poll_err;
using ::fast_io::posix_poll_hup;
using ::fast_io::posix_poll;
using ::fast_io::posix_sockaddr_storage_to_ip;
using ::fast_io::native_thread;
#endif

#if defined(__linux__)
using ::fast_io::fast_exit;
#endif
} // namespace fast_io
