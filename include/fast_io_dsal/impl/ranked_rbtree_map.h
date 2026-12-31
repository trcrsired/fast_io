#pragma once

#include "ranked_rbtree_node.h"
#include "rbtree_entry.h"

namespace fast_io::containers::details
{

template <typename entry_type>
struct ranked_rbtree_map_node : ranked_rbtree_node_base
{
	using entry_type_t = entry_type;

	alignas(entry_type) unsigned char storage[sizeof(entry_type)];

	inline constexpr entry_type *entry_ptr() noexcept
	{
		return reinterpret_cast<entry_type *>(storage);
	}
	inline constexpr entry_type const *entry_ptr() const noexcept
	{
		return reinterpret_cast<entry_type const *>(storage);
	}
	inline constexpr entry_type &entry() noexcept
	{
		return *entry_ptr();
	}
	inline constexpr entry_type const &entry() const noexcept
	{
		return *entry_ptr();
	}
};

} // namespace fast_io::containers::details

namespace fast_io::containers
{

template <typename KeyType, typename MappedType,
		  typename Compare = ::fast_io::algorithms::compare_three_way,
		  typename Allocator = ::fast_io::native_global_allocator>
	requires(::std::is_nothrow_destructible_v<KeyType> &&
			 ::std::is_nothrow_destructible_v<MappedType> &&
			 ::fast_io::containers::details::valid_container_comparator<Compare, KeyType>)
class basic_ranked_rbtree_map
{
public:
	using key_type = KeyType;
	using mapped_type = MappedType;
	using entry_type = ::fast_io::containers::details::rbtree_map_entry<KeyType, MappedType>;
	using node_type = ::fast_io::containers::details::ranked_rbtree_map_node<entry_type>;
	using untyped_allocator_type = Allocator;
	using typed_allocator_type = ::fast_io::typed_generic_allocator_adapter<untyped_allocator_type, node_type>;

	using allocator_type = Allocator;
	using compare_type = Compare;
	using value_type = entry_type;
	using size_type = ::std::size_t;
	using difference_type = ::std::ptrdiff_t;
	using handle_type = typename typed_allocator_type::handle_type;

	static inline constexpr bool alloc_with_status{typed_allocator_type::has_status};
	static inline constexpr bool comparator_with_status{::fast_io::containers::details::comparator_has_status<Compare>};

	static inline constexpr bool throwing_violations{
		::fast_io::containers::details::allocator_throws_on_violations<allocator_type>};

private:
	::fast_io::containers::details::rbtree_node_base *root_{};
	::fast_io::containers::details::rbtree_node_base *rightmost_{};
	size_type size_{};
#ifndef __INTELLISENSE__
#if __has_cpp_attribute(msvc::no_unique_address)
	[[msvc::no_unique_address]]
#elif __has_cpp_attribute(no_unique_address)
	[[no_unique_address]]
#endif
#endif
	handle_type allochdl{};
#ifndef __INTELLISENSE__
#if __has_cpp_attribute(msvc::no_unique_address)
	[[msvc::no_unique_address]]
#elif __has_cpp_attribute(no_unique_address)
	[[no_unique_address]]
#endif
#endif
	compare_type comparator_{};

	template <typename A, typename B>
	inline constexpr auto compare_values(A const &a, B const &b) const
	{
		if constexpr (comparator_with_status)
		{
			return comparator_.compare(a, b);
		}
		else
		{
			return Compare::compare(a, b);
		}
	}

	template <typename A, typename B>
	inline constexpr bool equal_values(A const &a, B const &b) const
	{
		if constexpr (comparator_with_status)
		{
			return comparator_.equal(a, b);
		}
		else
		{
			return Compare::equal(a, b);
		}
	}

	inline constexpr int compare_key(KeyType const &a, KeyType const &b) const
	{
		auto const result{compare_values(a, b)};
		if (result < 0)
		{
			return -1;
		}
		if (result > 0)
		{
			return 1;
		}
		return 0;
	}

