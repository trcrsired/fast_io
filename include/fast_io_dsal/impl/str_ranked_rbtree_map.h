#pragma once

namespace fast_io::containers::details
{

template <::std::integral chtype, typename mappedtype>
struct str_ranked_rbtree_map_node : str_ranked_rbtree_key_node_base<chtype>
{
	using char_type = chtype;
	using mapped_type = mappedtype;
	alignas(mappedtype) unsigned char storage[sizeof(mappedtype)];

	inline constexpr mapped_type *mapped_ptr() noexcept
	{
		return reinterpret_cast<mapped_type *>(storage);
	}
	inline constexpr mapped_type const *mapped_ptr() const noexcept
	{
		return reinterpret_cast<mapped_type const *>(storage);
	}
};

} // namespace fast_io::containers::details

namespace fast_io::containers
{

template <::std::integral chtype, typename mappedtype, typename Allocator>
	requires(::std::is_nothrow_move_constructible_v<mappedtype> &&
			 ::std::is_nothrow_move_assignable_v<mappedtype>)
class basic_str_ranked_rbtree_map
{
	using node_type = ::fast_io::containers::details::str_ranked_rbtree_map_node<chtype, mappedtype>;
	using key_node_base_type = ::fast_io::containers::details::str_ranked_rbtree_key_node_base<chtype>;
	using untyped_allocator_type = Allocator;
	using typed_allocator_type = ::fast_io::typed_generic_allocator_adapter<untyped_allocator_type, node_type>;

public:
	using char_type = chtype;
	using mapped_type = mappedtype;
	using string_view_type = ::fast_io::containers::basic_string_view<char_type>;
	using cstring_view_type = ::fast_io::containers::basic_cstring_view<char_type>;
	using allocator_type = Allocator;
	using handle_type = typename typed_allocator_type::handle_type;
	static inline constexpr bool alloc_with_status{typed_allocator_type::has_status};
	using const_iterator = ::fast_io::containers::details::str_rbtree_map_iterator<node_type>;
	using iterator = const_iterator;
	using equal_range_result_t = ::fast_io::containers::details::str_rbtree_equal_range_result<const_iterator>;
	using const_reverse_iterator = ::std::reverse_iterator<const_iterator>;
	using reverse_iterator = const_reverse_iterator;
	using size_type = ::std::size_t;
	using difference_type = ::std::ptrdiff_t;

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

	template <typename... Args>
	inline constexpr node_type *create_node(char_type const *keyptr, ::std::size_t keylen, Args &&...args)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_constructible_v<mapped_type, Args &&...>)
	{
		node_type *node{::fast_io::containers::details::container_allocate<typed_allocator_type, node_type>(allochdl, 1)};
		::new (static_cast<void *>(node)) node_type{};
		node->key = ::fast_io::details::create_associative_string<allocator_type, char_type>(allochdl, keyptr, keylen);
		::new (static_cast<void *>(node->mapped_ptr())) mapped_type(::std::forward<Args>(args)...);
		return node;
	}

	inline constexpr void destroy_node(node_type *node) noexcept
	{
		::fast_io::details::deallocate_associative_string<allocator_type, char_type>(allochdl, node->key.ptr, node->key.n);
		node->mapped_ptr()->~mapped_type();
		node->~node_type();
		::fast_io::containers::details::container_deallocate_n<typed_allocator_type>(allochdl, node, 1);
	}

	inline constexpr void destroy_subtree(::fast_io::containers::details::rbtree_node_base *node) noexcept
	{
		if (node == nullptr)
		{
			return;
		}
		destroy_subtree(node->left);
		destroy_subtree(node->right);
		destroy_node(static_cast<node_type *>(node));
	}

