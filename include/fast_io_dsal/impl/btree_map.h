#pragma once

namespace fast_io::containers::details
{

template <typename key_type, typename mapped_type>
struct btree_map_entry
{
	key_type first;
#if __has_cpp_attribute(msvc::no_unique_address)
	[[msvc::no_unique_address]]
#elif __has_cpp_attribute(no_unique_address)
	[[no_unique_address]]
#endif
	mapped_type second;

	constexpr btree_map_entry() requires(::std::default_initializable<key_type> &&
										 ::std::default_initializable<mapped_type>) = default;

	template <typename K, typename V>
		requires(::std::constructible_from<key_type, K &&> &&
				 ::std::constructible_from<mapped_type, V &&>)
	constexpr btree_map_entry(K &&k, V &&v)
		noexcept(::std::is_nothrow_constructible_v<key_type, K &&> &&
				 ::std::is_nothrow_constructible_v<mapped_type, V &&>)
		: first(::std::forward<K>(k)), second(::std::forward<V>(v))
	{
	}
};

template <::std::size_t keys_number>
struct btree_map_node_base
{
	::std::size_t size{};
	bool leaf{true};
	btree_map_node_base *parent{};
	::std::size_t parent_pos{};
	btree_map_node_base *children[keys_number + 1u]{};

	constexpr btree_map_node_base *leftmost_node() noexcept
	{
		btree_map_node_base *node{this};
		while (!node->leaf)
		{
			node = node->children[0];
		}
		return node;
	}
	constexpr btree_map_node_base const *leftmost_node() const noexcept
	{
		btree_map_node_base const *node{this};
		while (!node->leaf)
		{
			node = node->children[0];
		}
		return node;
	}

	constexpr btree_map_node_base *rightmost_node() noexcept
	{
		btree_map_node_base *node{this};
		while (!node->leaf)
		{
			node = node->children[node->size];
		}
		return node;
	}
	constexpr btree_map_node_base const *rightmost_node() const noexcept
	{
		btree_map_node_base const *node{this};
		while (!node->leaf)
		{
			node = node->children[node->size];
		}
		return node;
	}

	constexpr btree_map_node_base *next(::std::size_t &pos) noexcept
	{
		btree_map_node_base *node{this};
		if (!node->leaf)
		{
			node = node->children[pos + 1u];
			while (!node->leaf)
			{
				node = node->children[0];
			}
			pos = 0;
			return node;
		}
		if (pos + 1u < node->size)
		{
			++pos;
			return node;
		}
		while (node->parent != nullptr)
		{
			btree_map_node_base *parent{node->parent};
			::std::size_t const child_pos{node->parent_pos};
			node = parent;
			if (child_pos < parent->size)
			{
				pos = child_pos;
				return parent;
			}
		}
		pos = 0;
		return nullptr;
	}
	constexpr btree_map_node_base const *next(::std::size_t &pos) const noexcept
	{
		btree_map_node_base const *node{this};
		if (!node->leaf)
		{
			node = node->children[pos + 1u];
			while (!node->leaf)
			{
				node = node->children[0];
			}
			pos = 0;
			return node;
		}
		if (pos + 1u < node->size)
		{
			++pos;
			return node;
		}
		while (node->parent != nullptr)
		{
			btree_map_node_base const *parent{node->parent};
			::std::size_t const child_pos{node->parent_pos};
			node = parent;
			if (child_pos < parent->size)
			{
				pos = child_pos;
				return parent;
			}
		}
		pos = 0;
		return nullptr;
	}

