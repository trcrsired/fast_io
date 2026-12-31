#pragma once

namespace fast_io::containers::details
{

struct ranked_btree_multiset_empty
{
	constexpr bool operator==(ranked_btree_multiset_empty const &) const noexcept = default;
};

} // namespace fast_io::containers::details

namespace fast_io::containers
{

template <typename KeyType,
		  typename Compare = ::fast_io::algorithms::compare_three_way,
		  typename Allocator = ::fast_io::native_global_allocator,
		  ::std::size_t keys_number = 16u>
	requires(keys_number >= 4u && (keys_number & 1u) == 0u &&
			 ::std::is_nothrow_destructible_v<KeyType> &&
			 ::std::is_nothrow_move_constructible_v<KeyType> &&
			 ::std::is_nothrow_move_assignable_v<KeyType> &&
			 ::fast_io::containers::details::valid_container_comparator<Compare, KeyType>)
class basic_ranked_btree_multiset
{
	using map_type = ::fast_io::containers::basic_ranked_btree_multimap<
		KeyType, ::fast_io::containers::details::ranked_btree_multiset_empty, Compare, Allocator, keys_number>;
	using map_iterator = typename map_type::iterator;
	using map_const_iterator = typename map_type::const_iterator;

	map_type map_{};

	static inline constexpr bool throwing_violations{
		::fast_io::containers::details::allocator_throws_on_violations<Allocator>};

public:
	using key_type = KeyType;
	using value_type = KeyType;
	using allocator_type = Allocator;
	using compare_type = Compare;
	using handle_type = typename map_type::handle_type;
	static inline constexpr bool alloc_with_status{map_type::alloc_with_status};
	static inline constexpr bool comparator_with_status{map_type::comparator_with_status};
	using size_type = ::std::size_t;
	using difference_type = ::std::ptrdiff_t;
	using reference = KeyType const &;
	using const_reference = KeyType const &;
	using pointer = KeyType const *;
	using const_pointer = KeyType const *;

	class iterator
	{
		map_const_iterator it_{};

		friend basic_ranked_btree_multiset;

		explicit constexpr iterator(map_const_iterator it) noexcept : it_{it}
		{
		}

	public:
		using iterator_category = ::std::bidirectional_iterator_tag;
		using value_type = KeyType;
		using difference_type = ::std::ptrdiff_t;
		using pointer = KeyType const *;
		using reference = KeyType const &;

		constexpr iterator() noexcept = default;

		constexpr reference operator*() const noexcept
		{
			return it_->first;
		}
		constexpr pointer operator->() const noexcept
		{
			return __builtin_addressof(it_->first);
		}
		constexpr iterator &operator++() noexcept
		{
			++it_;
			return *this;
		}
		constexpr iterator operator++(int) noexcept
		{
			auto temp{*this};
			++(*this);
			return temp;
		}
		constexpr iterator &operator--() noexcept
		{
			--it_;
			return *this;
		}
		constexpr iterator operator--(int) noexcept
		{
			auto temp{*this};
			--(*this);
			return temp;
		}
		constexpr bool operator==(iterator const &other) const noexcept
		{
			return it_ == other.it_;
		}
		constexpr bool operator!=(iterator const &other) const noexcept
		{
			return !(*this == other);
		}
	};
	using const_iterator = iterator;
	using reverse_iterator = ::std::reverse_iterator<iterator>;
	using const_reverse_iterator = ::std::reverse_iterator<const_iterator>;

	constexpr basic_ranked_btree_multiset() noexcept
		requires(!alloc_with_status && !comparator_with_status)
	= default;
	explicit constexpr basic_ranked_btree_multiset(handle_type hdl) noexcept
		requires(alloc_with_status && !comparator_with_status)
		: map_{hdl}
	{
	}
	explicit constexpr basic_ranked_btree_multiset(compare_type cmp) noexcept
		requires(!alloc_with_status && comparator_with_status)
		: map_{cmp}
	{
	}
	explicit constexpr basic_ranked_btree_multiset(handle_type hdl, compare_type cmp) noexcept
		requires(alloc_with_status && comparator_with_status)
		: map_{hdl, cmp}
	{
	}
	constexpr basic_ranked_btree_multiset(basic_ranked_btree_multiset const &) = default;
	constexpr basic_ranked_btree_multiset(basic_ranked_btree_multiset &&) noexcept = default;
	constexpr basic_ranked_btree_multiset &operator=(basic_ranked_btree_multiset const &) = default;
	constexpr basic_ranked_btree_multiset &operator=(basic_ranked_btree_multiset &&) noexcept = default;
	constexpr ~basic_ranked_btree_multiset() noexcept = default;

