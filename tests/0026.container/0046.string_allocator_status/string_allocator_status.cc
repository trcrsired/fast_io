#include <fast_io.h>
#include <fast_io_dsal/str_rbtree_map.h>
#include <fast_io_dsal/str_rbtree_set.h>
#include <fast_io_dsal/str_rbtree_multimap.h>
#include <fast_io_dsal/str_rbtree_multiset.h>
#include <fast_io_dsal/str_ranked_rbtree_map.h>
#include <fast_io_dsal/str_ranked_rbtree_set.h>
#include <fast_io_dsal/str_ranked_rbtree_multimap.h>
#include <fast_io_dsal/str_ranked_rbtree_multiset.h>
#include <fast_io_dsal/str_btree_map.h>
#include <fast_io_dsal/str_btree_set.h>
#include <fast_io_dsal/str_btree_multimap.h>
#include <fast_io_dsal/str_btree_multiset.h>
#include <fast_io_dsal/str_ranked_btree_map.h>
#include <fast_io_dsal/str_ranked_btree_set.h>
#include <fast_io_dsal/str_ranked_btree_multimap.h>
#include <fast_io_dsal/str_ranked_btree_multiset.h>

#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <cstdio>
#include <utility>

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

void make_key(char *buf, int i) noexcept
{
	::std::snprintf(buf, 16, "k%04d", i);
}

template <typename C>
::std::size_t count_elements(C const &c)
{
	::std::size_t n{};
	for (auto it{c.cbegin()}; it != c.cend(); ++it)
	{
		++n;
	}
	return n;
}

template <typename Map>
void test_map()
{
	using handle_type = typename Map::handle_type;
	using sv_type = typename Map::string_view_type;
	{
		Map m{handle_type{0}};
		Map plain{handle_type{1}};
		char buf[16];
		for (int i{}; i != 200; ++i)
		{
			make_key(buf, i);
			assert(m.insert_key(sv_type{buf}, i * 2));
			make_key(buf, i);
			assert(plain.insert_key(sv_type{buf}, i));
		}
		assert(count_elements(m) == 200 && count_elements(plain) == 200);
		assert(pool_allocator::live[0] > 0 && pool_allocator::live[1] > 0);
		make_key(buf, 42);
		assert(m.find(sv_type{buf})->mapped() == 84);
		make_key(buf, 7);
		assert(m.contains(sv_type{buf}));
		Map copy{m};
		assert(count_elements(copy) == 200);
		make_key(buf, 42);
		assert(copy.find(sv_type{buf})->mapped() == 84);
		Map moved{::std::move(copy)};
		assert(count_elements(moved) == 200 && copy.is_empty());
		Map assigned{handle_type{2}};
		assigned = m;
		assert(count_elements(assigned) == 200);
		assigned = ::std::move(moved);
		assert(count_elements(assigned) == 200 && moved.is_empty());
		::fast_io::algorithms::swap(m, plain);
		make_key(buf, 3);
		assert(m.find(sv_type{buf})->mapped() == 3);
		Map other{handle_type{1}};
		m.swap(other);
		assert(count_elements(other) == 200 && m.is_empty());
		::fast_io::algorithms::swap(m, other);
		make_key(buf, 10);
		assert(m.erase_key(sv_type{buf}) == 1);
		make_key(buf, 10);
		assert(m.erase_key(sv_type{buf}) == 0);
		m.clear();
		assert(m.is_empty());
	}
	assert(pool_allocator::live[0] == 0 && pool_allocator::live[1] == 0 && pool_allocator::live[2] == 0);
}

template <typename MultiMap>
void test_multimap()
{
	using handle_type = typename MultiMap::handle_type;
	using sv_type = typename MultiMap::string_view_type;
	{
		MultiMap m{handle_type{0}};
		char buf[16];
		for (int i{}; i != 60; ++i)
		{
			make_key(buf, i % 20);
			(void)m.insert_key(sv_type{buf}, i);
		}
		make_key(buf, 3);
		assert(m.count(sv_type{buf}) == 3);
		assert(m.erase_key(sv_type{buf}) == 3);
		make_key(buf, 3);
		assert(m.count(sv_type{buf}) == 0);
		MultiMap copy{m};
		assert(count_elements(copy) == 57);
		MultiMap assigned{handle_type{1}};
		assigned = m;
		assert(count_elements(assigned) == 57);
		m.swap(assigned);
		assert(count_elements(m) == 57 && count_elements(assigned) == 57);
		m.clear();
		assert(m.is_empty());
	}
	assert(pool_allocator::live[0] == 0 && pool_allocator::live[1] == 0);
}