	constexpr btree_map_node_base *prev(::std::size_t &pos) noexcept
	{
		btree_map_node_base *node{this};
		if (!node->leaf)
		{
			node = node->children[pos];
			while (!node->leaf)
			{
				node = node->children[node->size];
			}
			pos = node->size - 1u;
			return node;
		}
		if (pos != 0)
		{
			--pos;
			return node;
		}
		while (node->parent != nullptr)
		{
			btree_map_node_base *parent{node->parent};
			::std::size_t const child_pos{node->parent_pos};
			node = parent;
			if (child_pos != 0)
			{
				pos = child_pos - 1u;
				return parent;
			}
		}
		return node;
	}
	constexpr btree_map_node_base const *prev(::std::size_t &pos) const noexcept
	{
		btree_map_node_base const *node{this};
		if (!node->leaf)
		{
			node = node->children[pos];
			while (!node->leaf)
			{
				node = node->children[node->size];
			}
			pos = node->size - 1u;
			return node;
		}
		if (pos != 0)
		{
			--pos;
			return node;
		}
		while (node->parent != nullptr)
		{
			btree_map_node_base const *parent{node->parent};
			::std::size_t const child_pos{node->parent_pos};
			node = parent;
			if (child_pos != 0)
			{
				pos = child_pos - 1u;
				return parent;
			}
		}
		return node;
	}

	constexpr void set_child_links() noexcept
	{
		if (leaf)
		{
			return;
		}
		for (::std::size_t i{}; i <= size; ++i)
		{
			btree_map_node_base *child{children[i]};
			if (child != nullptr)
			{
				child->parent = this;
				child->parent_pos = i;
			}
		}
	}
};

template <typename entry_type, ::std::size_t keys_number>
struct btree_map_node : btree_map_node_base<keys_number>
{
	using entry_type_t = entry_type;
	using node_base_type = btree_map_node_base<keys_number>;

	alignas(entry_type) unsigned char storage[sizeof(entry_type) * keys_number];

	inline constexpr entry_type *entries() noexcept
	{
		return reinterpret_cast<entry_type *>(storage);
	}
	inline constexpr entry_type const *entries() const noexcept
	{
		return reinterpret_cast<entry_type const *>(storage);
	}
};

} // namespace fast_io::containers::details

namespace fast_io::containers
{

template <typename KeyType, typename MappedType,
		  typename Compare = ::fast_io::algorithms::compare_three_way,
		  typename Allocator = ::fast_io::native_global_allocator,
		  ::std::size_t keys_number = 16u>
	requires(keys_number >= 4u && (keys_number & 1u) == 0u &&
			 ::std::is_nothrow_destructible_v<KeyType> &&
			 ::std::is_nothrow_destructible_v<MappedType> &&
			 ::std::is_nothrow_move_constructible_v<KeyType> &&
			 ::std::is_nothrow_move_constructible_v<MappedType> &&
			 ::std::is_nothrow_move_assignable_v<KeyType> &&
			 ::std::is_nothrow_move_assignable_v<MappedType> &&
			 ::fast_io::containers::details::valid_container_comparator<Compare, KeyType>)
class basic_btree_map
{
public:
	using key_type = KeyType;
	using mapped_type = MappedType;
	using entry_type = ::fast_io::containers::details::btree_map_entry<KeyType, MappedType>;
	using node_base_type = ::fast_io::containers::details::btree_map_node_base<keys_number>;
	using node_type = ::fast_io::containers::details::btree_map_node<entry_type, keys_number>;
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

	static inline constexpr ::std::size_t half_keys{keys_number / 2u};
	static inline constexpr ::std::size_t min_keys{half_keys - 1u};

private:
	inline constexpr entry_type &entry(node_type *node, size_type pos) const noexcept
	{
		return node->entries()[pos];
	}
	inline constexpr entry_type const &entry(node_type const *node, size_type pos) const noexcept
	{
		return node->entries()[pos];
	}

	inline constexpr void destroy_entry(node_type *node, size_type pos) const noexcept
	{
		entry(node, pos).~entry_type();
	}

	template <typename... Args>
	inline constexpr void construct_entry(node_type *node, size_type pos, Args &&...args) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(!::std::is_nothrow_constructible_v<entry_type, Args &&...>)
	{
		::new (static_cast<void *>(__builtin_addressof(entry(node, pos))))
			entry_type(::std::forward<Args>(args)...);
	}

	inline constexpr void move_construct_entry(node_type *dst, size_type dpos,
											   node_type *src, size_type spos) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(!::std::is_nothrow_move_constructible_v<entry_type>)
	{
		construct_entry(dst, dpos, ::std::move(entry(src, spos)));
	}

