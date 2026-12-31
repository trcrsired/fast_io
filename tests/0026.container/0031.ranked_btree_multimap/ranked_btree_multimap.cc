#include <fast_io.h>
#include <fast_io_dsal/ranked_btree_multimap.h>

int main()
{
	::fast_io::ranked_btree_multimap<int, int> map;
	::fast_io::zu_ranked_btree_multimap<int> zu_map;
	zu_map.insert(1, 2zu);
	zu_map.insert(1, 3zu);
	if (zu_map.size() != 2 || zu_map.nth_element(0)->second != 2zu || zu_map.nth_element(1)->second != 3zu)
	{
		::fast_io::fast_terminate();
	}
	for (int i{}; i != 2000; ++i)
	{
		map.insert(i % 100, i);
	}
	if (map.size() != 2000 || map.count(42) != 20)
	{
		::fast_io::fast_terminate();
	}
	for (::std::size_t i{}; i != map.size(); ++i)
	{
		auto it{map.nth_element(i)};
		if (it == map.end() || it->first != static_cast<int>(i / 20))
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
	if (expected != 2042)
	{
		::fast_io::fast_terminate();
	}
	auto it{map.nth_element(840)};
	if (it->first != 42 || it->second != 42)
	{
		::fast_io::fast_terminate();
	}
	it = map.erase(it);
	if (it == map.end() || it->first != 42 || it->second != 142 || map.size() != 1999)
	{
		::fast_io::fast_terminate();
	}
	if (map.erase_key(42) != 19 || map.contains(42))
	{
		::fast_io::fast_terminate();
	}
	for (::std::size_t i{}; i != map.size(); ++i)
	{
		auto ni{map.nth_element(i)};
		auto expected_key{i < 840u ? static_cast<int>(i / 20) : static_cast<int>((i + 20) / 20)};
		if (ni->first != expected_key)
		{
			::fast_io::fast_terminate();
		}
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
