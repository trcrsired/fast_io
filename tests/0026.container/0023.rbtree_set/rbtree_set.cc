#include <fast_io.h>
#include <fast_io_dsal/rbtree_set.h>

int main()
{
	::fast_io::rbtree_set<int> set;
	::fast_io::zu_rbtree_set zu_set;
	zu_set.insert(7zu);
	if (!zu_set.contains(7zu))
	{
		::fast_io::fast_terminate();
	}
	constexpr int n{2000};
	for (int i{}; i != n; ++i)
	{
		if (!set.insert((i * 37) % n) || set.insert((i * 37) % n))
		{
			::fast_io::fast_terminate();
		}
	}
	if (set.size() != n || !set.contains(0) || set.contains(n))
	{
		::fast_io::fast_terminate();
	}
	const int *address{&*set.find(101)};
	for (int i{}; i != 1000; ++i)
	{
		set.insert(n + i);
	}
	for (int i{}; i != n; i += 2)
	{
		if (set.erase_key(i) != 1)
		{
			::fast_io::fast_terminate();
		}
	}
	if (&*set.find(101) != address || set.find(100) != set.end())
	{
		::fast_io::fast_terminate();
	}
	auto it{set.find(101)};
	it = set.erase(it);
	if (set.contains(101) || *it != 103)
	{
		::fast_io::fast_terminate();
	}
	auto first{set.begin()};
	auto last{set.find(151)};
	set.erase(first, last);
	if (set.contains(1) || set.contains(3) || !set.contains(151))
	{
		::fast_io::fast_terminate();
	}
	auto copy{set};
	if (copy.size() != set.size() || copy.begin() == copy.end() || *copy.begin() != *set.begin())
	{
		::fast_io::fast_terminate();
	}
	set.swap(copy);
	if (set.size() != copy.size())
	{
		::fast_io::fast_terminate();
	}
	set.clear();
	if (!set.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
