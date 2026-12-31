#include <fast_io.h>
#include <fast_io_dsal/ranked_rbtree_set.h>

int main()
{
	::fast_io::ranked_rbtree_set<int> set;
	::fast_io::zu_ranked_rbtree_set zu_set;
	zu_set.insert(5zu);
	if (*zu_set.nth_element(0) != 5zu)
	{
		::fast_io::fast_terminate();
	}
	constexpr int n{1200};
	for (int i{}; i != n; ++i)
	{
		if (!set.insert((i * 37) % n) || set.insert((i * 37) % n))
		{
			::fast_io::fast_terminate();
		}
	}
	for (int i{}; i != n; ++i)
	{
		if (*set.nth_element(static_cast<::std::size_t>(i)) != i)
		{
			::fast_io::fast_terminate();
		}
	}
	const int *address{&*set.nth_element(601)};
	for (int i{}; i != n; i += 2)
	{
		if (set.erase_key(i) != 1)
		{
			::fast_io::fast_terminate();
		}
	}
	if (set.size() != n / 2 || &*set.nth_element(300) != address)
	{
		::fast_io::fast_terminate();
	}
	auto it{set.nth_element(10)};
	int key{*it};
	it = set.erase(it);
	if (set.contains(key) || *set.nth_element(10) != key + 2)
	{
		::fast_io::fast_terminate();
	}
	if (set.lower_bound(101) == set.end() || *set.lower_bound(101) != 101 || *set.upper_bound(101) != 103)
	{
		::fast_io::fast_terminate();
	}
	set.clear();
	if (!set.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
