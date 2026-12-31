#include <fast_io.h>
#include <fast_io_dsal/str_rbtree_multiset.h>

int main()
{
	::fast_io::str_rbtree_multiset set;
	set.insert_key("b");
	set.insert_key("a");
	set.insert_key("a");
	if (set.size() != 3 || set.count("a") != 2 || *set.begin() != "a")
	{
		::fast_io::fast_terminate();
	}
	auto range{set.equal_range("a")};
	int count{};
	for (auto it{range.first}; it != range.second; ++it)
	{
		if (*it != "a")
		{
			::fast_io::fast_terminate();
		}
		++count;
	}
	if (count != 2 || set.erase_key("a") != 2 || set.contains("a") || set.size() != 1)
	{
		::fast_io::fast_terminate();
	}
	set.clear();
	if (!set.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
