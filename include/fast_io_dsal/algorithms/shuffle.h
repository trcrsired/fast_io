#pragma once

// In-place random shuffle (Fisher-Yates), matching std::shuffle's contract:
// every permutation is equally likely when the generator supplies uniform
// bits. The index distribution is fast_io's own uniform_int_distribution, so
// no <random> or std::shuffle is involved. Typical use:
//
//   ::fast_io::ibuf_white_hole_engine engine;
//   ::fast_io::algorithms::shuffle(vec, engine);

#include <fast_io_dsal/random/uniform_int_distribution.h>

namespace fast_io::details::algorithms
{

template<typename Iter, typename Snt, typename Gen>
concept shuffle_iters_no_throw =
  ::std::random_access_iterator<Iter> &&
  ::std::sentinel_for<Snt, Iter> &&
  ::std::sized_sentinel_for<Snt, Iter> &&
  ::fast_io::details::algorithms::sentinel_no_throw<Iter, Snt> &&
  ::fast_io::random::uniform_random_bit_generator<Gen> &&
  ::fast_io::random::details::engine_draw_no_throw<Gen> &&
  ::fast_io::details::algorithms::swap_nothrow<
    ::std::iter_reference_t<Iter>, ::std::iter_reference_t<Iter>>();

template<typename R, typename Gen>
concept shuffle_index_range_no_throw =
  ::std::ranges::random_access_range<R> &&
  !::fast_io::details::algorithms::range_throws_on_violations<R> &&
  ::fast_io::details::algorithms::shuffle_iters_no_throw<
    ::fast_io::details::algorithms::algo_index_iterator<R>,
    ::fast_io::details::algorithms::algo_index_iterator<R>, Gen>;

template<typename Iter, typename Snt, typename Gen>
inline constexpr void shuffle_iters_impl(Iter first, Snt last, Gen &gen)
  FAST_IO_HERBCEPTIONS_THROWS_IF(
    !::fast_io::details::algorithms::shuffle_iters_no_throw<Iter, Snt, Gen>)
{
  using difference_type = ::std::iter_difference_t<Iter>;
  difference_type const count{last - first};
  if (count < 2)
  {
    return;
  }
  ::fast_io::random::uniform_int_distribution<difference_type> dist;
  using param_type = typename ::fast_io::random::uniform_int_distribution<
    difference_type>::param_type;
  // Walk from the last element down to the second. At step `index` the
  // already-shuffled suffix is `[index, count)`, so drawing in
  // `[0, index]` and swapping with `index` gives every permutation the same
  // probability.
  for (difference_type index{count - 1}; index > 0; --index)
  {
    difference_type const swap_index{dist(gen, param_type{0, index})};
    ::fast_io::algorithms::iter_swap(first + index, first + swap_index);
  }
}

} // namespace fast_io::details::algorithms

namespace fast_io::algorithms
{

// Shuffle `[first, last)` using the uniform random bit generator `gen`.
template<::std::random_access_iterator Iter, ::std::sentinel_for<Iter> Snt,
  typename Gen>
  requires ::std::sized_sentinel_for<Snt, Iter> &&
    ::fast_io::random::uniform_random_bit_generator<Gen>
inline constexpr void shuffle_iters(Iter first, Snt last, Gen &gen)
  FAST_IO_HERBCEPTIONS_THROWS_IF(
    !::fast_io::details::algorithms::shuffle_iters_no_throw<Iter, Snt, Gen>)
{
  FAST_IO_ALGORITHMS_CUSTOMIZE_IF(
    (!::fast_io::details::algorithms::contiguous_iters<decltype(first)>),
    shuffle_iters_define, first, last, gen);
  ::fast_io::details::algorithms::shuffle_iters_impl(first, last, gen);
}

// Shuffle the whole range.
template<::std::ranges::random_access_range R, typename Gen>
  requires ::std::sized_sentinel_for<::std::ranges::sentinel_t<R>,
    ::std::ranges::iterator_t<R>> &&
    ::fast_io::random::uniform_random_bit_generator<Gen>
inline constexpr void shuffle(R &&r, Gen &gen)
  FAST_IO_HERBCEPTIONS_THROWS_IF(
    !::fast_io::details::algorithms::shuffle_iters_no_throw<
      ::std::ranges::iterator_t<R>, ::std::ranges::sentinel_t<R>, Gen>)
{
  ::fast_io::algorithms::shuffle_iters(
    ::std::ranges::begin(r), ::std::ranges::end(r), gen);
}

// Shuffle the subrange `[firstidx, lastidx)`.
template<::std::ranges::random_access_range R, typename Gen>
  requires ::fast_io::random::uniform_random_bit_generator<Gen>
inline constexpr void shuffle_index_range(
  R &&r, ::std::size_t firstidx, ::std::size_t lastidx, Gen &gen)
  FAST_IO_HERBCEPTIONS_THROWS_IF(
    !::fast_io::details::algorithms::shuffle_index_range_no_throw<R, Gen>)
{
  auto [first, last] = ::fast_io::details::algorithms::algo_index_to_iters(
    ::std::forward<R>(r), firstidx, lastidx);
  ::fast_io::algorithms::shuffle_iters(first, last, gen);
}

} // namespace fast_io::algorithms
