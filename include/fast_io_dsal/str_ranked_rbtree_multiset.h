#pragma once

#include "impl/misc/push_macros.h"
#include "impl/misc/push_warnings.h"
#include "impl/container_prelude.h"
#include "string_view.h"
#include "impl/associative_string.h"
#include "impl/ranked_rbtree_node.h"
#include "impl/str_rbtree_common.h"
#include "impl/str_ranked_rbtree_multimap.h"
#include "impl/str_ranked_rbtree_multiset.h"

#if ((__STDC_HOSTED__ == 1 && (!defined(_GLIBCXX_HOSTED) || _GLIBCXX_HOSTED == 1) && \
	  !defined(_LIBCPP_FREESTANDING)) ||                                             \
	 defined(FAST_IO_ENABLE_HOSTED_FEATURES))

// String-keyed ordered containers always compare keys lexicographically via
// basic_string_view comparison; no custom comparator parameter is supported.

namespace fast_io
{
template <::std::integral T, typename Alloc = ::fast_io::native_global_allocator>
using basic_str_ranked_rbtree_multiset = ::fast_io::containers::basic_str_ranked_rbtree_multiset<T, Alloc>;

using str_ranked_rbtree_multiset = ::fast_io::basic_str_ranked_rbtree_multiset<char>;
using wstr_ranked_rbtree_multiset = ::fast_io::basic_str_ranked_rbtree_multiset<wchar_t>;
using u8str_ranked_rbtree_multiset = ::fast_io::basic_str_ranked_rbtree_multiset<char8_t>;
using u16str_ranked_rbtree_multiset = ::fast_io::basic_str_ranked_rbtree_multiset<char16_t>;
using u32str_ranked_rbtree_multiset = ::fast_io::basic_str_ranked_rbtree_multiset<char32_t>;

namespace tlc
{
template <typename T, typename Alloc = ::fast_io::native_thread_local_allocator>
using basic_str_ranked_rbtree_multiset = ::fast_io::containers::basic_str_ranked_rbtree_multiset<T, Alloc>;

using str_ranked_rbtree_multiset = ::fast_io::tlc::basic_str_ranked_rbtree_multiset<char>;
using wstr_ranked_rbtree_multiset = ::fast_io::tlc::basic_str_ranked_rbtree_multiset<wchar_t>;
using u8str_ranked_rbtree_multiset = ::fast_io::tlc::basic_str_ranked_rbtree_multiset<char8_t>;
using u16str_ranked_rbtree_multiset = ::fast_io::tlc::basic_str_ranked_rbtree_multiset<char16_t>;
using u32str_ranked_rbtree_multiset = ::fast_io::tlc::basic_str_ranked_rbtree_multiset<char32_t>;
} // namespace tlc

} // namespace fast_io

#endif

#include "impl/misc/pop_macros.h"
#include "impl/misc/pop_warnings.h"
