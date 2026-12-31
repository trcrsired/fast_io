#include <fast_io.h>
#include <fast_io_dsal/str_ranked_rbtree_multiset.h>

int main()
{
	::fast_io::str_ranked_rbtree_multiset set;
	set.insert_key("b");
	set.insert_key("a");
	set.insert_key("a");
	if (set.size() != 3 || *set.nth_element(0) != "a" || *set.nth_element(1) != "a" || *set.nth_element(2) != "b")
	{
		::fast_io::fast_terminate();
	}
	if (set.erase_key("a") != 2 || set.size() != 1 || *set.nth_element(0) != "b")
	{
		::fast_io::fast_terminate();
	}
	set.clear();
	if (!set.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
