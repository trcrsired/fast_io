#include <fast_io.h>
#include <fast_io_dsal/str_ranked_rbtree_set.h>

int main()
{
	::fast_io::str_ranked_rbtree_set set;
	set.insert_key("b");
	set.insert_key("a");
	set.insert_key("c");
	if (*set.nth_element(0) != "a" || *set.nth_element(1) != "b" || *set.nth_element(2) != "c")
	{
		::fast_io::fast_terminate();
	}
	if (set.erase_key("b") != 1 || *set.nth_element(1) != "c")
	{
		::fast_io::fast_terminate();
	}
	set.clear();
	if (!set.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
