#pragma once

#include "impl/misc/push_macros.h"
#include "impl/misc/push_warnings.h"
#include "impl/container_prelude.h"
#include "string_view.h"
#include "impl/associative_string.h"
#include "impl/ranked_rbtree_node.h"
#include "impl/str_rbtree_common.h"
#include "impl/str_ranked_rbtree_map.h"

#if ((__STDC_HOSTED__ == 1 && (!defined(_GLIBCXX_HOSTED) || _GLIBCXX_HOSTED == 1) && \
	  !defined(_LIBCPP_FREESTANDING)) ||                                             \
	 defined(FAST_IO_ENABLE_HOSTED_FEATURES))

// String-keyed ordered containers always compare keys lexicographically via
// basic_string_view comparison; no custom comparator parameter is supported.

namespace fast_io
{
template <::std::integral T, typename M, typename Alloc = ::fast_io::native_global_allocator>
using basic_str_ranked_rbtree_map = ::fast_io::containers::basic_str_ranked_rbtree_map<T, M, Alloc>;

template <typename M>
using str_ranked_rbtree_map = ::fast_io::basic_str_ranked_rbtree_map<char, M>;
template <typename M>
using wstr_ranked_rbtree_map = ::fast_io::basic_str_ranked_rbtree_map<wchar_t, M>;
template <typename M>
using u8str_ranked_rbtree_map = ::fast_io::basic_str_ranked_rbtree_map<char8_t, M>;
template <typename M>
using u16str_ranked_rbtree_map = ::fast_io::basic_str_ranked_rbtree_map<char16_t, M>;
template <typename M>
using u32str_ranked_rbtree_map = ::fast_io::basic_str_ranked_rbtree_map<char32_t, M>;

namespace tlc
{
template <::std::integral T, typename M, typename Alloc = ::fast_io::native_thread_local_allocator>
using basic_str_ranked_rbtree_map = ::fast_io::containers::basic_str_ranked_rbtree_map<T, M, Alloc>;

template <typename M>
using str_ranked_rbtree_map = ::fast_io::tlc::basic_str_ranked_rbtree_map<char, M>;
template <typename M>
using wstr_ranked_rbtree_map = ::fast_io::tlc::basic_str_ranked_rbtree_map<wchar_t, M>;
template <typename M>
using u8str_ranked_rbtree_map = ::fast_io::tlc::basic_str_ranked_rbtree_map<char8_t, M>;
template <typename M>
using u16str_ranked_rbtree_map = ::fast_io::tlc::basic_str_ranked_rbtree_map<char16_t, M>;
template <typename M>
using u32str_ranked_rbtree_map = ::fast_io::tlc::basic_str_ranked_rbtree_map<char32_t, M>;
} // namespace tlc

} // namespace fast_io

#endif

#include "impl/misc/pop_macros.h"
#include "impl/misc/pop_warnings.h"