	template <typename... Args>
	inline constexpr node_type *insert_unique_impl(char_type const *keyptr, ::std::size_t keylen, Args &&...args)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_constructible_v<mapped_type, Args &&...>)
	{
		::fast_io::containers::details::rbtree_node_base *parent{};
		::fast_io::containers::details::rbtree_node_base *node{root_};
		bool left_child{};
		while (node != nullptr)
		{
			parent = node;
			int const cmp{::fast_io::containers::details::str_rbtree_compare_key(
				static_cast<node_type *>(node)->key, keyptr, keylen)};
			if (cmp == 0)
			{
				return nullptr;
			}
			if (cmp < 0)
			{
				left_child = false;
				node = node->right;
			}
			else
			{
				left_child = true;
				node = node->left;
			}
		}
		bool const becomes_rightmost{parent == nullptr || (parent == rightmost_ && !left_child)};
		node_type *new_node{create_node(keyptr, keylen, ::std::forward<Args>(args)...)};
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
		if (becomes_rightmost)
		{
			rightmost_ = new_node;
		}
		::fast_io::containers::details::ranked_rbtree_increment_ancestors(new_node->parent);
		::fast_io::containers::details::ranked_rbtree_insert_fixup(root_, new_node);
		++size_;
		return new_node;
	}

	inline constexpr ::fast_io::containers::details::rbtree_node_base *erase_node_base(node_type *node) noexcept
	{
		auto *next{::fast_io::containers::details::rbtree_next(node)};
		if (node == rightmost_)
		{
			rightmost_ = ::fast_io::containers::details::rbtree_prev(node);
		}
		::fast_io::containers::details::ranked_rbtree_erase_node(root_, node);
		destroy_node(node);
		--size_;
		return next;
	}

