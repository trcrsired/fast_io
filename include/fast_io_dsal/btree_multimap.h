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
#include "impl/btree_map.h"
#include "impl/btree_multimap.h"

#if ((__STDC_HOSTED__ == 1 && (!defined(_GLIBCXX_HOSTED) || _GLIBCXX_HOSTED == 1) && \
	  !defined(_LIBCPP_FREESTANDING)) ||                                             \
	 defined(FAST_IO_ENABLE_HOSTED_FEATURES))

namespace fast_io
{

template <typename K, typename V, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_global_allocator, ::std::size_t keys_number = 16u>
using basic_btree_multimap = ::fast_io::containers::basic_btree_multimap<K, V, Compare, Alloc, keys_number>;

template <typename K, typename V, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_global_allocator>
using btree_multimap = ::fast_io::containers::basic_btree_multimap<K, V, Compare, Alloc>;

template <typename K, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_global_allocator>
using zu_btree_multimap = ::fast_io::containers::basic_btree_multimap<K, ::std::size_t, Compare, Alloc>;

namespace tlc
{
template <typename K, typename V, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_thread_local_allocator, ::std::size_t keys_number = 16u>
using basic_btree_multimap = ::fast_io::containers::basic_btree_multimap<K, V, Compare, Alloc, keys_number>;

template <typename K, typename V, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_thread_local_allocator>
using btree_multimap = ::fast_io::containers::basic_btree_multimap<K, V, Compare, Alloc>;

template <typename K, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_thread_local_allocator>
using zu_btree_multimap = ::fast_io::containers::basic_btree_multimap<K, ::std::size_t, Compare, Alloc>;
} // namespace tlc

} // namespace fast_io

#endif

#include "impl/misc/pop_macros.h"
#include "impl/misc/pop_warnings.h"
