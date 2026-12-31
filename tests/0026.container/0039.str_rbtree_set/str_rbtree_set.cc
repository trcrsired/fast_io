#include <fast_io.h>
#include <fast_io_dsal/str_rbtree_set.h>
#include <ranges>

int main()
{
	::fast_io::str_rbtree_set set;
	if (!set.insert_key("b") || !set.insert_key("a") || set.insert_key("a"))
	{
		::fast_io::fast_terminate();
	}
	if (set.size() != 2 || *set.begin() != "a" || set.count("b") != 1)
	{
		::fast_io::fast_terminate();
	}
	::std::size_t reverse_count{};
	for (auto const &e : ::std::ranges::reverse_view(set))
	{
		if (reverse_count == 0 && e != "b")
		{
			::fast_io::fast_terminate();
		}
		++reverse_count;
	}
	if (reverse_count != 2 || set.erase_key("a") != 1 || set.contains("a"))
	{
		::fast_io::fast_terminate();
	}
	set.clear();
	if (!set.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