public:
	constexpr basic_str_ranked_rbtree_map() noexcept
		requires(!alloc_with_status)
	= default;
	explicit constexpr basic_str_ranked_rbtree_map(handle_type hdl) noexcept
		requires(alloc_with_status)
		: allochdl{hdl}
	{
	}

	inline constexpr basic_str_ranked_rbtree_map(basic_str_ranked_rbtree_map const &other)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_copy_constructible_v<mapped_type>)
		: allochdl{other.allochdl}
	{
		for (auto it{other.cbegin()}, ed{other.cend()}; it != ed; ++it)
		{
			this->insert_key(it->key(), it->mapped());
		}
	}

	inline constexpr basic_str_ranked_rbtree_map(basic_str_ranked_rbtree_map &&other) noexcept
		: root_{other.root_}, rightmost_{other.rightmost_}, size_{other.size_},
		  allochdl{other.allochdl}
	{
		other.root_ = nullptr;
		other.rightmost_ = nullptr;
		other.size_ = 0;
	}

	inline constexpr basic_str_ranked_rbtree_map &operator=(basic_str_ranked_rbtree_map const &other)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_copy_constructible_v<mapped_type>)
	{
		if (this != __builtin_addressof(other))
		{
			this->clear();
			allochdl = other.allochdl;
			for (auto it{other.cbegin()}, ed{other.cend()}; it != ed; ++it)
			{
				this->insert_key(it->key(), it->mapped());
			}
		}
		return *this;
	}

	inline constexpr basic_str_ranked_rbtree_map &operator=(basic_str_ranked_rbtree_map &&other) noexcept
	{
		if (this != __builtin_addressof(other))
		{
			this->clear();
			root_ = other.root_;
			rightmost_ = other.rightmost_;
			size_ = other.size_;
			allochdl = other.allochdl;
			other.root_ = nullptr;
			other.rightmost_ = nullptr;
			other.size_ = 0;
		}
		return *this;
	}

	inline constexpr ~basic_str_ranked_rbtree_map() noexcept
	{
		clear();
	}

	constexpr bool contains(string_view_type key) const noexcept
	{
		return ::fast_io::containers::details::str_rbtree_find_node<key_node_base_type>(root_, key.ptr, key.n) != nullptr;
	}
	constexpr size_type count(string_view_type key) const noexcept
	{
		return this->contains(key) ? 1u : 0u;
	}
	constexpr size_type size() const noexcept
	{
		return size_;
	}
	constexpr bool is_empty() const noexcept
	{
		return size_ == 0;
	}
	static inline constexpr size_type max_size() noexcept
	{
		constexpr size_type mx{::std::numeric_limits<size_type>::max() / sizeof(node_type)};
		return mx;
	}
	static inline constexpr size_type max_size_bytes() noexcept
	{
		constexpr size_type mx{::std::numeric_limits<size_type>::max() / sizeof(node_type) * sizeof(node_type)};
		return mx;
	}
	constexpr const_iterator begin() const noexcept
	{
		return {::fast_io::containers::details::rbtree_minimum(root_), rightmost_};
	}
	constexpr const_iterator cbegin() const noexcept
	{
		return this->begin();
	}
	constexpr const_iterator end() const noexcept
	{
		return {nullptr, rightmost_};
	}
	constexpr const_iterator cend() const noexcept
	{
		return this->end();
	}
	constexpr const_reverse_iterator rbegin() const noexcept
	{
		return const_reverse_iterator{this->cend()};
	}
	constexpr const_reverse_iterator crbegin() const noexcept
	{
		return this->rbegin();
	}
	constexpr const_reverse_iterator rend() const noexcept
	{
		return const_reverse_iterator{this->cbegin()};
	}
	constexpr const_reverse_iterator crend() const noexcept
	{
		return this->rend();
	}
	[[nodiscard]] inline constexpr bool is_not_found(const_iterator it) const noexcept
	{
		return it.node == nullptr;
	}
	constexpr const_iterator find(string_view_type key) const noexcept
	{
		return {::fast_io::containers::details::str_rbtree_find_node<key_node_base_type>(root_, key.ptr, key.n), rightmost_};
	}
	constexpr const_iterator find_key(string_view_type key) const noexcept
	{
		return this->find(key);
	}
	constexpr const_iterator lower_bound(string_view_type key) const noexcept
	{
		return {::fast_io::containers::details::str_rbtree_lower_bound_node<key_node_base_type>(root_, key.ptr, key.n), rightmost_};
	}
	constexpr const_iterator upper_bound(string_view_type key) const noexcept
	{
		return {::fast_io::containers::details::str_rbtree_upper_bound_node<key_node_base_type>(root_, key.ptr, key.n), rightmost_};
	}
	constexpr equal_range_result_t equal_range(string_view_type key) const noexcept
	{
		return {this->lower_bound(key), this->upper_bound(key)};
	}

	constexpr const_iterator nth_element(size_type n) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(throwing_violations)
	{
		if (this->size() <= n) [[unlikely]]
		{
			::fast_io::containers::details::violation_report_on_invalid_argument<throwing_violations>();
		}
		return this->nth_element_unchecked(n);
	}
	constexpr const_iterator nth_element_unchecked(size_type n) const noexcept
	{
		return {::fast_io::containers::details::ranked_rbtree_nth(root_, n), rightmost_};
	}
	constexpr bool insert_key(string_view_type key, mapped_type const &mapval)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_copy_constructible_v<mapped_type>)
	{
		return this->insert_unique_impl(key.ptr, key.n, mapval) != nullptr;
	}
	constexpr bool insert_key(string_view_type key, mapped_type &&mapval)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type>)
	{
		return this->insert_unique_impl(key.ptr, key.n, ::std::move(mapval)) != nullptr;
	}
	template <typename... Args>
		requires ::std::constructible_from<mapped_type, Args &&...>
	constexpr bool emplace_key(string_view_type key, Args &&...args)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_constructible_v<mapped_type, Args &&...>)
	{
		return this->insert_unique_impl(key.ptr, key.n, ::std::forward<Args>(args)...) != nullptr;
	}
	constexpr bool insert_key_or_assign(string_view_type key, mapped_type const &mapval)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_copy_constructible_v<mapped_type>)
	{
		auto *node{static_cast<node_type *>(::fast_io::containers::details::str_rbtree_find_node<key_node_base_type>(root_, key.ptr, key.n))};
		if (node != nullptr)
		{
			node->mapped_ptr()->~mapped_type();
			::new (static_cast<void *>(node->mapped_ptr())) mapped_type(mapval);
			return false;
		}
		this->insert_unique_impl(key.ptr, key.n, mapval);
		return true;
	}
	constexpr bool insert_key_or_assign(string_view_type key, mapped_type &&mapval)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type>)
	{
		auto *node{static_cast<node_type *>(::fast_io::containers::details::str_rbtree_find_node<key_node_base_type>(root_, key.ptr, key.n))};
		if (node != nullptr)
		{
			node->mapped_ptr()->~mapped_type();
			::new (static_cast<void *>(node->mapped_ptr())) mapped_type(::std::move(mapval));
			return false;
		}
		this->insert_unique_impl(key.ptr, key.n, ::std::move(mapval));
		return true;
	}
	template <typename... Args>
		requires ::std::constructible_from<mapped_type, Args &&...>
	constexpr bool emplace_key_or_assign(string_view_type key, Args &&...args)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_constructible_v<mapped_type, Args &&...>)
	{
		auto *node{static_cast<node_type *>(::fast_io::containers::details::str_rbtree_find_node<key_node_base_type>(root_, key.ptr, key.n))};
		if (node != nullptr)
		{
			node->mapped_ptr()->~mapped_type();
			::new (static_cast<void *>(node->mapped_ptr())) mapped_type(::std::forward<Args>(args)...);
			return false;
		}
		this->insert_unique_impl(key.ptr, key.n, ::std::forward<Args>(args)...);
		return true;
	}
	constexpr size_type erase_key(string_view_type key) noexcept
	{
		auto *node{static_cast<node_type *>(::fast_io::containers::details::str_rbtree_find_node<key_node_base_type>(root_, key.ptr, key.n))};
		if (node == nullptr)
		{
			return 0;
		}
		this->erase_node_base(node);
		return 1;
	}
	constexpr iterator erase(const_iterator iter) noexcept
	{
		if (iter.node == nullptr)
		{
			return this->end();
		}
		return {this->erase_node_base(static_cast<node_type *>(const_cast<::fast_io::containers::details::rbtree_node_base *>(iter.node))), rightmost_};
	}
	constexpr iterator erase(const_iterator first, const_iterator last) noexcept
	{
		if (first == last)
		{
			return first;
		}
		auto result{last};
		while (first != last)
		{
			first = this->erase(first);
		}
		return result;
	}
	constexpr void clear() noexcept
	{
		destroy_subtree(root_);
		root_ = nullptr;
		rightmost_ = nullptr;
		size_ = 0;
	}
	constexpr void clear_destroy() noexcept
	{
		this->clear();
	}
	constexpr void swap(basic_str_ranked_rbtree_map &other) noexcept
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
	}
	constexpr typename const_iterator::value_type front() const
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_on_violations<allocator_type>)
	{
		if (this->size_ == 0) [[unlikely]]
		{
			::fast_io::containers::details::violation_report_on_invalid_argument<::fast_io::containers::details::allocator_throws_on_violations<allocator_type>>();
		}
		return this->front_unchecked();
	}
	constexpr typename const_iterator::value_type back() const
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_on_violations<allocator_type>)
	{
		if (this->size_ == 0) [[unlikely]]
		{
			::fast_io::containers::details::violation_report_on_invalid_argument<::fast_io::containers::details::allocator_throws_on_violations<allocator_type>>();
		}
		return this->back_unchecked();
	}
	constexpr typename const_iterator::value_type front_unchecked() const noexcept
	{
		auto *node{static_cast<node_type *>(::fast_io::containers::details::rbtree_minimum(root_))};
		return {__builtin_addressof(node->key), node->mapped_ptr()};
	}
	constexpr typename const_iterator::value_type back_unchecked() const noexcept
	{
		auto *node{static_cast<node_type *>(rightmost_)};
		return {__builtin_addressof(node->key), node->mapped_ptr()};
	}
};

template <::std::integral chtype, typename mappedtype, typename Allocator>
constexpr void swap(basic_str_ranked_rbtree_map<chtype, mappedtype, Allocator> &a,
					basic_str_ranked_rbtree_map<chtype, mappedtype, Allocator> &b) noexcept
{
	a.swap(b);
}

template <::std::integral chtype, typename mappedtype, typename Allocator>
constexpr bool operator==(basic_str_ranked_rbtree_map<chtype, mappedtype, Allocator> const &lhs,
						  basic_str_ranked_rbtree_map<chtype, mappedtype, Allocator> const &rhs) noexcept
{
	return ::fast_io::algorithms::equal_iters(lhs.cbegin(), lhs.cend(), rhs.cbegin(), rhs.cend());
}

} // namespace fast_io::containers
