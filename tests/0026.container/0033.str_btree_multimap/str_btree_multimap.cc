#include <cstdio>
#include <fast_io.h>
#include <fast_io_dsal/str_btree_multimap.h>

int main()
{
	::fast_io::str_btree_multimap<int> map;
	for (int i{}; i != 1000; ++i)
	{
		char buffer[32];
		auto len{static_cast<::std::size_t>(::std::snprintf(buffer, sizeof(buffer), "k%03d", (i * 37) % 100))};
		auto it{map.emplace_key(::fast_io::string_view{buffer, len}, i)};
		if (it == map.end() || it->mapped() != i)
		{
			::fast_io::fast_terminate();
		}
	}
	if (map.size() != 1000 || map.count("k007") != 10)
	{
		::fast_io::fast_terminate();
	}
	auto range{map.equal_range("k007")};
	int count{};
	int previous{-1};
	for (auto it{range.first}; it != range.second; ++it)
	{
		if (it->key() != "k007" || (previous != -1 && it->mapped() != previous + 100))
		{
			::fast_io::fast_terminate();
		}
		previous = it->mapped();
		++count;
	}
	if (count != 10)
	{
		::fast_io::fast_terminate();
	}
	auto it{map.find("k007")};
	int erased{it->mapped()};
	it = map.erase(it);
	if (it == map.end() || it->key() != "k007" || map.size() != 999)
	{
		::fast_io::fast_terminate();
	}
	for (auto scan{map.equal_range("k007").first}; scan != map.equal_range("k007").second; ++scan)
	{
		if (scan->mapped() == erased)
		{
			::fast_io::fast_terminate();
		}
	}
	if (map.erase_key("k007") != 9 || map.contains("k007") || map.size() != 990)
	{
		::fast_io::fast_terminate();
	}
	auto copy{map};
	if (copy.size() != map.size() || copy.begin()->key() != map.begin()->key())
	{
		::fast_io::fast_terminate();
	}
	auto last{map.find("k030")};
	if (last == map.end())
	{
		::fast_io::fast_terminate();
	}
	map.erase(map.begin(), last);
	if (map.is_empty() || map.begin()->key() != "k030")
	{
		::fast_io::fast_terminate();
	}
	map.clear();
	if (!map.is_empty() || map.size() != 0)
	{
		::fast_io::fast_terminate();
	}
}
