#include <fast_io.h>
#include <fast_io_dsal/ranked_rbtree_multimap.h>

int main()
{
	::fast_io::ranked_rbtree_multimap<int, int> map;
	::fast_io::zu_ranked_rbtree_multimap<int> zu_map;
	zu_map.insert(1, 2zu);
	zu_map.insert(1, 3zu);
	if (zu_map.size() != 2 || zu_map.nth_element(0)->second != 2zu || zu_map.nth_element(1)->second != 3zu)
	{
		::fast_io::fast_terminate();
	}
	for (int i{}; i != 500; ++i)
	{
		map.insert(i % 100, i);
	}
	if (map.size() != 500 || map.count(42) != 5)
	{
		::fast_io::fast_terminate();
	}
	for (::std::size_t i{}; i != map.size(); ++i)
	{
		auto it{map.nth_element(i)};
		if (it == map.end() || it->first != static_cast<int>(i / 5))
		{
			::fast_io::fast_terminate();
		}
	}
	auto range{map.equal_range(42)};
	int expected{42};
	for (auto it{range.first}; it != range.second; ++it)
	{
		if (it->first != 42 || it->second != expected)
		{
			::fast_io::fast_terminate();
		}
		expected += 100;
	}
	if (expected != 542)
	{
		::fast_io::fast_terminate();
	}
	const int *address{&map.nth_element(211)->second};
	auto it{map.nth_element(210)};
	it = map.erase(it);
	if (map.size() != 499 || it->first != 42 || &map.nth_element(210)->second != address)
	{
		::fast_io::fast_terminate();
	}
	if (map.erase_key(42) != 4 || map.contains(42))
	{
		::fast_io::fast_terminate();
	}
	if (map.lower_bound(99)->first != 99 || map.upper_bound(99) != map.end())
	{
		::fast_io::fast_terminate();
	}
	auto copy{map};
	if (copy.size() != map.size() || copy.nth_element(0)->first != map.nth_element(0)->first)
	{
		::fast_io::fast_terminate();
	}
	map.clear();
	if (!map.is_empty() || map.nth_element_unchecked(0) != map.end())
	{
		::fast_io::fast_terminate();
	}
}
