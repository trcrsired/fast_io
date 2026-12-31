#include <fast_io.h>
#include <fast_io_dsal/ranked_rbtree_map.h>
#include <fast_io_dsal/vector.h>

int main()
{
	::fast_io::ranked_rbtree_map<int, int> map;
	::fast_io::zu_ranked_rbtree_map<int> zu_map;
	zu_map.insert(3, 9zu);
	if (zu_map.nth_element(0)->second != 9zu)
	{
		::fast_io::fast_terminate();
	}
	constexpr int n{1500};
	for (int i{}; i != n; ++i)
	{
		map.insert((i * 7919) % n, i);
	}
	if (map.size() != n)
	{
		::fast_io::fast_terminate();
	}
	for (int i{}; i != n; ++i)
	{
		auto it{map.nth_element(static_cast<::std::size_t>(i))};
		if (it == map.end() || it->first != i)
		{
			::fast_io::fast_terminate();
		}
	}
	const int *address{&map.nth_element(501)->second};
	for (int i{}; i != n; i += 2)
	{
		if (map.erase_key(i) != 1)
		{
			::fast_io::fast_terminate();
		}
	}
	if (map.size() != n / 2 || &map.nth_element(250)->second != address)
	{
		::fast_io::fast_terminate();
	}
	for (::std::size_t i{}; i != map.size(); ++i)
	{
		auto it{map.nth_element(i)};
		if (it->first != static_cast<int>(i * 2 + 1))
		{
			::fast_io::fast_terminate();
		}
	}
	auto it{map.nth_element(10)};
	int key{it->first};
	it = map.erase(it);
	if (map.contains(key) || map.nth_element(10)->first != key + 2)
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
