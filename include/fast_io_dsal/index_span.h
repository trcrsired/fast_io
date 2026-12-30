#pragma once

#if !defined(__cplusplus)
#error "You must be using a C++ compiler"
#endif

#if !defined(__cplusplus)
#error "You must be using a C++ compiler"
#endif

#include "span.h"
#include "impl/misc/push_macros.h"
#include "impl/misc/push_warnings.h"
#include "impl/index_span.h"

namespace fast_io
{

using ::fast_io::containers::index_unchecked;
using ::fast_io::containers::index_span;

template <::std::size_t N>
using zu_index_span = ::fast_io::containers::index_span<::std::size_t, N>;

namespace tlc
{
using ::fast_io::containers::index_span;

template <::std::size_t N>
using zu_index_span = ::fast_io::containers::index_span<::std::size_t, N>;
} // namespace tlc

} // namespace fast_io

#include "impl/misc/pop_macros.h"
#include "impl/misc/pop_warnings.h"
