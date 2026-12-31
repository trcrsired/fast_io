#include <fast_io.h>
#include <fast_io_dsal/str_btree_multiset.h>

int main()
{
	::fast_io::str_btree_multiset set;
	for (int i{}; i != 1000; ++i)
	{
		char buffer[32];
		auto len{static_cast<::std::size_t>(::std::snprintf(buffer, sizeof(buffer), "k%03d", (i * 37) % 100))};
		::fast_io::string_view key{buffer, len};
		auto it{set.insert_key(key)};
		if (it == set.end() || *it != key)
		{
			::fast_io::fast_terminate();
		}
	}
	if (set.size() != 1000 || set.count("k007") != 10)
	{
		::fast_io::fast_terminate();
	}
	auto it{set.find("k007")};
	auto next{it};
	++next;
	::fast_io::string_view next_key{*next};
	it = set.erase(it);
	if (it == set.end() || *it != next_key || set.size() != 999)
	{
		::fast_io::fast_terminate();
	}
	if (set.erase_key("k007") != 9 || set.contains("k007") || set.size() != 990)
	{
		::fast_io::fast_terminate();
	}
	auto copy{set};
	if (copy.size() != set.size())
	{
		::fast_io::fast_terminate();
	}
	auto last{set.find("k030")};
	set.erase(set.begin(), last);
	if (set.front() != "k030")
	{
		::fast_io::fast_terminate();
	}
	set.clear();
	if (!set.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