	inline constexpr node_type *allocate_node(bool leaf) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type>)
	{
		node_type *node{::fast_io::containers::details::container_allocate<typed_allocator_type, node_type>(allochdl, 1)};
		::new (static_cast<void *>(node)) node_type{};
		node->leaf = leaf;
		return node;
	}

	inline constexpr void deallocate_node(node_type *node) const noexcept
	{
		node->~node_type();
		::fast_io::containers::details::container_deallocate_n<typed_allocator_type>(allochdl, node, 1);
	}

	inline constexpr void destroy_subtree(node_type *node) const noexcept
	{
		if (node == nullptr)
		{
			return;
		}
		if (!node->leaf)
		{
			for (size_type i{}; i <= node->size; ++i)
			{
				destroy_subtree(static_cast<node_type *>(node->children[i]));
			}
		}
		for (size_type i{}; i != node->size; ++i)
		{
			destroy_entry(node, i);
		}
		deallocate_node(node);
	}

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

	inline constexpr size_type lower_bound_pos(node_type const *node, KeyType const &key,
											   bool &found) const
	{
		size_type lo{};
		size_type hi{node->size};
		while (lo < hi)
		{
			size_type const mid{lo + (hi - lo) / 2u};
			int const cmp{compare_key(entry(node, mid).first, key)};
			if (cmp < 0)
			{
				lo = mid + 1u;
			}
			else
			{
				hi = mid;
			}
		}
		found = lo < node->size && equal_values(entry(node, lo).first, key);
		return lo;
	}

	inline constexpr void set_child_links(node_type *node) const noexcept
	{
		if (node != nullptr)
		{
			node->set_child_links();
		}
	}

public:
	template <bool is_const>
	class basic_iterator
	{
		using node_pointer = ::std::conditional_t<is_const, node_type const *, node_type *>;

		node_pointer node_{};
		size_type pos_{};
		node_pointer end_node_{};

		friend basic_btree_map;

	public:
		using iterator_category = ::std::bidirectional_iterator_tag;
		using value_type = entry_type;
		using difference_type = ::std::ptrdiff_t;
		using reference = ::std::conditional_t<is_const, entry_type const &, entry_type &>;
		using pointer = ::std::conditional_t<is_const, entry_type const *, entry_type *>;

		constexpr basic_iterator() noexcept = default;
		constexpr basic_iterator(node_pointer node, size_type pos, node_pointer end_node = nullptr) noexcept
			: node_{node}, pos_{pos}, end_node_{end_node}
		{
		}
		template <bool other_const>
			requires(is_const && !other_const)
		constexpr basic_iterator(basic_iterator<other_const> const &other) noexcept
			: node_{other.node_}, pos_{other.pos_}, end_node_{other.end_node_}
		{
		}

		constexpr reference operator*() const noexcept
		{
			return node_->entries()[pos_];
		}
		constexpr pointer operator->() const noexcept
		{
			return __builtin_addressof(node_->entries()[pos_]);
		}

		constexpr basic_iterator &operator++() noexcept
		{
			if (node_ == nullptr)
			{
				return *this;
			}
			node_pointer old_node{node_};
			node_ = static_cast<node_pointer>(node_->next(pos_));
			if (node_ == nullptr)
			{
				end_node_ = old_node;
			}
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
				if (end_node_ != nullptr)
				{
					node_ = end_node_;
					pos_ = end_node_->size - 1u;
				}
				return *this;
			}
			node_ = static_cast<node_pointer>(node_->prev(pos_));
			return *this;
		}

		constexpr basic_iterator operator--(int) noexcept
		{
			auto temp{*this};
			--(*this);
			return temp;
		}

		constexpr bool operator==(basic_iterator const &other) const noexcept
		{
			return node_ == other.node_ && pos_ == other.pos_;
		}
		constexpr bool operator!=(basic_iterator const &other) const noexcept
		{
			return !(*this == other);
		}
	};

	using iterator = basic_iterator<false>;
	using const_iterator = basic_iterator<true>;
	using reverse_iterator = ::std::reverse_iterator<iterator>;
	using const_reverse_iterator = ::std::reverse_iterator<const_iterator>;

