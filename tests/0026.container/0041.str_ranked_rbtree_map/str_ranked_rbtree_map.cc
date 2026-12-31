#include <fast_io.h>
#include <fast_io_dsal/str_ranked_rbtree_map.h>

int main()
{
	::fast_io::str_ranked_rbtree_map<int> map;
	for (int i{}; i != 500; ++i)
	{
		char buffer[32];
		auto len{static_cast<::std::size_t>(::std::snprintf(buffer, sizeof(buffer), "k%04d", i))};
		map.insert_key(::fast_io::string_view{buffer, len}, i);
	}
	for (int i{}; i != 500; ++i)
	{
		char buffer[32];
		auto len{static_cast<::std::size_t>(::std::snprintf(buffer, sizeof(buffer), "k%04d", i))};
		auto it{map.nth_element(static_cast<::std::size_t>(i))};
		if (it == map.end() || it->mapped() != i || it->key() != ::fast_io::string_view{buffer, len})
		{
			::fast_io::fast_terminate();
		}
	}
	for (int i{}; i != 500; i += 2)
	{
		char buffer[32];
		auto len{static_cast<::std::size_t>(::std::snprintf(buffer, sizeof(buffer), "k%04d", i))};
		if (map.erase_key(::fast_io::string_view{buffer, len}) != 1)
		{
			::fast_io::fast_terminate();
		}
	}
	for (::std::size_t i{}; i != map.size(); ++i)
	{
		if (map.nth_element(i)->mapped() != static_cast<int>(i * 2 + 1))
		{
			::fast_io::fast_terminate();
		}
	}
	map.clear();
	if (!map.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