	template <typename K, typename V>
	inline constexpr node_type *create_node(K &&key, V &&value) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_constructible_v<entry_type, K &&, V &&>)
	{
		node_type *node{::fast_io::containers::details::container_allocate<typed_allocator_type, node_type>(allochdl, 1)};
		::new (static_cast<void *>(node)) node_type{};
		node->subtree_size = 1;
		::new (static_cast<void *>(node->entry_ptr()))
			entry_type(::std::forward<K>(key), ::std::forward<V>(value));
		return node;
	}

	inline constexpr void destroy_node(node_type *node) const noexcept
	{
		node->entry_ptr()->~entry_type();
		node->~node_type();
		::fast_io::containers::details::container_deallocate_n<typed_allocator_type>(allochdl, node, 1);
	}

	inline constexpr void destroy_subtree(::fast_io::containers::details::rbtree_node_base *node) const noexcept
	{
		if (node == nullptr)
		{
			return;
		}
		auto *typed{static_cast<node_type *>(node)};
		destroy_subtree(node->left);
		destroy_subtree(node->right);
		destroy_node(typed);
	}

	inline constexpr node_type *find_node(::fast_io::containers::details::rbtree_node_base *node,
										  KeyType const &key) const
	{
		while (node != nullptr)
		{
			auto *typed{static_cast<node_type *>(node)};
			int const cmp{compare_key(typed->entry().first, key)};
			if (cmp < 0)
			{
				node = node->right;
			}
			else if (cmp > 0)
			{
				node = node->left;
			}
			else if (equal_values(typed->entry().first, key))
			{
				return typed;
			}
			else
			{
				return nullptr;
			}
		}
		return nullptr;
	}

	inline constexpr node_type const *find_node(::fast_io::containers::details::rbtree_node_base const *node,
												KeyType const &key) const
	{
		while (node != nullptr)
		{
			auto const *typed{static_cast<node_type const *>(node)};
			int const cmp{compare_key(typed->entry().first, key)};
			if (cmp < 0)
			{
				node = node->right;
			}
			else if (cmp > 0)
			{
				node = node->left;
			}
			else if (equal_values(typed->entry().first, key))
			{
				return typed;
			}
			else
			{
				return nullptr;
			}
		}
		return nullptr;
	}

	inline constexpr ::fast_io::containers::details::rbtree_node_base *lower_bound_base(
		::fast_io::containers::details::rbtree_node_base *node, KeyType const &key) const
	{
		::fast_io::containers::details::rbtree_node_base *result{};
		while (node != nullptr)
		{
			auto *typed{static_cast<node_type *>(node)};
			if (compare_key(typed->entry().first, key) < 0)
			{
				node = node->right;
			}
			else
			{
				result = node;
				node = node->left;
			}
		}
		return result;
	}

	inline constexpr ::fast_io::containers::details::rbtree_node_base const *lower_bound_base(
		::fast_io::containers::details::rbtree_node_base const *node, KeyType const &key) const
	{
		::fast_io::containers::details::rbtree_node_base const *result{};
		while (node != nullptr)
		{
			auto const *typed{static_cast<node_type const *>(node)};
			if (compare_key(typed->entry().first, key) < 0)
			{
				node = node->right;
			}
			else
			{
				result = node;
				node = node->left;
			}
		}
		return result;
	}

	inline constexpr ::fast_io::containers::details::rbtree_node_base *upper_bound_base(
		::fast_io::containers::details::rbtree_node_base *node, KeyType const &key) const
	{
		::fast_io::containers::details::rbtree_node_base *result{};
		while (node != nullptr)
		{
			auto *typed{static_cast<node_type *>(node)};
			if (compare_key(typed->entry().first, key) <= 0)
			{
				node = node->right;
			}
			else
			{
				result = node;
				node = node->left;
			}
		}
		return result;
	}