private:
	node_type *root_{};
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

	inline constexpr void shift_entries_right(node_type *node, size_type pos) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(!::std::is_nothrow_move_constructible_v<entry_type>)
	{
		for (size_type i{node->size}; i > pos; --i)
		{
			move_construct_entry(node, i, node, i - 1u);
			destroy_entry(node, i - 1u);
		}
		++node->size;
	}

	inline constexpr void shift_entries_left_after_destroy(node_type *node, size_type pos) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(!::std::is_nothrow_move_constructible_v<entry_type>)
	{
		for (size_type i{pos}; i + 1u < node->size; ++i)
		{
			construct_entry(node, i, ::std::move(entry(node, i + 1u)));
			destroy_entry(node, i + 1u);
		}
		--node->size;
	}

	inline constexpr void erase_entry_at(node_type *node, size_type pos) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(!::std::is_nothrow_move_constructible_v<entry_type>)
	{
		destroy_entry(node, pos);
		shift_entries_left_after_destroy(node, pos);
	}

	inline constexpr void insert_entry_at(node_type *node, size_type pos, KeyType const &key,
										  MappedType const &value) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(!::std::is_nothrow_copy_constructible_v<entry_type>)
	{
		shift_entries_right(node, pos);
		construct_entry(node, pos, key, value);
	}

	inline constexpr void insert_entry_at(node_type *node, size_type pos, KeyType &&key,
										  MappedType &&value) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(!::std::is_nothrow_move_constructible_v<entry_type>)
	{
		shift_entries_right(node, pos);
		construct_entry(node, pos, ::std::move(key), ::std::move(value));
	}

	inline constexpr void split_child(node_type *parent, size_type child_index) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_move_constructible_v<entry_type>)
	{
		node_type *full{static_cast<node_type *>(parent->children[child_index])};
		node_type *right{allocate_node(full->leaf)};
		size_type const mid{half_keys};
		size_type const right_size{keys_number - mid - 1u};
		right->size = right_size;
		for (size_type i{}; i != right_size; ++i)
		{
			move_construct_entry(right, i, full, mid + 1u + i);
			destroy_entry(full, mid + 1u + i);
		}
		if (!full->leaf)
		{
			for (size_type i{}; i <= right_size; ++i)
			{
				right->children[i] = full->children[mid + 1u + i];
				full->children[mid + 1u + i] = nullptr;
			}
			set_child_links(right);
		}

		// Promote full[mid] into parent[child_index], shifting parent right.
		shift_entries_right(parent, child_index);
		move_construct_entry(parent, child_index, full, mid);
		destroy_entry(full, mid);

		// Shift parent's child pointers to make room for right.
		for (size_type i{parent->size - 1u}; i > child_index; --i)
		{
			parent->children[i + 1u] = parent->children[i];
		}
		parent->children[child_index + 1u] = right;
		full->size = mid;
		full->parent = parent;
		full->parent_pos = child_index;
		right->parent = parent;
		right->parent_pos = child_index + 1u;
		set_child_links(parent);
	}

	inline constexpr iterator insert_unique(KeyType const &key, MappedType const &value)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_copy_constructible_v<entry_type>)
	{
		return insert_unique_impl(key, value);
	}

	inline constexpr iterator insert_unique(KeyType &&key, MappedType &&value)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_move_constructible_v<entry_type>)
	{
		return insert_unique_impl(::std::move(key), ::std::move(value));
	}

	template <typename K, typename V>
	inline constexpr iterator insert_unique_impl(K &&key, V &&value)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_constructible_v<entry_type, K &&, V &&> ||
									   !::std::is_nothrow_move_constructible_v<entry_type>)
	{
		KeyType const &key_ref{key};
		if (root_ == nullptr)
		{
			node_type *node{allocate_node(true)};
			node->size = 1;
			construct_entry(node, 0, ::std::forward<K>(key), ::std::forward<V>(value));
			root_ = node;
			size_ = 1;
			return iterator{root_, 0};
		}
		if (root_->size == keys_number)
		{
			node_type *new_root{allocate_node(false)};
			new_root->children[0] = root_;
			root_->parent = new_root;
			root_->parent_pos = 0;
			split_child(new_root, 0);
			root_ = new_root;
		}
		node_type *node{root_};
		for (;;)
		{
			bool found{};
			size_type pos{lower_bound_pos(node, key_ref, found)};
			if (found)
			{
				return iterator{nullptr, 0};
			}
			if (node->leaf)
			{
				insert_entry_at(node, pos, ::std::forward<K>(key), ::std::forward<V>(value));
				++size_;
				return iterator{node, pos};
			}
			node_type *child{static_cast<node_type *>(node->children[pos])};
			if (child->size == keys_number)
			{
				split_child(node, pos);
				found = false;
				pos = lower_bound_pos(node, key_ref, found);
				if (found)
				{
					return iterator{nullptr, 0};
				}
				child = static_cast<node_type *>(node->children[pos]);
			}
			node = child;
		}
	}

	inline constexpr void borrow_from_left(node_type *node) const noexcept
	{
		// This helper is only called with noexcept move operations in practice;
		// declared noexcept to keep erase simple. Constraint requires move assignment.
		node_type *parent{static_cast<node_type *>(node->parent)};
		size_type const idx{node->parent_pos};
		node_type *left{static_cast<node_type *>(parent->children[idx - 1u])};
		size_type const old_node_size{node->size};

		// Move parent separator to front of node.
		shift_entries_right(node, 0);
		construct_entry(node, 0, ::std::move(entry(parent, idx - 1u)));
		destroy_entry(parent, idx - 1u);
		// Move left's last entry into parent separator slot.
		construct_entry(parent, idx - 1u, ::std::move(entry(left, left->size - 1u)));
		destroy_entry(left, left->size - 1u);
		--left->size;

		if (!node->leaf)
		{
			for (size_type i{old_node_size + 1u}; i != 0; --i)
			{
				node->children[i] = node->children[i - 1u];
			}
			node->children[0] = left->children[left->size + 1u];
			left->children[left->size + 1u] = nullptr;
			set_child_links(node);
			set_child_links(left);
		}
	}

	inline constexpr void borrow_from_right(node_type *node) const noexcept
	{
		node_type *parent{static_cast<node_type *>(node->parent)};
		size_type const idx{node->parent_pos};
		node_type *right{static_cast<node_type *>(parent->children[idx + 1u])};
		size_type const old_node_size{node->size};

		construct_entry(node, old_node_size, ::std::move(entry(parent, idx)));
		destroy_entry(parent, idx);
		++node->size;
		construct_entry(parent, idx, ::std::move(entry(right, 0)));
		destroy_entry(right, 0);
		shift_entries_left_after_destroy(right, 0);
		if (!node->leaf)
		{
			node->children[old_node_size + 1u] = right->children[0];
			for (size_type i{}; i != right->size + 1u; ++i)
			{
				right->children[i] = right->children[i + 1u];
			}
			right->children[right->size + 1u] = nullptr;
			set_child_links(node);
			set_child_links(right);
		}
	}

	inline constexpr void merge_children(node_type *parent, size_type left_index) const noexcept
	{
		node_type *left{static_cast<node_type *>(parent->children[left_index])};
		node_type *right{static_cast<node_type *>(parent->children[left_index + 1u])};

		construct_entry(left, left->size, ::std::move(entry(parent, left_index)));
		destroy_entry(parent, left_index);
		++left->size;
		for (size_type i{}; i != right->size; ++i)
		{
			construct_entry(left, left->size, ::std::move(entry(right, i)));
			destroy_entry(right, i);
			++left->size;
		}
		if (!left->leaf)
		{
			size_type const child_base{left->size - right->size};
			for (size_type i{}; i <= right->size; ++i)
			{
				left->children[child_base + i] = right->children[i];
				right->children[i] = nullptr;
			}
			set_child_links(left);
		}

		// Remove parent key and right child pointer.
		shift_entries_left_after_destroy(parent, left_index);
		for (size_type i{left_index + 1u}; i < parent->size + 1u; ++i)
		{
			parent->children[i] = parent->children[i + 1u];
		}
		parent->children[parent->size + 1u] = nullptr;
		deallocate_node(right);
		set_child_links(parent);
	}

	inline constexpr void rebalance_after_erase(node_type *node) noexcept
	{
		while (node != root_ && node->size < min_keys)
		{
			node_type *parent{static_cast<node_type *>(node->parent)};
			size_type const idx{node->parent_pos};
			if (idx != 0 && parent->children[idx - 1u]->size > min_keys)
			{
				borrow_from_left(node);
				return;
			}
			if (idx < parent->size && parent->children[idx + 1u]->size > min_keys)
			{
				borrow_from_right(node);
				return;
			}
			if (idx != 0)
			{
				merge_children(parent, idx - 1u);
			}
			else
			{
				merge_children(parent, idx);
			}
			node = parent;
		}
		if (root_ != nullptr && root_->size == 0)
		{
			if (root_->leaf)
			{
				deallocate_node(root_);
				root_ = nullptr;
			}
			else
			{
				node_type *new_root{static_cast<node_type *>(root_->children[0])};
				deallocate_node(root_);
				root_ = new_root;
				root_->parent = nullptr;
				root_->parent_pos = 0;
			}
		}
	}

	node_type *erase_at_node(node_type *node, size_type pos) noexcept
	{
		if (node->leaf)
		{
			erase_entry_at(node, pos);
			return node;
		}
		node_type *pred{static_cast<node_type *>(node->children[pos])};
		while (!pred->leaf)
		{
			pred = static_cast<node_type *>(pred->children[pred->size]);
		}
		size_type const pred_pos{pred->size - 1u};
		entry(node, pos) = ::std::move(entry(pred, pred_pos));
		destroy_entry(pred, pred_pos);
		--pred->size;
		return pred;
	}

	inline constexpr node_type *leftmost_node(node_type *node) const noexcept
	{
		return node == nullptr ? nullptr : static_cast<node_type *>(node->leftmost_node());
	}
	inline constexpr node_type const *leftmost_node(node_type const *node) const noexcept
	{
		return node == nullptr ? nullptr : static_cast<node_type const *>(node->leftmost_node());
	}
	inline constexpr node_type *rightmost_node(node_type *node) const noexcept
	{
		return node == nullptr ? nullptr : static_cast<node_type *>(node->rightmost_node());
	}
	inline constexpr node_type const *rightmost_node(node_type const *node) const noexcept
	{
		return node == nullptr ? nullptr : static_cast<node_type const *>(node->rightmost_node());
	}

