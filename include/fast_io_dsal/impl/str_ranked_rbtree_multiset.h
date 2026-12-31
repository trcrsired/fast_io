#pragma once

namespace fast_io::containers::details
{
struct str_ranked_rbtree_multiset_empty
{
	constexpr bool operator==(str_ranked_rbtree_multiset_empty const &) const noexcept = default;
};
} // namespace fast_io::containers::details

namespace fast_io::containers
{

template <::std::integral chtype, typename Allocator>
class basic_str_ranked_rbtree_multiset
{
	using map_type = basic_str_ranked_rbtree_multimap<chtype, ::fast_io::containers::details::str_ranked_rbtree_multiset_empty, Allocator>;

public:
	using char_type = chtype;
	using string_view_type = ::fast_io::containers::basic_string_view<char_type>;
	using cstring_view_type = ::fast_io::containers::basic_cstring_view<char_type>;
	using allocator_type = Allocator;
	using handle_type = typename map_type::handle_type;
	static inline constexpr bool alloc_with_status{map_type::alloc_with_status};
	using size_type = ::std::size_t;
	using difference_type = ::std::ptrdiff_t;

	class const_iterator
	{
		typename map_type::const_iterator it_{};
		friend basic_str_ranked_rbtree_multiset;
		explicit constexpr const_iterator(typename map_type::const_iterator it) noexcept : it_{it}
		{
		}
	public:
		using value_type = cstring_view_type;
		using iterator_tag = ::std::bidirectional_iterator_tag;
		using difference_type = ::std::ptrdiff_t;
		constexpr const_iterator() noexcept = default;
		constexpr cstring_view_type operator*() const noexcept
		{
			return it_->key();
		}
		constexpr const_iterator &operator++() noexcept
		{
			++it_;
			return *this;
		}
		constexpr const_iterator operator++(int) noexcept
		{
			auto tmp{*this};
			++*this;
			return tmp;
		}
		constexpr const_iterator &operator--() noexcept
		{
			--it_;
			return *this;
		}
		constexpr const_iterator operator--(int) noexcept
		{
			auto tmp{*this};
			--*this;
			return tmp;
		}
		constexpr bool operator==(const_iterator const &other) const noexcept
		{
			return it_ == other.it_;
		}
		constexpr bool operator!=(const_iterator const &other) const noexcept
		{
			return it_ != other.it_;
		}
	};
	using iterator = const_iterator;
	using equal_range_result_t = ::fast_io::containers::details::str_rbtree_equal_range_result<const_iterator>;
	using const_reverse_iterator = ::std::reverse_iterator<const_iterator>;
	using reverse_iterator = const_reverse_iterator;

private:
	map_type map_{};

public:
	constexpr basic_str_ranked_rbtree_multiset() noexcept
		requires(!alloc_with_status)
	= default;
	explicit constexpr basic_str_ranked_rbtree_multiset(handle_type hdl) noexcept
		requires(alloc_with_status)
		: map_{hdl}
	{
	}
	constexpr basic_str_ranked_rbtree_multiset(basic_str_ranked_rbtree_multiset const &) = default;
	constexpr basic_str_ranked_rbtree_multiset(basic_str_ranked_rbtree_multiset &&) noexcept = default;
	constexpr basic_str_ranked_rbtree_multiset &operator=(basic_str_ranked_rbtree_multiset const &) = default;
	constexpr basic_str_ranked_rbtree_multiset &operator=(basic_str_ranked_rbtree_multiset &&) noexcept = default;
	constexpr ~basic_str_ranked_rbtree_multiset() noexcept = default;

	constexpr bool contains(string_view_type key) const noexcept
	{
		return map_.contains(key);
	}
	constexpr size_type count(string_view_type key) const noexcept
	{
		return map_.count(key);
	}
	constexpr size_type size() const noexcept
	{
		return map_.size();
	}
	constexpr bool is_empty() const noexcept
	{
		return map_.is_empty();
	}
	constexpr const_iterator find(string_view_type key) const noexcept
	{
		return const_iterator{map_.find(key)};
	}
	constexpr const_iterator find_key(string_view_type key) const noexcept
	{
		return const_iterator{map_.find_key(key)};
	}
	constexpr const_iterator lower_bound(string_view_type key) const noexcept
	{
		return const_iterator{map_.lower_bound(key)};
	}
	constexpr const_iterator upper_bound(string_view_type key) const noexcept
	{
		return const_iterator{map_.upper_bound(key)};
	}
	constexpr equal_range_result_t equal_range(string_view_type key) const noexcept
	{
		return {const_iterator{map_.lower_bound(key)}, const_iterator{map_.upper_bound(key)}};
	}