	inline constexpr ::fast_io::containers::details::rbtree_node_base const *upper_bound_base(
		::fast_io::containers::details::rbtree_node_base const *node, KeyType const &key) const
	{
		::fast_io::containers::details::rbtree_node_base const *result{};
		while (node != nullptr)
		{
			auto const *typed{static_cast<node_type const *>(node)};
			if (compare_key(typed->entry().first, key) <= 0)
			{
				node = node->right;
			}
			else
			{
				result = node;
				node = node->left;
			}
		}
		return result;
	}

public:
	template <bool is_const>
	class basic_iterator
	{
		using node_base_pointer = ::std::conditional_t<is_const,
			::fast_io::containers::details::rbtree_node_base const *,
			::fast_io::containers::details::rbtree_node_base *>;
		using node_pointer = ::std::conditional_t<is_const, node_type const *, node_type *>;

		node_base_pointer node_{};
		node_base_pointer rightmost_{};

		friend basic_ranked_rbtree_map;

	public:
		using iterator_category = ::std::bidirectional_iterator_tag;
		using value_type = entry_type;
		using difference_type = ::std::ptrdiff_t;
		using reference = ::std::conditional_t<is_const, entry_type const &, entry_type &>;
		using pointer = ::std::conditional_t<is_const, entry_type const *, entry_type *>;

		constexpr basic_iterator() noexcept = default;
		explicit constexpr basic_iterator(node_base_pointer node, node_base_pointer rightmost = nullptr) noexcept
			: node_{node}, rightmost_{rightmost}
		{
		}
		template <bool other_const>
			requires(is_const && !other_const)
		constexpr basic_iterator(basic_iterator<other_const> const &other) noexcept
			: node_{other.node_}, rightmost_{other.rightmost_}
		{
		}

		constexpr reference operator*() const noexcept
		{
			return static_cast<node_pointer>(node_)->entry();
		}
		constexpr pointer operator->() const noexcept
		{
			return __builtin_addressof(static_cast<node_pointer>(node_)->entry());
		}

		constexpr basic_iterator &operator++() noexcept
		{
			node_ = ::fast_io::containers::details::rbtree_next(node_);
			return *this;
		}
		constexpr basic_iterator operator++(int) noexcept
		{
			auto temp{*this};
			++(*this);
			return temp;
		}
		constexpr basic_iterator &operator--() noexcept
		{
			if (node_ == nullptr)
			{
				node_ = rightmost_;
				return *this;
			}
			node_ = ::fast_io::containers::details::rbtree_prev(node_);
			return *this;
		}
		constexpr basic_iterator operator--(int) noexcept
		{
			auto temp{*this};
			--(*this);
			return temp;
		}

		template <bool other_const>
		constexpr bool operator==(basic_iterator<other_const> const &other) const noexcept
		{
			return node_ == other.node_;
		}
		template <bool other_const>
		constexpr bool operator!=(basic_iterator<other_const> const &other) const noexcept
		{
			return node_ != other.node_;
		}
	};

	using iterator = basic_iterator<false>;
	using const_iterator = basic_iterator<true>;
	using reverse_iterator = ::std::reverse_iterator<iterator>;
	using const_reverse_iterator = ::std::reverse_iterator<const_iterator>;

	constexpr basic_ranked_rbtree_map() noexcept
		requires(!alloc_with_status && !comparator_with_status)
	= default;
	explicit constexpr basic_ranked_rbtree_map(handle_type hdl) noexcept
		requires(alloc_with_status && !comparator_with_status)
		: allochdl{hdl}
	{
	}
	explicit constexpr basic_ranked_rbtree_map(compare_type cmp) noexcept
		requires(!alloc_with_status && comparator_with_status)
		: comparator_{cmp}
	{
	}
	explicit constexpr basic_ranked_rbtree_map(handle_type hdl, compare_type cmp) noexcept
		requires(alloc_with_status && comparator_with_status)
		: allochdl{hdl}, comparator_{cmp}
	{
	}