public:
	constexpr basic_btree_map() noexcept
		requires(!alloc_with_status && !comparator_with_status)
	= default;
	explicit constexpr basic_btree_map(handle_type hdl) noexcept
		requires(alloc_with_status && !comparator_with_status)
		: allochdl{hdl}
	{
	}
	explicit constexpr basic_btree_map(compare_type cmp) noexcept
		requires(!alloc_with_status && comparator_with_status)
		: comparator_{cmp}
	{
	}
	explicit constexpr basic_btree_map(handle_type hdl, compare_type cmp) noexcept
		requires(alloc_with_status && comparator_with_status)
		: allochdl{hdl}, comparator_{cmp}
	{
	}

	inline constexpr basic_btree_map(basic_btree_map const &other)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_copy_constructible_v<entry_type> ||
									   !::std::is_nothrow_move_constructible_v<entry_type>)
		: allochdl{other.allochdl}, comparator_{other.comparator_}
	{
		for (auto const &item : other)
		{
			insert_unique(item.first, item.second);
		}
	}

	inline constexpr basic_btree_map(basic_btree_map &&other) noexcept
		: root_{other.root_}, size_{other.size_},
		  allochdl{other.allochdl}, comparator_{other.comparator_}
	{
		other.root_ = nullptr;
		other.size_ = 0;
	}

	inline constexpr basic_btree_map &operator=(basic_btree_map const &other)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_copy_constructible_v<entry_type> ||
									   !::std::is_nothrow_move_constructible_v<entry_type>)
	{
		if (this != __builtin_addressof(other))
		{
			clear();
			allochdl = other.allochdl;
			comparator_ = other.comparator_;
			for (auto const &item : other)
			{
				insert_unique(item.first, item.second);
			}
		}
		return *this;
	}

	inline constexpr basic_btree_map &operator=(basic_btree_map &&other) noexcept
	{
		if (this != __builtin_addressof(other))
		{
			clear();
			root_ = other.root_;
			size_ = other.size_;
			allochdl = other.allochdl;
			comparator_ = other.comparator_;
			other.root_ = nullptr;
			other.size_ = 0;
		}
		return *this;
	}

	inline constexpr ~basic_btree_map() noexcept
	{
		clear();
	}

	inline constexpr void clear() noexcept
	{
		destroy_subtree(root_);
		root_ = nullptr;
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

	inline constexpr iterator begin() noexcept
	{
		node_type *node{leftmost_node(root_)};
		return node == nullptr ? iterator{} : iterator{node, 0};
	}
	inline constexpr const_iterator begin() const noexcept
	{
		node_type const *node{leftmost_node(root_)};
		return node == nullptr ? const_iterator{} : const_iterator{node, 0};
	}
	inline constexpr const_iterator cbegin() const noexcept
	{
		return begin();
	}
	inline constexpr iterator end() noexcept
	{
		return iterator{nullptr, 0, rightmost_node(root_)};
	}
	inline constexpr const_iterator end() const noexcept
	{
		return const_iterator{nullptr, 0, rightmost_node(root_)};
	}
	inline constexpr const_iterator cend() const noexcept
	{
		return const_iterator{nullptr, 0, rightmost_node(root_)};
	}
	[[nodiscard]] inline constexpr bool is_not_found(const_iterator it) const noexcept
	{
		return it.node_ == nullptr;
	}

	inline constexpr iterator find(KeyType const &key)
	{
		node_type *node{root_};
		while (node != nullptr)
		{
			bool found{};
			size_type const pos{lower_bound_pos(node, key, found)};
			if (found)
			{
				return iterator{node, pos};
			}
			if (node->leaf)
			{
				break;
			}
			node = static_cast<node_type *>(node->children[pos]);
		}
		return iterator{};
	}
	inline constexpr const_iterator find(KeyType const &key) const
	{
		node_type const *node{root_};
		while (node != nullptr)
		{
			bool found{};
			size_type const pos{lower_bound_pos(node, key, found)};
			if (found)
			{
				return const_iterator{node, pos};
			}
			if (node->leaf)
			{
				break;
			}
			node = static_cast<node_type const *>(node->children[pos]);
		}
		return const_iterator{};
	}
	inline constexpr bool contains(KeyType const &key) const
	{
		return find(key) != end();
	}

	inline constexpr iterator lower_bound(KeyType const &key)
	{
		node_type *node{root_};
		node_type *result_node{nullptr};
		size_type result_pos{};
		while (node != nullptr)
		{
			bool found{};
			size_type const pos{lower_bound_pos(node, key, found)};
			if (found)
			{
				return iterator{node, pos};
			}
			if (pos < node->size)
			{
				result_node = node;
				result_pos = pos;
			}
			if (node->leaf)
			{
				break;
			}
			node = static_cast<node_type *>(node->children[pos]);
		}
		return result_node == nullptr ? iterator{} : iterator{result_node, result_pos};
	}
	inline constexpr const_iterator lower_bound(KeyType const &key) const
	{
		node_type const *node{root_};
		node_type const *result_node{nullptr};
		size_type result_pos{};
		while (node != nullptr)
		{
			bool found{};
			size_type const pos{lower_bound_pos(node, key, found)};
			if (found)
			{
				return const_iterator{node, pos};
			}
			if (pos < node->size)
			{
				result_node = node;
				result_pos = pos;
			}
			if (node->leaf)
			{
				break;
			}
			node = static_cast<node_type const *>(node->children[pos]);
		}
		return result_node == nullptr ? const_iterator{} : const_iterator{result_node, result_pos};
	}

	inline constexpr bool insert(KeyType const &key, MappedType const &value)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_copy_constructible_v<entry_type> ||
									   !::std::is_nothrow_move_constructible_v<entry_type>)
	{
		return this->insert_unique(key, value).node_ != nullptr;
	}
	inline constexpr bool insert(KeyType &&key, MappedType &&value)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_move_constructible_v<entry_type>)
	{
		return this->insert_unique(::std::move(key), ::std::move(value)).node_ != nullptr;
	}

	template <typename... Args>
		requires ::std::constructible_from<MappedType, Args &&...>
	inline constexpr bool emplace(KeyType const &key, Args &&...args)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_constructible_v<MappedType, Args &&...> ||
									   !::std::is_nothrow_move_constructible_v<entry_type>)
	{
		MappedType value(::std::forward<Args>(args)...);
		return this->insert_unique(key, ::std::move(value)).node_ != nullptr;
	}

	template <typename... Args>
		requires ::std::constructible_from<MappedType, Args &&...>
	inline constexpr bool emplace(KeyType &&key, Args &&...args)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_constructible_v<MappedType, Args &&...> ||
									   !::std::is_nothrow_move_constructible_v<entry_type>)
	{
		MappedType value(::std::forward<Args>(args)...);
		return this->insert_unique(::std::move(key), ::std::move(value)).node_ != nullptr;
	}

	inline constexpr bool insert_or_assign(KeyType const &key, MappedType const &value)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_copy_constructible_v<entry_type> ||
									   !::std::is_nothrow_copy_assignable_v<MappedType>)
	{
		iterator it{find(key)};
		if (it.node_ != nullptr)
		{
			it->second = value;
			return false;
		}
		insert_unique(key, value);
		return true;
	}

	inline constexpr bool insert_or_assign(KeyType &&key, MappedType &&value)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> ||
									   !::std::is_nothrow_move_constructible_v<entry_type> ||
									   !::std::is_nothrow_move_assignable_v<MappedType>)
	{
		iterator it{find(key)};
		if (it.node_ != nullptr)
		{
			it->second = ::std::move(value);
			return false;
		}
		insert_unique(::std::move(key), ::std::move(value));
		return true;
	}

	inline constexpr iterator erase(const_iterator pos)
	{
		if (pos.node_ == nullptr)
		{
			return end();
		}
		if constexpr (::std::copy_constructible<KeyType>)
		{
			auto next{pos};
			++next;
			if (next.node_ != nullptr)
			{
				KeyType const next_key{next->first};
				node_type *target{erase_at_node(const_cast<node_type *>(pos.node_), pos.pos_)};
				--size_;
				rebalance_after_erase(target);
				return find(next_key);
			}
		}
		node_type *target{erase_at_node(const_cast<node_type *>(pos.node_), pos.pos_)};
		--size_;
		rebalance_after_erase(target);
		return end();
	}

	inline constexpr size_type erase_key(KeyType const &key)
	{
		iterator it{find(key)};
		if (it.node_ == nullptr)
		{
			return 0;
		}
		node_type *target{erase_at_node(it.node_, it.pos_)};
		--size_;
		rebalance_after_erase(target);
		return 1;
	}

	inline constexpr void swap(basic_btree_map &other) noexcept
	{
		auto const root{root_};
		auto const sz{size_};
		root_ = other.root_;
		size_ = other.size_;
		other.root_ = root;
		other.size_ = sz;

		auto const hdl{allochdl};
		allochdl = other.allochdl;
		other.allochdl = hdl;
		auto const cmp{comparator_};
		comparator_ = other.comparator_;
		other.comparator_ = cmp;
	}
};

template <typename KeyType, typename MappedType, typename Compare, typename Allocator, ::std::size_t keys_number>
inline constexpr void swap(basic_btree_map<KeyType, MappedType, Compare, Allocator, keys_number> &lhs,
						   basic_btree_map<KeyType, MappedType, Compare, Allocator, keys_number> &rhs) noexcept
{
	lhs.swap(rhs);
}

} // namespace fast_io::containers
