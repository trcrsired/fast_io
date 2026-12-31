#include <fast_io.h>
#include <fast_io_dsal/rbtree_map.h>

int main()
{
	::fast_io::rbtree_map<int, int> map;
	::fast_io::zu_rbtree_map<int> zu_map;
	zu_map.insert(1, 2zu);
	if (zu_map.find(1)->second != 2zu)
	{
		::fast_io::fast_terminate();
	}
	if (!map.is_empty() || map.size() != 0)
	{
		::fast_io::fast_terminate();
	}
	constexpr int n{2000};
	for (int i{}; i != n; ++i)
	{
		if (!map.insert(i, i * 3) || map.insert(i, 42))
		{
			::fast_io::fast_terminate();
		}
	}
	if (map.size() != n || !map.is_not_found(map.find(n + 1)))
	{
		::fast_io::fast_terminate();
	}
	{
		auto back{map.end()};
		--back;
		if (back == map.end() || back->first != n - 1)
		{
			::fast_io::fast_terminate();
		}
		::std::size_t reverse_count{};
		for (auto const &e : ::std::ranges::reverse_view(map))
		{
			(void)e;
			++reverse_count;
		}
		if (reverse_count != map.size())
		{
			::fast_io::fast_terminate();
		}
	}
	// Node addresses must remain stable across insertions, rotations and erasures.
	auto *first_node{&map.find(101)->second};
	for (int i{n}; i != n + 1000; ++i)
	{
		map.insert(i, i);
	}
	for (int i{}; i != n; i += 2)
	{
		if (map.erase_key(i) != 1)
		{
			::fast_io::fast_terminate();
		}
	}
	if (&map.find(101)->second != first_node || map.find(101)->second != 303)
	{
		::fast_io::fast_terminate();
	}
	(void)first_node;
	if (map.insert_or_assign(101, 999) || map.find(101)->second != 999)
	{
		::fast_io::fast_terminate();
	}
	if (map.insert_or_assign(101, 1000) || map.find(101)->second != 1000)
	{
		::fast_io::fast_terminate();
	}
	if (!map.emplace(200, 5) || map.find(200)->second != 5)
	{
		::fast_io::fast_terminate();
	}
	if (map.emplace(200, 7) || map.find(200)->second != 5)
	{
		::fast_io::fast_terminate();
	}
	auto lb{map.lower_bound(151)};
	auto ub{map.upper_bound(151)};
	if (lb == map.end() || lb->first != 151 || ub == map.end() || ub->first != 153)
	{
		::fast_io::fast_terminate();
	}
	auto [eq_begin, eq_end]{map.equal_range(151)};
	if (eq_begin == map.end() || eq_begin->first != 151 || eq_end == map.end() || eq_end->first != 153)
	{
		::fast_io::fast_terminate();
	}
	auto it{map.find(151)};
	::fast_io::zu_rbtree_map<int> copy{zu_map};
	auto moved{::std::move(copy)};
	if (moved.size() != 1 || !moved.contains(1))
	{
		::fast_io::fast_terminate();
	}
	it = map.erase(it);
	if (map.contains(151) || it->first != 153)
	{
		::fast_io::fast_terminate();
	}
	auto last{map.end()};
	map.erase(map.begin(), last);
	if (!map.is_empty())
	{
		::fast_io::fast_terminate();
	}
}
