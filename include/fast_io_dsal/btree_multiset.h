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
#include "impl/btree_multiset.h"

#if ((__STDC_HOSTED__ == 1 && (!defined(_GLIBCXX_HOSTED) || _GLIBCXX_HOSTED == 1) && \
	  !defined(_LIBCPP_FREESTANDING)) ||                                             \
	 defined(FAST_IO_ENABLE_HOSTED_FEATURES))

namespace fast_io
{

template <typename K, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_global_allocator, ::std::size_t keys_number = 16u>
using basic_btree_multiset = ::fast_io::containers::basic_btree_multiset<K, Compare, Alloc, keys_number>;

template <typename K, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_global_allocator>
using btree_multiset = ::fast_io::containers::basic_btree_multiset<K, Compare, Alloc>;

using zu_btree_multiset = ::fast_io::containers::basic_btree_multiset<::std::size_t, ::fast_io::algorithms::compare_three_way, ::fast_io::native_global_allocator>;

namespace tlc
{
template <typename K, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_thread_local_allocator, ::std::size_t keys_number = 16u>
using basic_btree_multiset = ::fast_io::containers::basic_btree_multiset<K, Compare, Alloc, keys_number>;

template <typename K, typename Compare = ::fast_io::algorithms::compare_three_way, typename Alloc = ::fast_io::native_thread_local_allocator>
using btree_multiset = ::fast_io::containers::basic_btree_multiset<K, Compare, Alloc>;

using zu_btree_multiset = ::fast_io::containers::basic_btree_multiset<::std::size_t, ::fast_io::algorithms::compare_three_way, ::fast_io::native_thread_local_allocator>;
} // namespace tlc

} // namespace fast_io

#endif

#include "impl/misc/pop_macros.h"
#include "impl/misc/pop_warnings.h"
