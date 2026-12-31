#include <fast_io.h>
#include <fast_io_dsal/str_rbtree_map.h>
#include <ranges>

int main()
{
	::fast_io::str_rbtree_map<int> map;
	for (int i{}; i != 1000; ++i)
	{
		char buffer[32];
		auto len{static_cast<::std::size_t>(::std::snprintf(buffer, sizeof(buffer), "k%04d", i))};
		if (!map.insert_key(::fast_io::string_view{buffer, len}, i))
		{
			::fast_io::fast_terminate();
		}
	}
	if (map.size() != 1000 || !map.contains("k0500") || map.count("k0500") != 1)
	{
		::fast_io::fast_terminate();
	}
	auto it{map.find("k0500")};
	if (it == map.end() || it->mapped() != 500)
	{
		::fast_io::fast_terminate();
	}
	if (map.insert_key_or_assign("k0500", 7) || it->mapped() != 7)
	{
		::fast_io::fast_terminate();
	}
	::std::size_t reverse_count{};
	for (auto const &e : ::std::ranges::reverse_view(map))
	{
		if (reverse_count == 0 && e.key() != "k0999")
		{
			::fast_io::fast_terminate();
		}
		++reverse_count;
	}
	if (reverse_count != map.size())
	{
		::fast_io::fast_terminate();
	}
	if (map.erase_key("k0500") != 1 || map.contains("k0500"))
	{
		::fast_io::fast_terminate();
	}
	auto copy{map};
	if (copy.size() != map.size() || copy.begin()->key() != map.begin()->key())
	{
		::fast_io::fast_terminate();
	}
	map.clear();
	if (!map.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
