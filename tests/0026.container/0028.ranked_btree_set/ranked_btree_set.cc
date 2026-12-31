#include <fast_io.h>
#include <fast_io_dsal/ranked_btree_set.h>

int main()
{
	::fast_io::ranked_btree_set<int> set;
	::fast_io::zu_ranked_btree_set zu_set;
	zu_set.insert(5zu);
	if (*zu_set.nth_element(0) != 5zu)
	{
		::fast_io::fast_terminate();
	}
	constexpr int n{1200};
	for (int i{}; i != n; ++i)
	{
		if (!set.insert((i * 37) % n) || set.insert((i * 37) % n))
		{
			::fast_io::fast_terminate();
		}
	}
	for (int i{}; i != n; ++i)
	{
		if (*set.nth_element(static_cast<::std::size_t>(i)) != i)
		{
			::fast_io::fast_terminate();
		}
	}
	for (int i{}; i != n; i += 2)
	{
		if (set.erase_key(i) != 1)
		{
			::fast_io::fast_terminate();
		}
	}
	for (::std::size_t i{}; i != set.size(); ++i)
	{
		if (*set.nth_element(i) != static_cast<int>(i * 2 + 1))
		{
			::fast_io::fast_terminate();
		}
	}
	auto it{set.nth_element(10)};
	int key{*it};
	it = set.erase(it);
	if (set.contains(key) || *set.nth_element(10) != key + 2)
	{
		::fast_io::fast_terminate();
	}
	auto first{set.begin()};
	auto last{set.find(201)};
	first = set.erase(first, last);
	if (first == set.end() || *first != 201 || set.contains(1))
	{
		::fast_io::fast_terminate();
	}
	set.clear();
	if (!set.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
