#include <fast_io.h>
#include <fast_io_dsal/btree_map.h>
#include <fast_io_dsal/btree_multimap.h>
#include <fast_io_dsal/btree_multiset.h>
#include <fast_io_dsal/rbtree_map.h>
#include <fast_io_dsal/rbtree_multimap.h>
#include <fast_io_dsal/rbtree_multiset.h>
#include <fast_io_dsal/rbtree_set.h>
#include <fast_io_dsal/ranked_btree_map.h>
#include <fast_io_dsal/ranked_btree_multimap.h>
#include <fast_io_dsal/ranked_btree_multiset.h>
#include <fast_io_dsal/ranked_btree_set.h>
#include <fast_io_dsal/ranked_rbtree_map.h>
#include <fast_io_dsal/ranked_rbtree_multimap.h>
#include <fast_io_dsal/ranked_rbtree_multiset.h>
#include <fast_io_dsal/ranked_rbtree_set.h>

#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <cstdio>
#include <type_traits>

namespace
{

struct pool_allocator
{
	struct handle_type
	{
		::std::size_t pool;
	};
	static inline ::std::size_t live[4]{};
	static inline void *handle_allocate_die(handle_type h, ::std::size_t n) noexcept
	{
		void *p{::std::malloc(n ? n : 1)};
		if (p != nullptr)
		{
			++live[h.pool];
		}
		return p;
	}
	static inline void *handle_allocate_try(handle_type h, ::std::size_t n) noexcept(false)
	{
		return handle_allocate_die(h, n);
	}
	static inline void *handle_allocate_zero_die(handle_type h, ::std::size_t n) noexcept
	{
		void *p{::std::calloc(1, n ? n : 1)};
		if (p != nullptr)
		{
			++live[h.pool];
		}
		return p;
	}
	static inline void *handle_allocate_zero_try(handle_type h, ::std::size_t n) noexcept(false)
	{
		return handle_allocate_zero_die(h, n);
	}
	static inline void handle_deallocate_n(handle_type h, void *p, ::std::size_t) noexcept
	{
		if (p != nullptr)
		{
			--live[h.pool];
		}
		::std::free(p);
	}
};

using pool_adapter = ::fast_io::generic_allocator_adapter<pool_allocator>;

struct descending
{
	int bias;
	constexpr auto compare(int a, int b) const noexcept
	{
		return (b + bias) <=> (a + bias);
	}
	constexpr bool equal(int a, int b) const noexcept
	{
		return a == b;
	}
};

struct abs_compare
{
	static constexpr auto compare(int a, int b) noexcept
	{
		int aa{a < 0 ? -a : a};
		int bb{b < 0 ? -b : b};
		return aa <=> bb;
	}
	static constexpr bool equal(int a, int b) noexcept
	{
		return (a < 0 ? -a : a) == (b < 0 ? -b : b);
	}
};

template <typename Map, typename Cmp>
void test_map(Cmp const &cmp, bool use_handle)
{
	using handle_type = typename Map::handle_type;
	Map m{handle_type{0}, cmp};
	Map plain{handle_type{1}, cmp};
	assert(m.is_empty() && plain.is_empty());
	for (int i{}; i != 100; ++i)
	{
		assert(m.insert(i, i * 2));
		assert(plain.insert(i, i));
	}
	assert(m.size() == 100);
	assert(pool_allocator::live[0] > 0 && pool_allocator::live[1] > 0);
	int prev{101};
	for (auto const &e : m)
	{
		assert(e.first < prev);
		prev = e.first;
		assert(e.second == e.first * 2);
	}
	assert(m.find(42)->second == 84);
	assert(m.contains(7) && !m.contains(100));
	Map copy{m};
	assert(copy.size() == 100 && copy.find(42)->second == 84);
	Map moved{::std::move(copy)};
	assert(moved.size() == 100 && copy.is_empty());
	Map assigned{handle_type{2}, cmp};
	assigned = m;
	assert(assigned.size() == 100);
	assigned = ::std::move(moved);
	assert(assigned.size() == 100 && moved.is_empty());
	::fast_io::algorithms::swap(m, plain);
	assert(m.size() == 100 && plain.size() == 100 && m.find(3)->second == 3);
	Map other{handle_type{1}, cmp};
	m.swap(other);
	assert(other.size() == 100 && m.is_empty());
	::fast_io::algorithms::swap(m, other);
	assert(m.size() == 100 && other.is_empty());
	assert(m.erase_key(10) == 1 && !m.contains(10));
	assert(m.erase_key(10) == 0);
	(void)use_handle;
	(void)cmp;
}

template <typename Set, typename Cmp>
void test_set(Cmp const &cmp)
{
	using handle_type = typename Set::handle_type;
	Set s{handle_type{0}, cmp};
	for (int i{}; i != 100; ++i)
	{
		assert(s.insert(i));
	}
	assert(s.size() == 100);
	assert(s.contains(42) && !s.contains(100));
	int prev{101};
	for (auto v : s)
	{
		assert(v < prev);
		prev = v;
	}
	Set c{s};
	assert(c.size() == 100 && c.contains(42));
	Set a{handle_type{1}, cmp};
	a = s;
	assert(a.size() == 100);
	::fast_io::algorithms::swap(a, s);
	assert(a.size() == 100 && s.size() == 100);
	assert(a.erase_key(10) == 1 && !a.contains(10));
}

template <typename MultiMap, typename Cmp>
void test_multimap(Cmp const &cmp)
{
	using handle_type = typename MultiMap::handle_type;
	MultiMap m{handle_type{0}, cmp};
	for (int i{}; i != 60; ++i)
	{
		(void)m.insert(i % 20, i);
	}
	assert(m.size() == 60);
	assert(m.count(3) == 3);
	auto range{m.equal_range(3)};
	for (auto it{range.first}; it != range.second; ++it)
	{
		assert(it->first == 3);
	}
	assert(m.erase_key(3) == 3);
	assert(m.count(3) == 0);
	MultiMap c{m};
	assert(c.size() == 57);
	MultiMap a{handle_type{1}, cmp};
	a = m;
	assert(a.size() == 57);
	m.swap(a);
	assert(m.size() == 57 && a.size() == 57);
}

template <typename MultiSet, typename Cmp>
void test_multiset(Cmp const &cmp)
{
	using handle_type = typename MultiSet::handle_type;
	MultiSet s{handle_type{0}, cmp};
	for (int i{}; i != 60; ++i)
	{
		(void)s.insert(i % 20);
	}
	assert(s.size() == 60 && s.count(3) == 3);
	assert(s.erase_key(3) == 3 && s.count(3) == 0);
	MultiSet c{s};
	assert(c.size() == 57);
	MultiSet a{handle_type{1}, cmp};
	a = s;
	::fast_io::algorithms::swap(a, s);
	assert(a.size() == 57 && s.size() == 57);
}

template <typename Map>
void test_static_map()
{
	Map m{};
	m.insert(3, 1);
	m.insert(-3, 2);
	assert(m.size() == 1);
	assert(m.find(-3)->second == 1);
	assert(m.find(3) == m.find(-3));
	m.insert(2, 3);
	m.insert(-5, 4);
	assert(m.size() == 3);
	int prev{};
	for (auto const &e : m)
	{
		int v{e.first < 0 ? -e.first : e.first};
		assert(v > prev);
		prev = v;
	}
}

} // namespace

