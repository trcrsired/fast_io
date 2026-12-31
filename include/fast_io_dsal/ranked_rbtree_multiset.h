#pragma once

#include "impl/misc/push_macros.h"
#include "impl/misc/push_warnings.h"
#include "impl/container_prelude.h"
#include "impl/ranked_rbtree_node.h"
#include "impl/rbtree_entry.h"
#include "impl/ranked_rbtree_multimap.h"
#include "impl/ranked_rbtree_multiset.h"

#if ((__STDC_HOSTED__ == 1 && (!defined(_GLIBCXX_HOSTED) || _GLIBCXX_HOSTED == 1) && \
	  !defined(_LIBCPP_FREESTANDING)) ||                                             \
	 defined(FAST_IO_ENABLE_HOSTED_FEATURES))

namespace fast_io
{

template <typename K, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_global_allocator>
using basic_ranked_rbtree_multiset = ::fast_io::containers::basic_ranked_rbtree_multiset<K, Compare, Alloc>;

template <typename K, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_global_allocator>
using ranked_rbtree_multiset = ::fast_io::containers::basic_ranked_rbtree_multiset<K, Compare, Alloc>;

using zu_ranked_rbtree_multiset = ::fast_io::containers::basic_ranked_rbtree_multiset<::std::size_t, ::fast_io::algorithms::compare_three_way, ::fast_io::native_global_allocator>;

namespace tlc
{
template <typename K, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_thread_local_allocator>
using basic_ranked_rbtree_multiset = ::fast_io::containers::basic_ranked_rbtree_multiset<K, Compare, Alloc>;

template <typename K, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_thread_local_allocator>
using ranked_rbtree_multiset = ::fast_io::containers::basic_ranked_rbtree_multiset<K, Compare, Alloc>;

using zu_ranked_rbtree_multiset = ::fast_io::containers::basic_ranked_rbtree_multiset<::std::size_t, ::fast_io::algorithms::compare_three_way, ::fast_io::native_thread_local_allocator>;
} // namespace tlc

} // namespace fast_io

#endif

#include "impl/misc/pop_macros.h"
#include "impl/misc/pop_warnings.h"