	inline constexpr basic_ranked_rbtree_map(basic_ranked_rbtree_map const &other)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_copy_constructible_v<entry_type>)
		: allochdl{other.allochdl}, comparator_{other.comparator_}
	{
		for (auto const &item : other)
		{
			insert(item.first, item.second);
		}
	}

	inline constexpr basic_ranked_rbtree_map(basic_ranked_rbtree_map &&other) noexcept
		: root_{other.root_}, rightmost_{other.rightmost_}, size_{other.size_},
		  allochdl{other.allochdl}, comparator_{other.comparator_}
	{
		other.root_ = nullptr;
		other.rightmost_ = nullptr;
		other.size_ = 0;
	}

	inline constexpr basic_ranked_rbtree_map &operator=(basic_ranked_rbtree_map const &other)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_copy_constructible_v<entry_type>)
	{
		if (this != __builtin_addressof(other))
		{
			clear();
			allochdl = other.allochdl;
			comparator_ = other.comparator_;
			for (auto const &item : other)
			{
				insert(item.first, item.second);
			}
		}
		return *this;
	}

	inline constexpr basic_ranked_rbtree_map &operator=(basic_ranked_rbtree_map &&other) noexcept
	{
		if (this != __builtin_addressof(other))
		{
			clear();
			root_ = other.root_;
			rightmost_ = other.rightmost_;
			size_ = other.size_;
			allochdl = other.allochdl;
			comparator_ = other.comparator_;
			other.root_ = nullptr;
			other.rightmost_ = nullptr;
			other.size_ = 0;
		}
		return *this;
	}

	inline constexpr ~basic_ranked_rbtree_map() noexcept
	{
		clear();
	}

	inline constexpr void clear() noexcept
	{
		destroy_subtree(root_);
		root_ = nullptr;
		rightmost_ = nullptr;
		size_ = 0;
	}

	[[nodiscard]] inline constexpr bool is_empty() const noexcept
	{
		return size_ == 0;
	}
	[[nodiscard]] inline constexpr size_type size() const noexcept
	{
		return size_;
	}
	static inline constexpr size_type max_size() noexcept
	{
		return ::std::numeric_limits<size_type>::max() / sizeof(node_type);
	}
	static inline constexpr size_type max_size_bytes() noexcept
	{
		return ::std::numeric_limits<size_type>::max() / sizeof(node_type) * sizeof(node_type);
	}

	inline constexpr iterator begin() noexcept
	{
		return iterator{::fast_io::containers::details::rbtree_minimum(root_), rightmost_};
	}
	inline constexpr const_iterator begin() const noexcept
	{
		return const_iterator{::fast_io::containers::details::rbtree_minimum(root_), rightmost_};
	}
	inline constexpr const_iterator cbegin() const noexcept
	{
		return begin();
	}
	inline constexpr iterator end() noexcept
	{
		return iterator{nullptr, rightmost_};
	}
	inline constexpr const_iterator end() const noexcept
	{
		return const_iterator{nullptr, rightmost_};
	}
	inline constexpr const_iterator cend() const noexcept
	{
		return const_iterator{nullptr, rightmost_};
	}
	[[nodiscard]] inline constexpr bool is_not_found(const_iterator it) const noexcept
	{
		return it.node_ == nullptr;
	}

	inline constexpr iterator find(KeyType const &key)
	{
		return iterator{find_node(root_, key), rightmost_};
	}
	inline constexpr const_iterator find(KeyType const &key) const
	{
		return const_iterator{find_node(root_, key), rightmost_};
	}
	inline constexpr bool contains(KeyType const &key) const
	{
		return find_node(root_, key) != nullptr;
	}
	inline constexpr size_type count(KeyType const &key) const
	{
		return find_node(root_, key) != nullptr ? 1u : 0u;
	}

	inline constexpr iterator lower_bound(KeyType const &key)
	{
		return iterator{lower_bound_base(root_, key), rightmost_};
	}
	inline constexpr const_iterator lower_bound(KeyType const &key) const
	{
		return const_iterator{lower_bound_base(root_, key), rightmost_};
	}
	inline constexpr iterator upper_bound(KeyType const &key)
	{
		return iterator{upper_bound_base(root_, key), rightmost_};
	}
	inline constexpr const_iterator upper_bound(KeyType const &key) const
	{
		return const_iterator{upper_bound_base(root_, key), rightmost_};
	}
	inline constexpr ::std::pair<iterator, iterator> equal_range(KeyType const &key)
	{
		return {lower_bound(key), upper_bound(key)};
	}
	inline constexpr ::std::pair<const_iterator, const_iterator> equal_range(KeyType const &key) const
	{
		return {lower_bound(key), upper_bound(key)};
	}

	inline constexpr const_iterator nth_element_unchecked(size_type n) const noexcept
	{
		return const_iterator{::fast_io::containers::details::ranked_rbtree_nth(root_, n), rightmost_};
	}
	inline constexpr iterator nth_element_unchecked(size_type n) noexcept
	{
		return iterator{::fast_io::containers::details::ranked_rbtree_nth(root_, n), rightmost_};
	}
	inline constexpr const_iterator nth_element(size_type n) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(throwing_violations)
	{
		if (size_ <= n) [[unlikely]]
		{
			::fast_io::containers::details::violation_report_on_invalid_argument<throwing_violations>();
		}
		return nth_element_unchecked(n);
	}
	inline constexpr iterator nth_element(size_type n)
		FAST_IO_HERBCEPTIONS_THROWS_IF(throwing_violations)
	{
		if (size_ <= n) [[unlikely]]
		{
			::fast_io::containers::details::violation_report_on_invalid_argument<throwing_violations>();
		}
		return nth_element_unchecked(n);
	}

