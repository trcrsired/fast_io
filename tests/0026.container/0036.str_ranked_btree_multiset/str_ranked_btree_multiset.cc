#include <fast_io.h>
#include <fast_io_dsal/str_ranked_btree_multiset.h>

int main()
{
	::fast_io::str_ranked_btree_multiset set;
	for (int i{}; i != 500; ++i)
	{
		char buffer[32];
		auto len{static_cast<::std::size_t>(::std::snprintf(buffer, sizeof(buffer), "k%03d", i % 25))};
		::fast_io::string_view key{buffer, len};
		auto it{set.insert_key(key)};
		if (it == set.end() || *it != key)
		{
			::fast_io::fast_terminate();
		}
	}
	if (set.size() != 500 || set.count("k007") != 20 || *set.nth_element(7 * 20) != "k007")
	{
		::fast_io::fast_terminate();
	}
	for (::std::size_t i{}; i != set.size(); ++i)
	{
		if (set.nth_element(i) == set.end())
		{
			::fast_io::fast_terminate();
		}
	}
	auto it{set.nth_element(7 * 20)};
	auto next{it};
	++next;
	::fast_io::string_view next_key{*next};
	it = set.erase(it);
	if (it == set.end() || *it != next_key || set.size() != 499 || set.count("k007") != 19)
	{
		::fast_io::fast_terminate();
	}
	if (set.erase_key("k007") != 19 || set.contains("k007") || set.size() != 480)
	{
		::fast_io::fast_terminate();
	}
	auto copy{set};
	if (copy.size() != set.size() || *copy.nth_element(100) != *set.nth_element(100))
	{
		::fast_io::fast_terminate();
	}
	set.clear();
	if (!set.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
