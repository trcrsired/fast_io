#include <fast_io.h>
#include <fast_io_dsal/rbtree_multimap.h>

int main()
{
	::fast_io::rbtree_multimap<int, int> map;
	::fast_io::zu_rbtree_multimap<int> zu_map;
	zu_map.insert(1, 2zu);
	zu_map.insert(1, 3zu);
	if (zu_map.count(1) != 2)
	{
		::fast_io::fast_terminate();
	}
	constexpr int n{500};
	for (int i{}; i != n; ++i)
	{
		map.insert(i % 100, i);
	}
	if (map.size() != n || map.count(42) != 5)
	{
		::fast_io::fast_terminate();
	}
	auto range{map.equal_range(42)};
	int count{};
	for (auto it{range.first}; it != range.second; ++it)
	{
		if (it->first != 42 || it->second != 42 + count * 100)
		{
			::fast_io::fast_terminate();
		}
		++count;
	}
	if (count != 5)
	{
		::fast_io::fast_terminate();
	}
	auto it{map.find(42)};
	int expected_next{it->second + 100};
	it = map.erase(it);
	if (it == map.end() || it->first != 42 || it->second != expected_next)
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
	if (copy.size() != map.size())
	{
		::fast_io::fast_terminate();
	}
	map.swap(copy);
	map.clear();
	if (!map.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