private:
	template <typename K, typename V>
	inline constexpr iterator insert_unique_impl(K &&key, V &&value)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_constructible_v<entry_type, K &&, V &&>)
	{
		::fast_io::containers::details::rbtree_node_base *parent{};
		::fast_io::containers::details::rbtree_node_base *node{root_};
		bool left_child{};
		while (node != nullptr)
		{
			parent = node;
			auto const &existing{static_cast<node_type *>(node)->entry().first};
			auto const cmp{compare_values(existing, key)};
			if (cmp < 0) [[likely]]
			{
				left_child = false;
				node = node->right;
			}
			else if (cmp > 0)
			{
				left_child = true;
				node = node->left;
			}
			else
			{
				return iterator{nullptr, rightmost_};
			}
		}
		bool const is_new_rightmost{parent == nullptr || (parent == rightmost_ && !left_child)};
		node_type *new_node{create_node(::std::forward<K>(key), ::std::forward<V>(value))};
		new_node->parent = parent;
		if (parent == nullptr)
		{
			root_ = new_node;
		}
		else if (left_child)
		{
			parent->left = new_node;
		}
		else
		{
			parent->right = new_node;
		}
		::fast_io::containers::details::ranked_rbtree_increment_ancestors(new_node->parent);
		if (is_new_rightmost)
		{
			rightmost_ = new_node;
		}
		::fast_io::containers::details::ranked_rbtree_insert_fixup(root_, new_node);
		++size_;
		return iterator{new_node, rightmost_};
	}

	inline constexpr ::fast_io::containers::details::rbtree_node_base *erase_node_base(
		::fast_io::containers::details::rbtree_node_base *node) noexcept
	{
		auto *next{::fast_io::containers::details::rbtree_next(node)};
		if (node == rightmost_)
		{
			rightmost_ = ::fast_io::containers::details::rbtree_prev(node);
		}
		::fast_io::containers::details::ranked_rbtree_erase_node(root_, node);
		destroy_node(static_cast<node_type *>(node));
		--size_;
		return next;
	}