template <typename Set>
void test_set()
{
	using handle_type = typename Set::handle_type;
	using sv_type = typename Set::string_view_type;
	{
		Set s{handle_type{0}};
		char buf[16];
		for (int i{}; i != 200; ++i)
		{
			make_key(buf, i);
			assert(s.insert_key(sv_type{buf}));
		}
		assert(count_elements(s) == 200);
		make_key(buf, 42);
		assert(s.contains(sv_type{buf}));
		Set copy{s};
		assert(count_elements(copy) == 200);
		Set assigned{handle_type{1}};
		assigned = s;
		assert(count_elements(assigned) == 200);
		::fast_io::algorithms::swap(assigned, s);
		assert(count_elements(assigned) == 200 && count_elements(s) == 200);
		make_key(buf, 10);
		assert(s.erase_key(sv_type{buf}) == 1);
		make_key(buf, 10);
		assert(s.erase_key(sv_type{buf}) == 0);
		s.clear();
		assert(s.is_empty());
	}
	assert(pool_allocator::live[0] == 0 && pool_allocator::live[1] == 0);
}

template <typename MultiSet>
void test_multiset()
{
	using handle_type = typename MultiSet::handle_type;
	using sv_type = typename MultiSet::string_view_type;
	{
		MultiSet s{handle_type{0}};
		char buf[16];
		for (int i{}; i != 60; ++i)
		{
			make_key(buf, i % 20);
			(void)s.insert_key(sv_type{buf});
		}
		make_key(buf, 3);
		assert(s.count(sv_type{buf}) == 3);
		assert(s.erase_key(sv_type{buf}) == 3);
		make_key(buf, 3);
		assert(s.count(sv_type{buf}) == 0);
		MultiSet copy{s};
		assert(count_elements(copy) == 57);
		MultiSet assigned{handle_type{1}};
		assigned = s;
		assert(count_elements(assigned) == 57);
		s.swap(assigned);
		assert(count_elements(s) == 57 && count_elements(assigned) == 57);
		s.clear();
		assert(s.is_empty());
	}
	assert(pool_allocator::live[0] == 0 && pool_allocator::live[1] == 0);
}

} // namespace

using alloc = pool_adapter;

using str_map_1 = ::fast_io::containers::basic_str_rbtree_map<char, int, alloc>;
using str_map_2 = ::fast_io::containers::basic_str_ranked_rbtree_map<char, int, alloc>;
using str_map_3 = ::fast_io::containers::basic_str_btree_map<char, int, alloc>;
using str_map_4 = ::fast_io::containers::basic_str_ranked_btree_map<char, int, alloc>;
using str_set_1 = ::fast_io::containers::basic_str_rbtree_set<char, alloc>;
using str_set_2 = ::fast_io::containers::basic_str_ranked_rbtree_set<char, alloc>;
using str_set_3 = ::fast_io::containers::basic_str_btree_set<char, alloc>;
using str_set_4 = ::fast_io::containers::basic_str_ranked_btree_set<char, alloc>;
using str_mm_1 = ::fast_io::containers::basic_str_rbtree_multimap<char, int, alloc>;
using str_mm_2 = ::fast_io::containers::basic_str_ranked_rbtree_multimap<char, int, alloc>;
using str_mm_3 = ::fast_io::containers::basic_str_btree_multimap<char, int, alloc>;
using str_mm_4 = ::fast_io::containers::basic_str_ranked_btree_multimap<char, int, alloc>;
using str_ms_1 = ::fast_io::containers::basic_str_rbtree_multiset<char, alloc>;
using str_ms_2 = ::fast_io::containers::basic_str_ranked_rbtree_multiset<char, alloc>;
using str_ms_3 = ::fast_io::containers::basic_str_btree_multiset<char, alloc>;
using str_ms_4 = ::fast_io::containers::basic_str_ranked_btree_multiset<char, alloc>;

static_assert(!::std::is_default_constructible_v<str_map_1>);
static_assert(!::std::is_default_constructible_v<str_map_3>);
static_assert(!::std::is_default_constructible_v<str_set_1>);
static_assert(!::std::is_default_constructible_v<str_set_4>);
static_assert(!::std::is_default_constructible_v<str_mm_2>);
static_assert(!::std::is_default_constructible_v<str_mm_4>);
static_assert(!::std::is_default_constructible_v<str_ms_1>);
static_assert(!::std::is_default_constructible_v<str_ms_3>);

int main()
{
	test_map<str_map_1>();
	test_map<str_map_2>();
	test_map<str_map_3>();
	test_map<str_map_4>();
	test_set<str_set_1>();
	test_set<str_set_2>();
	test_set<str_set_3>();
	test_set<str_set_4>();
	test_multimap<str_mm_1>();
	test_multimap<str_mm_2>();
	test_multimap<str_mm_3>();
	test_multimap<str_mm_4>();
	test_multiset<str_ms_1>();
	test_multiset<str_ms_2>();
	test_multiset<str_ms_3>();
	test_multiset<str_ms_4>();
	return 0;
}
