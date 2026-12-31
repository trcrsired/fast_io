#include <fast_io.h>
#include <fast_io_dsal/str_rbtree_multimap.h>
#include <ranges>

int main()
{
	::fast_io::str_rbtree_multimap<int> map;
	for (int i{}; i != 1000; ++i)
	{
		char buffer[32];
		auto len{static_cast<::std::size_t>(::std::snprintf(buffer, sizeof(buffer), "k%03d", i % 10))};
		auto it{map.insert_key(::fast_io::string_view{buffer, len}, i)};
		if (it == map.end() || it->mapped() != i)
		{
			::fast_io::fast_terminate();
		}
	}
	if (map.size() != 1000 || map.count("k007") != 100)
	{
		::fast_io::fast_terminate();
	}
	auto range{map.equal_range("k007")};
	int count{};
	int previous{-1};
	for (auto it{range.first}; it != range.second; ++it)
	{
		if (it->key() != "k007" || (previous != -1 && it->mapped() != previous + 10))
		{
			::fast_io::fast_terminate();
		}
		previous = it->mapped();
		++count;
	}
	if (count != 100)
	{
		::fast_io::fast_terminate();
	}
	auto it{map.find("k007")};
	int erased{it->mapped()};
	it = map.erase(it);
	if (it == map.end() || it->mapped() != erased + 10 || map.size() != 999)
	{
		::fast_io::fast_terminate();
	}
	if (map.erase_key("k007") != 99 || map.contains("k007"))
	{
		::fast_io::fast_terminate();
	}
	::std::size_t reverse_count{};
	for (auto const &e : ::std::ranges::reverse_view(map))
	{
		(void)e;
		++reverse_count;
	}
	if (reverse_count != map.size())
	{
		::fast_io::fast_terminate();
	}
	map.clear();
	if (!map.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