	[[nodiscard]] inline constexpr bool is_empty() const noexcept
	{
		return map_.is_empty();
	}
	[[nodiscard]] inline constexpr size_type size() const noexcept
	{
		return map_.size();
	}

	inline constexpr iterator begin() noexcept
	{
		return iterator{map_.begin()};
	}
	inline constexpr const_iterator begin() const noexcept
	{
		return const_iterator{map_.begin()};
	}
	inline constexpr const_iterator cbegin() const noexcept
	{
		return const_iterator{map_.cbegin()};
	}
	inline constexpr iterator end() noexcept
	{
		return iterator{map_.end()};
	}
	inline constexpr const_iterator end() const noexcept
	{
		return const_iterator{map_.end()};
	}
	inline constexpr const_iterator cend() const noexcept
	{
		return const_iterator{map_.cend()};
	}
	[[nodiscard]] inline constexpr bool is_not_found(const_iterator it) const noexcept
	{
		return map_.is_not_found(it.it_);
	}

	inline constexpr iterator find(KeyType const &key)
	{
		return iterator{map_.find(key)};
	}
	inline constexpr const_iterator find(KeyType const &key) const
	{
		return const_iterator{map_.find(key)};
	}
	inline constexpr bool contains(KeyType const &key) const
	{
		return map_.contains(key);
	}
	inline constexpr size_type count(KeyType const &key) const
	{
		return map_.count(key);
	}
	inline constexpr iterator lower_bound(KeyType const &key)
	{
		return iterator{map_.lower_bound(key)};
	}
	inline constexpr const_iterator lower_bound(KeyType const &key) const
	{
		return const_iterator{map_.lower_bound(key)};
	}
	inline constexpr iterator upper_bound(KeyType const &key)
	{
		return iterator{map_.upper_bound(key)};
	}
	inline constexpr const_iterator upper_bound(KeyType const &key) const
	{
		return const_iterator{map_.upper_bound(key)};
	}
	inline constexpr ::std::pair<iterator, iterator> equal_range(KeyType const &key)
	{
		auto result{map_.equal_range(key)};
		return {iterator{result.first}, iterator{result.second}};
	}
	inline constexpr ::std::pair<const_iterator, const_iterator> equal_range(KeyType const &key) const
	{
		auto result{map_.equal_range(key)};
		return {const_iterator{result.first}, const_iterator{result.second}};
	}

	inline constexpr const_iterator nth_element_unchecked(size_type n) const noexcept
	{
		return const_iterator{map_.nth_element_unchecked(n)};
	}
	inline constexpr const_iterator nth_element(size_type n) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_on_violations<Allocator>)
	{
		return const_iterator{map_.nth_element(n)};
	}

	inline constexpr iterator insert(KeyType const &key)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<Allocator> ||
									   !::std::is_nothrow_copy_constructible_v<KeyType> ||
									   !::std::is_nothrow_move_constructible_v<KeyType>)
	{
		return iterator{map_.insert(key, ::fast_io::containers::details::ranked_btree_multiset_empty{})};
	}
	inline constexpr iterator insert(KeyType &&key)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<Allocator> ||
									   !::std::is_nothrow_move_constructible_v<KeyType>)
	{
		return iterator{map_.insert(::std::move(key), ::fast_io::containers::details::ranked_btree_multiset_empty{})};
	}
	template <typename... Args>
		requires ::std::constructible_from<KeyType, Args &&...>
	inline constexpr iterator emplace(Args &&...args)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<Allocator> ||
									   !::std::is_nothrow_constructible_v<KeyType, Args &&...> ||
									   !::std::is_nothrow_move_constructible_v<KeyType>)
	{
		KeyType key(::std::forward<Args>(args)...);
		return insert(::std::move(key));
	}

	inline constexpr iterator erase(const_iterator pos)
	{
		return iterator{map_.erase(pos.it_)};
	}
	inline constexpr size_type erase_key(KeyType const &key)
	{
		return map_.erase_key(key);
	}

	inline constexpr void clear() noexcept
	{
		map_.clear();
	}
	inline constexpr void swap(basic_ranked_btree_multiset &other) noexcept
	{
		map_.swap(other.map_);
	}
};

template <typename KeyType, typename Compare, typename Allocator, ::std::size_t keys_number>
inline constexpr void swap(basic_ranked_btree_multiset<KeyType, Compare, Allocator, keys_number> &lhs,
						   basic_ranked_btree_multiset<KeyType, Compare, Allocator, keys_number> &rhs) noexcept
{
	lhs.swap(rhs);
}

} // namespace fast_io::containers