	constexpr const_iterator nth_element(size_type n) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_on_violations<allocator_type>)
	{
		return const_iterator{map_.nth_element(n)};
	}
	constexpr const_iterator nth_element_unchecked(size_type n) const noexcept
	{
		return const_iterator{map_.nth_element_unchecked(n)};
	}
	constexpr const_iterator insert_key(string_view_type key)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type>)
	{
		return const_iterator{map_.insert_key(key, ::fast_io::containers::details::str_ranked_rbtree_multiset_empty{})};
	}
	constexpr size_type erase_key(string_view_type key) noexcept
	{
		return map_.erase_key(key);
	}
	constexpr const_iterator erase(const_iterator pos) noexcept
	{
		return const_iterator{map_.erase(pos.it_)};
	}
	constexpr const_iterator erase(const_iterator first, const_iterator last) noexcept
	{
		return const_iterator{map_.erase(first.it_, last.it_)};
	}
	constexpr void clear() noexcept
	{
		map_.clear();
	}
	constexpr void clear_destroy() noexcept
	{
		map_.clear_destroy();
	}
	constexpr void swap(basic_str_ranked_rbtree_multiset &other) noexcept
	{
		map_.swap(other.map_);
	}
	constexpr const_iterator begin() const noexcept
	{
		return const_iterator{map_.cbegin()};
	}
	constexpr const_iterator cbegin() const noexcept
	{
		return const_iterator{map_.cbegin()};
	}
	constexpr const_iterator end() const noexcept
	{
		return const_iterator{map_.cend()};
	}
	constexpr const_iterator cend() const noexcept
	{
		return const_iterator{map_.cend()};
	}
	constexpr const_reverse_iterator rbegin() const noexcept
	{
		return const_reverse_iterator{cend()};
	}
	constexpr const_reverse_iterator crbegin() const noexcept
	{
		return rbegin();
	}
	constexpr const_reverse_iterator rend() const noexcept
	{
		return const_reverse_iterator{cbegin()};
	}
	constexpr const_reverse_iterator crend() const noexcept
	{
		return rend();
	}
	[[nodiscard]] inline constexpr bool is_not_found(const_iterator it) const noexcept
	{
		return it.it_.node == nullptr;
	}
	static inline constexpr size_type max_size() noexcept
	{
		return map_type::max_size();
	}
	static inline constexpr size_type max_size_bytes() noexcept
	{
		return map_type::max_size_bytes();
	}
	constexpr cstring_view_type front() const
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_on_violations<allocator_type>)
	{
		return map_.front().key();
	}
	constexpr cstring_view_type back() const
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_on_violations<allocator_type>)
	{
		return map_.back().key();
	}
	constexpr cstring_view_type front_unchecked() const noexcept
	{
		return map_.front_unchecked().key();
	}
	constexpr cstring_view_type back_unchecked() const noexcept
	{
		return map_.back_unchecked().key();
	}
};

template <::std::integral chtype, typename Allocator>
constexpr void swap(basic_str_ranked_rbtree_multiset<chtype, Allocator> &a,
					basic_str_ranked_rbtree_multiset<chtype, Allocator> &b) noexcept
{
	a.swap(b);
}

template <::std::integral chtype, typename Allocator>
constexpr bool operator==(basic_str_ranked_rbtree_multiset<chtype, Allocator> const &lhs,
						  basic_str_ranked_rbtree_multiset<chtype, Allocator> const &rhs) noexcept
{
	return ::fast_io::algorithms::equal_iters(lhs.cbegin(), lhs.cend(), rhs.cbegin(), rhs.cend());
}

} // namespace fast_io::containers
