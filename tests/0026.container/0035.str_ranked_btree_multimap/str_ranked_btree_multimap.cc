#include <fast_io.h>
#include <fast_io_dsal/str_ranked_btree_multimap.h>

int main()
{
	::fast_io::str_ranked_btree_multimap<int> map;
	for (int i{}; i != 500; ++i)
	{
		char buffer[32];
		auto len{static_cast<::std::size_t>(::std::snprintf(buffer, sizeof(buffer), "k%03d", i % 25))};
		::fast_io::string_view key{buffer, len};
		auto it{map.emplace_key(key, i)};
		if (it == map.end() || it->mapped() != i)
		{
			::fast_io::fast_terminate();
		}
	}
	if (map.size() != 500 || map.count("k007") != 20 || map.nth_element(7 * 20)->key() != "k007")
	{
		::fast_io::fast_terminate();
	}
	for (::std::size_t i{}; i != map.size(); ++i)
	{
		auto it{map.nth_element(i)};
		if (it == map.end() || it->key().size() != 4)
		{
			::fast_io::fast_terminate();
		}
	}
	auto it{map.nth_element(7 * 20)};
	int erased{it->mapped()};
	it = map.erase(it);
	if (it == map.end() || it->key() != "k007" || map.size() != 499)
	{
		::fast_io::fast_terminate();
	}
	if (map.count("k007") != 19 || map.nth_element(7 * 20 - 1)->key() != "k006")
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
	if (map.erase_key("k007") != 19 || map.contains("k007") || map.size() != 480)
	{
		::fast_io::fast_terminate();
	}
	auto copy{map};
	if (copy.size() != map.size() || copy.nth_element(0)->mapped() != map.nth_element(0)->mapped())
	{
		::fast_io::fast_terminate();
	}
	map.clear();
	if (!map.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
