#include <fast_io.h>
#include <cassert>

namespace
{

struct prefers_equal
{
	int value{};
	static inline int equal_calls{};
	static inline int compare_calls{};

	bool operator==(prefers_equal const &other) const noexcept
	{
		++equal_calls;
		return value == other.value;
	}
	auto operator<=>(prefers_equal const &other) const noexcept
	{
		++compare_calls;
		return value <=> other.value;
	}
};

struct compare_only
{
	int value{};
	static inline int compare_calls{};

	auto operator<=>(compare_only const &other) const noexcept
	{
		++compare_calls;
		return value <=> other.value;
	}
};

} // namespace

using cmp = ::fast_io::algorithms::compare_three_way;

int main()
{
	static_assert(noexcept(cmp::equal(prefers_equal{}, prefers_equal{})));
	static_assert(noexcept(cmp::equal(compare_only{}, compare_only{})));

	prefers_equal e1{1}, e2{1};
	prefers_equal::equal_calls = 0;
	prefers_equal::compare_calls = 0;
	assert(cmp::equal(e1, e2));
	assert(prefers_equal::equal_calls == 1);
	assert(prefers_equal::compare_calls == 0);
	assert(cmp::equal(e1, prefers_equal{2}) == false);
	assert(prefers_equal::equal_calls == 2);
	assert(prefers_equal::compare_calls == 0);

	compare_only c1{1}, c2{1};
	compare_only::compare_calls = 0;
	assert(cmp::equal(c1, c2));
	assert(compare_only::compare_calls == 1);
	assert(cmp::equal(c1, compare_only{2}) == false);
	assert(compare_only::compare_calls == 2);
	return 0;
}