public:
	inline constexpr bool insert(KeyType const &key, MappedType const &value)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_copy_constructible_v<entry_type>)
	{
		return this->insert_unique_impl(key, value).node_ != nullptr;
	}
	inline constexpr bool insert(KeyType &&key, MappedType &&value)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_move_constructible_v<entry_type>)
	{
		return this->insert_unique_impl(::std::move(key), ::std::move(value)).node_ != nullptr;
	}

	template <typename... Args>
		requires ::std::constructible_from<MappedType, Args &&...>
	inline constexpr bool emplace(KeyType const &key, Args &&...args)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_constructible_v<MappedType, Args &&...> ||
									   !::std::is_nothrow_constructible_v<entry_type, KeyType const &, MappedType &&>)
	{
		MappedType value(::std::forward<Args>(args)...);
		return this->insert_unique_impl(key, ::std::move(value)).node_ != nullptr;
	}

	template <typename... Args>
		requires ::std::constructible_from<MappedType, Args &&...>
	inline constexpr bool emplace(KeyType &&key, Args &&...args)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_constructible_v<MappedType, Args &&...> ||
									   !::std::is_nothrow_constructible_v<entry_type, KeyType &&, MappedType &&>)
	{
		MappedType value(::std::forward<Args>(args)...);
		return this->insert_unique_impl(::std::move(key), ::std::move(value)).node_ != nullptr;
	}

	inline constexpr bool insert_or_assign(KeyType const &key, MappedType const &value)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_copy_constructible_v<entry_type> ||
									   !::std::is_nothrow_copy_assignable_v<MappedType>)
	{
		node_type *node{find_node(root_, key)};
		if (node != nullptr)
		{
			node->entry().second = value;
			return false;
		}
		insert_unique_impl(key, value);
		return true;
	}

	inline constexpr bool insert_or_assign(KeyType &&key, MappedType &&value)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_move_constructible_v<entry_type> ||
									   !::std::is_nothrow_move_assignable_v<MappedType>)
	{
		node_type *node{find_node(root_, key)};
		if (node != nullptr)
		{
			node->entry().second = ::std::move(value);
			return false;
		}
		insert_unique_impl(::std::move(key), ::std::move(value));
		return true;
	}

	inline constexpr iterator erase(const_iterator pos)
	{
		if (pos.node_ == nullptr)
		{
			return end();
		}
		return iterator{erase_node_base(const_cast<::fast_io::containers::details::rbtree_node_base *>(pos.node_)), rightmost_};
	}

	inline constexpr iterator erase(const_iterator first, const_iterator last)
	{
		iterator result{const_cast<::fast_io::containers::details::rbtree_node_base *>(last.node_), rightmost_};
		while (first.node_ != nullptr && first.node_ != last.node_)
		{
			first = const_iterator{erase(first)};
		}
		return result;
	}

	inline constexpr size_type erase_key(KeyType const &key)
	{
		node_type *node{find_node(root_, key)};
		if (node == nullptr)
		{
			return 0;
		}
		erase_node_base(node);
		return 1;
	}

	inline constexpr void swap(basic_ranked_rbtree_map &other) noexcept
	{
		auto const root{root_};
		auto const rightmost{rightmost_};
		auto const sz{size_};
		root_ = other.root_;
		rightmost_ = other.rightmost_;
		size_ = other.size_;
		other.root_ = root;
		other.rightmost_ = rightmost;
		other.size_ = sz;

		auto const hdl{allochdl};
		allochdl = other.allochdl;
		other.allochdl = hdl;
		auto const cmp{comparator_};
		comparator_ = other.comparator_;
		other.comparator_ = cmp;
	}
};

template <typename KeyType, typename MappedType, typename Compare, typename Allocator>
inline constexpr void swap(basic_ranked_rbtree_map<KeyType, MappedType, Compare, Allocator> &lhs,
						   basic_ranked_rbtree_map<KeyType, MappedType, Compare, Allocator> &rhs) noexcept
{
	lhs.swap(rhs);
}

} // namespace fast_io::containers
