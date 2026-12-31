#pragma once

#if !defined(__cplusplus)
#error "You must be using a C++ compiler"
#endif

#include <version>
#include <type_traits>
#include <concepts>
#include <limits>
#include <cstdint>
#include <cstddef>
#include <new>
#include <memory>
#include <initializer_list>
#include <bit>
#include <compare>
#include <ranges>
#include <utility>
#include <iterator>
#include "impl/misc/push_macros.h"
#include "impl/misc/push_warnings.h"
#include "../fast_io_core.h"

#include "impl/freestanding.h"
#include "impl/common.h"
#include "impl/ranked_rbtree_node.h"
#include "impl/rbtree_entry.h"
#include "impl/ranked_rbtree_multimap.h"

#if ((__STDC_HOSTED__ == 1 && (!defined(_GLIBCXX_HOSTED) || _GLIBCXX_HOSTED == 1) && \
	  !defined(_LIBCPP_FREESTANDING)) ||                                             \
	 defined(FAST_IO_ENABLE_HOSTED_FEATURES))

namespace fast_io
{

template <typename K, typename V, typename Alloc = ::fast_io::native_global_allocator>
using basic_ranked_rbtree_multimap = ::fast_io::containers::basic_ranked_rbtree_multimap<K, V, Alloc>;

template <typename K, typename V, typename Alloc = ::fast_io::native_global_allocator>
using ranked_rbtree_multimap = ::fast_io::containers::basic_ranked_rbtree_multimap<K, V, Alloc>;

template <typename K, typename Alloc = ::fast_io::native_global_allocator>
using zu_ranked_rbtree_multimap = ::fast_io::containers::basic_ranked_rbtree_multimap<K, ::std::size_t, Alloc>;

namespace tlc
{
template <typename K, typename V, typename Alloc = ::fast_io::native_thread_local_allocator>
using basic_ranked_rbtree_multimap = ::fast_io::containers::basic_ranked_rbtree_multimap<K, V, Alloc>;

template <typename K, typename V, typename Alloc = ::fast_io::native_thread_local_allocator>
using ranked_rbtree_multimap = ::fast_io::containers::basic_ranked_rbtree_multimap<K, V, Alloc>;

template <typename K, typename Alloc = ::fast_io::native_thread_local_allocator>
using zu_ranked_rbtree_multimap = ::fast_io::containers::basic_ranked_rbtree_multimap<K, ::std::size_t, Alloc>;
} // namespace tlc

} // namespace fast_io

#endif

#include "impl/misc/pop_macros.h"
#include "impl/misc/pop_warnings.h"
