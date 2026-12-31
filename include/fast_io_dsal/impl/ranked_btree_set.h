#pragma once

namespace fast_io::containers::details
{

struct ranked_btree_set_empty
{
	constexpr bool operator==(ranked_btree_set_empty const &) const noexcept = default;
};

} // namespace fast_io::containers::details

namespace fast_io::containers
{

template <typename KeyType, typename Allocator = ::fast_io::native_global_allocator,
		  ::std::size_t keys_number = 16u>
	requires(keys_number >= 4u && (keys_number & 1u) == 0u &&
			 ::std::is_nothrow_destructible_v<KeyType> &&
			 ::std::three_way_comparable<KeyType>)
class basic_ranked_btree_set
{
	using map_type = ::fast_io::containers::basic_ranked_btree_map<
		KeyType, ::fast_io::containers::details::ranked_btree_set_empty, Allocator, keys_number>;
	using map_const_iterator = typename map_type::const_iterator;

	map_type map_{};

public:
	using key_type = KeyType;
	using value_type = KeyType;
	using allocator_type = Allocator;
	using size_type = ::std::size_t;
	using difference_type = ::std::ptrdiff_t;
	using reference = KeyType const &;
	using const_reference = KeyType const &;
	using pointer = KeyType const *;
	using const_pointer = KeyType const *;

	class const_iterator
	{
		map_const_iterator it_{};

		friend basic_ranked_btree_set;

		explicit constexpr const_iterator(map_const_iterator it) noexcept : it_{it}
		{
		}

	public:
		using iterator_category = ::std::bidirectional_iterator_tag;
		using value_type = KeyType;
		using difference_type = ::std::ptrdiff_t;
		using pointer = KeyType const *;
		using reference = KeyType const &;

		constexpr const_iterator() noexcept = default;

		constexpr reference operator*() const noexcept
		{
			return it_->first;
		}
		constexpr pointer operator->() const noexcept
		{
			return __builtin_addressof(it_->first);
		}
		constexpr const_iterator &operator++() noexcept
		{
			++it_;
			return *this;
		}
		constexpr const_iterator operator++(int) noexcept
		{
			auto temp{*this};
			++(*this);
			return temp;
		}
		constexpr const_iterator &operator--() noexcept
		{
			--it_;
			return *this;
		}
		constexpr const_iterator operator--(int) noexcept
		{
			auto temp{*this};
			--(*this);
			return temp;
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
	using reverse_iterator = ::std::reverse_iterator<const_iterator>;
	using const_reverse_iterator = ::std::reverse_iterator<const_iterator>;

	constexpr basic_ranked_btree_set() noexcept = default;
	explicit constexpr basic_ranked_btree_set(allocator_type const &) noexcept
	{
	}
	constexpr basic_ranked_btree_set(basic_ranked_btree_set const &) = default;
	constexpr basic_ranked_btree_set(basic_ranked_btree_set &&) noexcept = default;
	constexpr basic_ranked_btree_set &operator=(basic_ranked_btree_set const &) = default;
	constexpr basic_ranked_btree_set &operator=(basic_ranked_btree_set &&) noexcept = default;
	constexpr ~basic_ranked_btree_set() noexcept = default;

	[[nodiscard]] inline constexpr bool is_empty() const noexcept
	{
		return map_.is_empty();
	}
	[[nodiscard]] inline constexpr size_type size() const noexcept
	{
		return map_.size();
	}
	static inline constexpr size_type max_size() noexcept
	{
		return map_type::max_size();
	}
	static inline constexpr size_type max_size_bytes() noexcept
	{
		return map_type::max_size_bytes();
	}

	inline constexpr const_iterator begin() const noexcept
	{
		return const_iterator{map_.cbegin()};
	}
	inline constexpr const_iterator cbegin() const noexcept
	{
		return const_iterator{map_.cbegin()};
	}
	inline constexpr const_iterator end() const noexcept
	{
		return const_iterator{map_.cend()};
	}
	inline constexpr const_iterator cend() const noexcept
	{
		return const_iterator{map_.cend()};
	}
	[[nodiscard]] inline constexpr bool is_not_found(const_iterator it) const noexcept
	{
		return map_.is_not_found(it.it_);
	}

	inline constexpr const_iterator find(KeyType const &key) const noexcept
	{
		return const_iterator{map_.find(key)};
	}
	inline constexpr bool contains(KeyType const &key) const noexcept
	{
		return map_.contains(key);
	}
	inline constexpr size_type count(KeyType const &key) const noexcept
	{
		return map_.count(key);
	}
	inline constexpr const_iterator lower_bound(KeyType const &key) const noexcept
	{
		return const_iterator{map_.lower_bound(key)};
	}
	inline constexpr const_iterator upper_bound(KeyType const &key) const noexcept
	{
		auto it{map_.find(key)};
		if (it != map_.cend())
		{
			++it;
			return const_iterator{it};
		}
		return const_iterator{map_.lower_bound(key)};
	}
	inline constexpr ::std::pair<const_iterator, const_iterator> equal_range(KeyType const &key) const noexcept
	{
		return {lower_bound(key), upper_bound(key)};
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

	inline constexpr bool insert(KeyType const &key)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<Allocator> ||
									   !::std::is_nothrow_copy_constructible_v<KeyType>)
	{
		return map_.insert(key, ::fast_io::containers::details::ranked_btree_set_empty{});
	}
	inline constexpr bool insert(KeyType &&key)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<Allocator> ||
									   !::std::is_nothrow_move_constructible_v<KeyType>)
	{
		return map_.insert(::std::move(key), ::fast_io::containers::details::ranked_btree_set_empty{});
	}
	template <typename... Args>
		requires ::std::constructible_from<KeyType, Args &&...>
	inline constexpr bool emplace(Args &&...args)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<Allocator> ||
									   !::std::is_nothrow_constructible_v<KeyType, Args &&...> ||
									   !::std::is_nothrow_move_constructible_v<KeyType>)
	{
		KeyType key(::std::forward<Args>(args)...);
		return insert(::std::move(key));
	}

	inline constexpr const_iterator erase(const_iterator pos) noexcept
	{
		return const_iterator{map_.erase(pos.it_)};
	}
	inline constexpr const_iterator erase(const_iterator first, const_iterator last) noexcept
		requires(::std::copy_constructible<KeyType>)
	{
		if (first == last)
		{
			return first;
		}
		if (last == cend())
		{
			while (first != cend())
			{
				first = erase(first);
			}
			return end();
		}
		KeyType last_key{*last};
		while (first != cend() && *first != last_key)
		{
			first = erase(first);
		}
		return find(last_key);
	}
	inline constexpr size_type erase_key(KeyType const &key) noexcept
	{
		return map_.erase_key(key);
	}
	inline constexpr void clear() noexcept
	{
		map_.clear();
	}
	inline constexpr void swap(basic_ranked_btree_set &other) noexcept
	{
		map_.swap(other.map_);
	}
};

} // namespace fast_io::containers
