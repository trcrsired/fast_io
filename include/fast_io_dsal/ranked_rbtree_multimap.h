#pragma once

#include "impl/misc/push_macros.h"
#include "impl/misc/push_warnings.h"
#include "impl/container_prelude.h"
#include "impl/ranked_rbtree_node.h"
#include "impl/rbtree_entry.h"
#include "impl/ranked_rbtree_multimap.h"

#if ((__STDC_HOSTED__ == 1 && (!defined(_GLIBCXX_HOSTED) || _GLIBCXX_HOSTED == 1) && \
	  !defined(_LIBCPP_FREESTANDING)) ||                                             \
	 defined(FAST_IO_ENABLE_HOSTED_FEATURES))

namespace fast_io
{

template <typename K, typename V, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_global_allocator>
using basic_ranked_rbtree_multimap = ::fast_io::containers::basic_ranked_rbtree_multimap<K, V, Compare, Alloc>;

template <typename K, typename V, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_global_allocator>
using ranked_rbtree_multimap = ::fast_io::containers::basic_ranked_rbtree_multimap<K, V, Compare, Alloc>;

template <typename K, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_global_allocator>
using zu_ranked_rbtree_multimap = ::fast_io::containers::basic_ranked_rbtree_multimap<K, ::std::size_t, Compare, Alloc>;

namespace tlc
{
template <typename K, typename V, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_thread_local_allocator>
using basic_ranked_rbtree_multimap = ::fast_io::containers::basic_ranked_rbtree_multimap<K, V, Compare, Alloc>;

template <typename K, typename V, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_thread_local_allocator>
using ranked_rbtree_multimap = ::fast_io::containers::basic_ranked_rbtree_multimap<K, V, Compare, Alloc>;

template <typename K, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_thread_local_allocator>
using zu_ranked_rbtree_multimap = ::fast_io::containers::basic_ranked_rbtree_multimap<K, ::std::size_t, Compare, Alloc>;
} // namespace tlc

} // namespace fast_io

#endif

#include "impl/misc/pop_macros.h"
#include "impl/misc/pop_warnings.h"
