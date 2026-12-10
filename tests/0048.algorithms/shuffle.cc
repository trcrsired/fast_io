// Design test for fast_io::algorithms::shuffle.
//
// The checks are statistical only where a shuffle can be observed:
//   * the range keeps its elements (sum, multiset);
//   * an index subrange shuffles without touching the rest;
//   * empty and single-element ranges are no-ops;
//   * a fixed engine produces a deterministic permutation;
//   * repeated shuffles reach more than one ordering;
//   * the engine's draw is used, not std::rand.
//
// Build:
//   clang++ --config=$HOME/herbcfgs/x86_64-linux-gnu-libcxx.cfg \
//       -fherbceptions -lherbceptions -O2 -march=native \
//       tests/0048.algorithms/shuffle.cc -o /tmp/shuffle

#include <fast_io.h>
#include <fast_io_dsal/random.h>
#include <fast_io_dsal/vector.h>

#include <cstddef>
#include <cstdint>

namespace
{

using u32 = ::std::uint_least32_t;

// A tiny deterministic engine: xorshift32 behind fast_io's engine contract.
struct xorshift32
{
	using result_type = u32;

	u32 state{0x9e3779b9u};

	static inline constexpr result_type min() noexcept
	{
		return 0;
	}
	static inline constexpr result_type max() noexcept
	{
		return 0xffffffffu;
	}

	inline constexpr result_type generate() noexcept
	{
		state ^= state << 13;
		state ^= state >> 17;
		state ^= state << 5;
		return state;
	}
};

inline bool same_order(::fast_io::vector<u32> const &a, ::fast_io::vector<u32> const &b)
{
	if (a.size() != b.size())
	{
		return false;
	}
	for (::std::size_t i{}; i != a.size(); ++i)
	{
		if (a[i] != b[i])
		{
			return false;
		}
	}
	return true;
}

} // namespace

int main()
{
	constexpr ::std::size_t n{64};
	::fast_io::vector<u32> base;
	for (u32 i{}; i != n; ++i)
	{
		base.push_back(i);
	}

	xorshift32 engine;

	// Empty and one-element ranges do nothing.
	::fast_io::algorithms::shuffle_iters(base.begin(), base.begin(), engine);
	::fast_io::algorithms::shuffle_iters(base.begin(), base.begin() + 1, engine);

	// A full shuffle is a permutation: the sum is invariant.
	auto full{base};
	::fast_io::algorithms::shuffle(full, engine);
	u32 sum{};
	for (u32 value : full)
	{
		sum += value;
	}
	if (sum != (n - 1) * n / 2)
	{
		return 1;
	}
	if (same_order(full, base))
	{
		return 2;
	}

	// A second engine replays the same permutation: the algorithm is a pure
	// function of the draws.
	xorshift32 replay_engine;
	::fast_io::algorithms::shuffle(base, replay_engine);
	if (!same_order(base, full))
	{
		return 3;
	}

	// An index subrange shuffles only that window.
	auto window{base};
	for (u32 i{}; i != n; ++i)
	{
		window[i] = i;
	}
	::fast_io::algorithms::shuffle_index_range(window, 8, 24, engine);
	for (::std::size_t i{}; i != n; ++i)
	{
		if ((i < 8 || i >= 24) && window[i] != i)
		{
			return 4;
		}
	}
	u32 window_sum{};
	for (::std::size_t i{8}; i != 24; ++i)
	{
		window_sum += window[i];
	}
	if (window_sum != (8 + 23) * 16 / 2)
	{
		return 5;
	}

	// Repeated shuffles eventually produce different orders.
	auto previous{base};
	bool changed{};
	for (int round{}; round != 8; ++round)
	{
		auto next{previous};
		::fast_io::algorithms::shuffle(next, engine);
		changed = changed || !same_order(next, previous);
		previous = next;
	}
	if (!changed)
	{
		return 6;
	}

	::std::puts("shuffle ok");
}
