#include <fast_io.h>
#include <fast_io_dsal/btree_map.h>
#include <fast_io_dsal/rbtree_map.h>
#include <fast_io_dsal/btree_multiset.h>
#include <fast_io_dsal/rbtree_set.h>
#include <cassert>

int main()
{
	{
		::fast_io::btree_map<int, int> a, b;
		a.insert(1, 10);
		b.insert(2, 20);
		::fast_io::algorithms::swap(a, b);
		assert(a.find(2) != a.end() && b.find(1) != b.end());
	}
	{
		::fast_io::rbtree_map<int, int> a, b;
		a.insert(1, 10);
		b.insert(2, 20);
		::fast_io::algorithms::swap(a, b);
		assert(a.find(2) != a.end() && b.find(1) != b.end());
	}
	{
		::fast_io::btree_multiset<int> a, b;
		a.insert(1);
		b.insert(2);
		::fast_io::algorithms::swap(a, b);
		assert(a.contains(2) && b.contains(1));
	}
	{
		::fast_io::rbtree_set<int> a, b;
		a.insert(1);
		b.insert(2);
		a.swap(b);
		assert(a.contains(2) && b.contains(1));
	}
	return 0;
}