using desc = descending;
using alloc = pool_adapter;

using map1 = ::fast_io::containers::basic_rbtree_map<int, int, desc, alloc>;
using map2 = ::fast_io::containers::basic_ranked_rbtree_map<int, int, desc, alloc>;
using map3 = ::fast_io::containers::basic_btree_map<int, int, desc, alloc>;
using map4 = ::fast_io::containers::basic_ranked_btree_map<int, int, desc, alloc>;
using mm1 = ::fast_io::containers::basic_rbtree_multimap<int, int, desc, alloc>;
using mm2 = ::fast_io::containers::basic_ranked_rbtree_multimap<int, int, desc, alloc>;
using mm3 = ::fast_io::containers::basic_btree_multimap<int, int, desc, alloc>;
using mm4 = ::fast_io::containers::basic_ranked_btree_multimap<int, int, desc, alloc>;
using set1 = ::fast_io::containers::basic_rbtree_set<int, desc, alloc>;
using set2 = ::fast_io::containers::basic_ranked_rbtree_set<int, desc, alloc>;
using set3 = ::fast_io::containers::basic_btree_multiset<int, desc, alloc>;
using set4 = ::fast_io::containers::basic_ranked_btree_set<int, desc, alloc>;
using set5 = ::fast_io::containers::basic_ranked_btree_multiset<int, desc, alloc>;
using ms1 = ::fast_io::containers::basic_rbtree_multiset<int, desc, alloc>;
using ms2 = ::fast_io::containers::basic_ranked_rbtree_multiset<int, desc, alloc>;

static_assert(!::std::is_default_constructible_v<map1>);
static_assert(!::std::is_constructible_v<map1, map1::handle_type>);
static_assert(::std::is_constructible_v<map1, map1::handle_type, desc>);
static_assert(!::std::is_constructible_v<map1, desc>);
static_assert(::fast_io::containers::basic_rbtree_map<int, int, desc, ::fast_io::native_global_allocator>::alloc_with_status == false);
static_assert(::std::is_constructible_v<::fast_io::containers::basic_rbtree_map<int, int, desc>, desc>);
static_assert(::std::is_default_constructible_v<::fast_io::containers::basic_rbtree_map<int, int, abs_compare>>);
static_assert(::fast_io::containers::basic_rbtree_map<int, int, abs_compare>::comparator_with_status == false);

int main()
{
	desc cmp{0};
	test_map<map1>(cmp, true);
	test_map<map2>(cmp, true);
	test_map<map3>(cmp, true);
	test_map<map4>(cmp, true);
	test_set<set1>(cmp);
	test_set<::fast_io::containers::basic_ranked_rbtree_set<int, desc, alloc>>(cmp);
	test_set<set4>(cmp);
	test_multimap<mm1>(cmp);
	test_multimap<mm2>(cmp);
	test_multimap<mm3>(cmp);
	test_multimap<mm4>(cmp);
	test_multiset<ms1>(cmp);
	test_multiset<ms2>(cmp);
	test_multiset<::fast_io::containers::basic_btree_multiset<int, desc, alloc>>(cmp);
	test_multiset<set5>(cmp);
	test_static_map<::fast_io::containers::basic_rbtree_map<int, int, abs_compare>>();
	test_static_map<::fast_io::containers::basic_ranked_rbtree_map<int, int, abs_compare>>();
	test_static_map<::fast_io::containers::basic_btree_map<int, int, abs_compare>>();
	test_static_map<::fast_io::containers::basic_ranked_btree_map<int, int, abs_compare>>();
	assert(pool_allocator::live[0] == 0 && pool_allocator::live[1] == 0 && pool_allocator::live[2] == 0);
	return 0;
}
