#include <fast_io.h>
#include <fast_io_dsal/rbtree_multiset.h>

int main()
{
	::fast_io::rbtree_multiset<int> set;
	::fast_io::zu_rbtree_multiset zu_set;
	zu_set.insert(1zu);
	zu_set.insert(1zu);
	if (zu_set.count(1zu) != 2)
	{
		::fast_io::fast_terminate();
	}
	for (int i{}; i != 1000; ++i)
	{
		set.insert(i % 100);
	}
	if (set.size() != 1000 || set.count(7) != 10)
	{
		::fast_io::fast_terminate();
	}
	auto range{set.equal_range(7)};
	int count{};
	for (auto it{range.first}; it != range.second; ++it)
	{
		if (*it != 7)
		{
			::fast_io::fast_terminate();
		}
		++count;
	}
	if (count != 10)
	{
		::fast_io::fast_terminate();
	}
	auto it{set.find(7)};
	it = set.erase(it);
	if (it == set.end() || *it != 7 || set.count(7) != 9)
	{
		::fast_io::fast_terminate();
	}
	if (set.erase_key(7) != 9 || set.contains(7))
	{
		::fast_io::fast_terminate();
	}
	if (set.lower_bound(50) == set.end() || *set.lower_bound(50) != 50)
	{
		::fast_io::fast_terminate();
	}
	auto copy{set};
	if (copy.size() != set.size() || copy.count(50) != set.count(50))
	{
		::fast_io::fast_terminate();
	}
	set.clear();
	if (!set.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
