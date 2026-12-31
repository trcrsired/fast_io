#include <fast_io.h>
#include <fast_io_dsal/ranked_btree_multiset.h>

int main()
{
	::fast_io::ranked_btree_multiset<int> set;
	::fast_io::zu_ranked_btree_multiset zu_set;
	zu_set.insert(1zu);
	zu_set.insert(1zu);
	if (zu_set.size() != 2 || *zu_set.nth_element(1) != 1zu)
	{
		::fast_io::fast_terminate();
	}
	for (int i{}; i != 1000; ++i)
	{
		set.insert(i % 100);
	}
	for (::std::size_t i{}; i != set.size(); ++i)
	{
		if (*set.nth_element(i) != static_cast<int>(i / 10))
		{
			::fast_io::fast_terminate();
		}
	}
	if (set.count(7) != 10 || set.lower_bound(99) == set.end() || *set.lower_bound(99) != 99)
	{
		::fast_io::fast_terminate();
	}
	auto it{set.nth_element(70)};
	int key{*it};
	it = set.erase(it);
	if (set.size() != 999 || set.count(key) != 9)
	{
		::fast_io::fast_terminate();
	}
	if (set.erase_key(key) != 9 || set.contains(key))
	{
		::fast_io::fast_terminate();
	}
	auto copy{set};
	if (copy.size() != set.size() || *copy.nth_element(0) != *set.nth_element(0))
	{
		::fast_io::fast_terminate();
	}
	set.clear();
	if (!set.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
