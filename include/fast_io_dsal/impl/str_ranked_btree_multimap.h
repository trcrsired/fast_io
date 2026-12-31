#pragma once

namespace fast_io::containers::details
{

template <typename allocator_type, ::std::size_t keys_number, typename nodetype, typename mappedarg>
inline constexpr void str_ranked_btree_multimap_insert_key_with_root(
	::fast_io::containers::details::btree_imp &imp,
	typename nodetype::char_type const *keystrptr, ::std::size_t keystrn,
	mappedarg &&mapped, ::fast_io::containers::details::container_handle_type<allocator_type> allochdl)
	FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> || !::std::is_nothrow_constructible_v<typename nodetype::mapped_type, mappedarg &&>)
{
	using char_type = typename nodetype::char_type;
	using mapped_type = typename nodetype::mapped_type;
	using typed_allocator_type = ::fast_io::typed_generic_allocator_adapter<allocator_type, nodetype>;
	auto node{static_cast<nodetype *>(imp.root)};
	if (node == nullptr)
	{
		node = ::fast_io::containers::details::container_allocate<typed_allocator_type, nodetype>(allochdl, 1);
		node->size = 1;
		node->leaf = true;
		node->parent = nullptr;
		node->parent_pos = 0;
		node->subtree_size = 1;
		*(node->keys) = ::fast_io::details::create_associative_string<allocator_type, char_type>(allochdl, keystrptr, keystrn);
		::new (static_cast<void *>(node->values)) mapped_type(::std::forward<mappedarg>(mapped));
		imp.rightmost = imp.leftmost = imp.root = node;
		return;
	}
	::std::size_t pos;
	for (;;)
	{
		pos = ::fast_io::containers::details::str_btree_multi_node_upper_bound_pos(node, keystrptr, keystrn);
		++node->subtree_size;
		if (node->leaf)
		{
			break;
		}
		node = node->childrens[pos];
	}
	auto tempkey{::fast_io::details::create_associative_string<allocator_type, char_type>(allochdl, keystrptr, keystrn)};
	auto const n{node->size};
	if (n != keys_number)
	{
		auto keys{node->keys};
		auto keysit{keys + pos};
		::fast_io::algorithms::copy_iters(keysit, keys + n, keysit + 1);
		*keysit = tempkey;
		::fast_io::containers::details::str_btree_map_values_insert_at(
			node->values, pos, n, ::std::forward<mappedarg>(mapped));
		++node->size;
		return;
	}
	::fast_io::containers::details::str_ranked_btree_map_insert_key_cold<allocator_type, keys_number, nodetype, mappedarg>(
		node, pos, tempkey.ptr, tempkey.n, ::std::forward<mappedarg>(mapped), imp, allochdl);
}

template <typename allocator_type, ::std::size_t keys_number, typename nodetype>
inline constexpr void str_ranked_btree_multimap_erase_at(
	::fast_io::containers::details::btree_imp &imp, void *found_ptr, ::std::size_t found_pos, ::fast_io::containers::details::container_handle_type<allocator_type> allochdl) noexcept
{
	using char_type = typename nodetype::char_type;
	using mapped_type = typename nodetype::mapped_type;
	using typed_allocator_type = ::fast_io::typed_generic_allocator_adapter<allocator_type, nodetype>;
	constexpr ::std::size_t min_keys{(keys_number >> 1u) - 1u};
	auto target_node{static_cast<nodetype *>(found_ptr)};
	auto target_keys{target_node->keys};
	auto target_values{target_node->values};
	auto target_parent{target_node->parent};
	if (target_node->leaf)
	{
		for (auto n{target_node}; n; n = n->parent)
		{
			--n->subtree_size;
		}
		::fast_io::details::deallocate_associative_string<allocator_type, char_type>(
			allochdl, target_keys[found_pos].ptr, target_keys[found_pos].n);
		::fast_io::algorithms::copy_iters(target_keys + found_pos + 1, target_keys + target_node->size, target_keys + found_pos);
		::fast_io::containers::details::str_btree_map_values_erase_at(target_values, found_pos, target_node->size);
		--target_node->size;
		if (target_parent == nullptr)
		{
			if (target_node->size == 0)
			{
				::fast_io::containers::details::container_deallocate_n<typed_allocator_type>(allochdl, target_node, 1);
				imp = {};
			}
			return;
		}
		if (target_node->size >= min_keys)
		{
			return;
		}
		::std::size_t parent_pos{target_node->parent_pos};
		::std::size_t parent_size{target_parent->size};
		if (parent_pos != parent_size)
		{
			auto right_sibling{target_parent->childrens[parent_pos + 1]};
			if (right_sibling->size > min_keys)
			{
				target_keys[target_node->size] = target_parent->keys[parent_pos];
				::new (static_cast<void *>(target_values + target_node->size))
					mapped_type(::std::move(target_parent->values[parent_pos]));
				++target_node->size;
				target_parent->keys[parent_pos] = right_sibling->keys[0];
				target_parent->values[parent_pos] = ::std::move(right_sibling->values[0]);
				::fast_io::algorithms::copy_iters(
					right_sibling->keys + 1, right_sibling->keys + right_sibling->size, right_sibling->keys);
				::fast_io::containers::details::str_btree_map_values_erase_at(
					right_sibling->values, 0, right_sibling->size);
				--right_sibling->size;
				::fast_io::containers::details::str_ranked_btree_recompute_subtree_size(target_node);
				::fast_io::containers::details::str_ranked_btree_recompute_subtree_size(right_sibling);
				return;
			}
		}
		if (parent_pos != 0)
		{
			auto left_sibling{target_parent->childrens[parent_pos - 1]};
			if (left_sibling->size > min_keys)
			{
				::fast_io::algorithms::copy_iters(target_keys, target_keys + target_node->size, target_keys + 1);
				target_keys[0] = target_parent->keys[parent_pos - 1];
				::fast_io::containers::details::str_btree_map_values_insert_at(
					target_values, 0, target_node->size, ::std::move(target_parent->values[parent_pos - 1]));
				++target_node->size;
				target_parent->keys[parent_pos - 1] = left_sibling->keys[left_sibling->size - 1];
				target_parent->values[parent_pos - 1] = ::std::move(left_sibling->values[left_sibling->size - 1]);
				::std::destroy_at(left_sibling->values + (left_sibling->size - 1u));
				--left_sibling->size;
				::fast_io::containers::details::str_ranked_btree_recompute_subtree_size(target_node);
				::fast_io::containers::details::str_ranked_btree_recompute_subtree_size(left_sibling);
				return;
			}
		}
		bool const merge_with_right{parent_pos != parent_size};
		nodetype *merged_target{};
		nodetype *merged_victim{};
		::std::size_t parent_key_index{};
		if (merge_with_right)
		{
			merged_target = target_node;
			merged_victim = target_parent->childrens[parent_pos + 1];
			parent_key_index = parent_pos;
			merged_target->keys[merged_target->size] = target_parent->keys[parent_key_index];
			::new (static_cast<void *>(merged_target->values + merged_target->size))
				mapped_type(::std::move(target_parent->values[parent_key_index]));
			::fast_io::algorithms::non_overlapped_copy_iters(
				merged_victim->keys, merged_victim->keys + merged_victim->size,
				merged_target->keys + merged_target->size + 1);
			::fast_io::containers::details::str_btree_map_uninit_move(
				merged_victim->values, merged_victim->values + merged_victim->size,
				merged_target->values + merged_target->size + 1);
			merged_target->size += merged_victim->size + 1;
		}
		else
		{
			merged_target = target_parent->childrens[parent_pos - 1];
			merged_victim = target_node;
			parent_key_index = parent_pos - 1;
			merged_target->keys[merged_target->size] = target_parent->keys[parent_key_index];
			::new (static_cast<void *>(merged_target->values + merged_target->size))
				mapped_type(::std::move(target_parent->values[parent_key_index]));
			::fast_io::algorithms::non_overlapped_copy_iters(
				target_keys, target_keys + target_node->size,
				merged_target->keys + merged_target->size + 1);
			::fast_io::containers::details::str_btree_map_uninit_move(
				target_values, target_values + target_node->size,
				merged_target->values + merged_target->size + 1);
			merged_target->size += target_node->size + 1;
		}
		merged_target->subtree_size += merged_victim->subtree_size + 1u;
		for (auto v{merged_victim->values}, ved{merged_victim->values + merged_victim->size}; v != ved; ++v)
		{
			::std::destroy_at(v);
		}
		::fast_io::containers::details::container_deallocate_n<typed_allocator_type>(allochdl, merged_victim, 1);
		if (merged_victim == imp.rightmost)
		{
			imp.rightmost = merged_target;
		}
		if (merged_victim == imp.leftmost)
		{
			imp.leftmost = merged_target;
		}
		::fast_io::algorithms::copy_iters(
			target_parent->keys + parent_key_index + 1, target_parent->keys + parent_size,
			target_parent->keys + parent_key_index);
		::fast_io::containers::details::str_btree_map_values_erase_at(
			target_parent->values, parent_key_index, parent_size);
		::fast_io::algorithms::copy_iters(
			target_parent->childrens + parent_key_index + 2, target_parent->childrens + parent_size + 1,
			target_parent->childrens + parent_key_index + 1);
		--target_parent->size;
		for (::std::size_t i{parent_key_index + 1}; i <= target_parent->size; ++i)
		{
			auto ch{target_parent->childrens[i]};
			if (ch)
			{
				ch->parent_pos = i;
			}
		}
		::fast_io::containers::details::str_ranked_btree_map_erase_underflow<allocator_type, keys_number, nodetype>(
			imp, target_parent, allochdl);
		return;
	}
	auto internal_node{target_node};
	::std::size_t const internal_key_index{found_pos};
	auto descend{internal_node->childrens[internal_key_index]};
	for (auto n{internal_node}; n; n = n->parent)
	{
		--n->subtree_size;
	}
	for (;;)
	{
		--descend->subtree_size;
		if (descend->leaf)
		{
			break;
		}
		descend = descend->childrens[descend->size];
	}
	auto const descend_size{descend->size};
	::fast_io::details::deallocate_associative_string<allocator_type, char_type>(
		allochdl, internal_node->keys[internal_key_index].ptr, internal_node->keys[internal_key_index].n);
	internal_node->keys[internal_key_index] = descend->keys[descend_size - 1u];
	internal_node->values[internal_key_index] = ::std::move(descend->values[descend_size - 1u]);
	::std::destroy_at(descend->values + (descend_size - 1u));
	--descend->size;
	if (descend->parent && descend->size < min_keys)
	{
		::fast_io::containers::details::str_ranked_btree_map_erase_underflow<allocator_type, keys_number, nodetype>(
			imp, descend->parent, allochdl);
	}
}

} // namespace fast_io::containers::details

namespace fast_io::containers
{

template <::std::integral chtype, typename mappedtype, typename Allocator, ::std::size_t keys_number = 16>
	requires((keys_number != 0) && ((keys_number & 1) == 0) &&
			 ::std::is_nothrow_move_constructible_v<mappedtype> &&
			 ::std::is_nothrow_move_assignable_v<mappedtype>)
class basic_str_ranked_btree_multimap
{
	using node_type = ::fast_io::containers::details::str_ranked_btree_map_node<chtype, mappedtype, keys_number>;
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
	using value_type = ::fast_io::containers::basic_str_ranked_btree_map_key_mapped_pair<char_type, mapped_type>;
	using initializer_list_pair_type = ::fast_io::containers::basic_str_ranked_btree_map_key_mapped_initializer_list_pair<char_type, mapped_type>;
	using const_iterator = ::fast_io::containers::details::str_ranked_btree_map_iterator<char_type, mapped_type, keys_number>;
	using iterator = const_iterator;
	using equal_range_result_t = ::fast_io::containers::details::equal_range_result_t<const_iterator>;
	using const_reverse_iterator = ::std::reverse_iterator<const_iterator>;
	using reverse_iterator = const_reverse_iterator;
	using size_type = ::std::size_t;
	using difference_type = ::std::ptrdiff_t;

#ifndef __INTELLISENSE__
#if __has_cpp_attribute(msvc::no_unique_address)
	[[msvc::no_unique_address]]
#elif __has_cpp_attribute(no_unique_address)
	[[no_unique_address]]
#endif
#endif
	handle_type allochdl{};
	::fast_io::containers::details::btree_imp imp{};

	constexpr basic_str_ranked_btree_multimap() noexcept
		requires(!alloc_with_status)
	= default;
	explicit constexpr basic_str_ranked_btree_multimap(handle_type hdl) noexcept
		requires(alloc_with_status)
		: allochdl{hdl}
	{
	}

	constexpr basic_str_ranked_btree_multimap(basic_str_ranked_btree_multimap const &other)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> || !::std::is_nothrow_copy_constructible_v<mapped_type>)
		: allochdl{other.allochdl}
	{
		for (auto it{other.cbegin()}, ed{other.cend()}; it != ed; ++it)
		{
			this->insert_key(it->key(), it->mapped());
		}
	}
	constexpr basic_str_ranked_btree_multimap &operator=(basic_str_ranked_btree_multimap const &other)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> || !::std::is_nothrow_copy_constructible_v<mapped_type>)
	{
		if (this != ::std::addressof(other))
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

	explicit constexpr basic_str_ranked_btree_multimap(::std::initializer_list<initializer_list_pair_type> ilist)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> || !::std::is_nothrow_copy_constructible_v<mapped_type>)
		requires(!alloc_with_status)
	{
		for (auto const &e : ilist)
		{
			this->insert_key(e.key(), e.mapped());
		}
	}

	explicit constexpr basic_str_ranked_btree_multimap(handle_type hdl, ::std::initializer_list<initializer_list_pair_type> ilist)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> || !::std::is_nothrow_copy_constructible_v<mapped_type>)
		requires(alloc_with_status)
		: allochdl{hdl}
	{
		for (auto const &e : ilist)
		{
			this->insert_key(e.key(), e.mapped());
		}
	}

	template <::std::ranges::range R>
		requires(!alloc_with_status && ::fast_io::containers::details::str_btree_map_range_has_key_mapped_val<chtype, mappedtype, R>)
	explicit constexpr basic_str_ranked_btree_multimap(::fast_io::freestanding::from_range_t, R &&rg)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> || !::std::is_nothrow_copy_constructible_v<mapped_type>)
	{
		for (auto const &e : rg)
		{
			this->insert_key(e.key(), e.mapped());
		}
	}

	template <::std::ranges::range R>
		requires(alloc_with_status && ::fast_io::containers::details::str_btree_map_range_has_key_mapped_val<chtype, mappedtype, R>)
	explicit constexpr basic_str_ranked_btree_multimap(handle_type hdl, ::fast_io::freestanding::from_range_t, R &&rg)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> || !::std::is_nothrow_copy_constructible_v<mapped_type>)
		: allochdl{hdl}
	{
		for (auto const &e : rg)
		{
			this->insert_key(e.key(), e.mapped());
		}
	}

	constexpr bool contains(string_view_type key) const noexcept
	{
		auto result{::fast_io::containers::details::str_btree_multi_find(
			static_cast<node_type *>(this->imp.root), key.ptr, key.n)};
		return result.node != nullptr;
	}
	constexpr size_type count(string_view_type key) const noexcept
	{
		size_type result{};
		auto it{this->lower_bound(key)};
		auto const ed{this->cend()};
		while (it != ed && it->key() == key)
		{
			++result;
			++it;
		}
		return result;
	}
	constexpr size_type size() const noexcept
	{
		auto root{static_cast<node_type const *>(this->imp.root)};
		return root == nullptr ? size_type{} : root->subtree_size;
	}
	constexpr const_iterator find(string_view_type key) const noexcept
	{
		auto [ptr, pos]{::fast_io::containers::details::str_btree_multi_find(
			static_cast<node_type *>(this->imp.root), key.ptr, key.n)};
		return {ptr, pos, this->imp.rightmost};
	}
	constexpr const_iterator find_key(string_view_type key) const noexcept
	{
		return this->find(key);
	}
	constexpr const_iterator lower_bound(string_view_type key) const noexcept
	{
		auto [ptr, pos]{::fast_io::containers::details::str_btree_multi_lower_bound(
			static_cast<node_type *>(this->imp.root), key.ptr, key.n)};
		return {ptr, pos, this->imp.rightmost};
	}
	constexpr const_iterator upper_bound(string_view_type key) const noexcept
	{
		auto [ptr, pos]{::fast_io::containers::details::str_btree_multi_upper_bound(
			static_cast<node_type *>(this->imp.root), key.ptr, key.n)};
		return {ptr, pos, this->imp.rightmost};
	}
	constexpr equal_range_result_t equal_range(string_view_type key) const noexcept
	{
		return {this->lower_bound(key), this->upper_bound(key)};
	}

	constexpr const_iterator nth_element(size_type n) const
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_on_violations<allocator_type>)
	{
		if (this->size() <= n) [[unlikely]]
		{
			::fast_io::containers::details::violation_report_on_invalid_argument<::fast_io::containers::details::allocator_throws_on_violations<allocator_type>>();
		}
		return this->nth_element_unchecked(n);
	}
	constexpr const_iterator nth_element_unchecked(size_type n) const noexcept
	{
		auto [ptr, pos]{::fast_io::containers::details::str_ranked_btree_nth_element(
			static_cast<node_type *>(this->imp.root), n)};
		return {ptr, pos, this->imp.rightmost};
	}
	constexpr bool is_empty() const noexcept
	{
		return this->imp.root == nullptr;
	}
	constexpr size_type erase_key(string_view_type key) noexcept
	{
		size_type erased{};
		while (::fast_io::containers::details::str_ranked_btree_map_erase<allocator_type, keys_number, node_type>(
			this->imp, key.ptr, key.n, allochdl))
		{
			++erased;
		}
		return erased;
	}
	constexpr iterator insert_key(string_view_type key, mapped_type const &mapval)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> || !::std::is_nothrow_copy_constructible_v<mapped_type>)
	{
		::fast_io::containers::details::str_ranked_btree_multimap_insert_key_with_root<allocator_type, keys_number, node_type>(
			this->imp, key.ptr, key.n, mapval, allochdl);
		auto result{this->upper_bound(key)};
		--result;
		return result;
	}
	constexpr iterator insert_key(string_view_type key, mapped_type &&mapval)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type>)
	{
		::fast_io::containers::details::str_ranked_btree_multimap_insert_key_with_root<allocator_type, keys_number, node_type>(
			this->imp, key.ptr, key.n, ::std::move(mapval), allochdl);
		auto result{this->upper_bound(key)};
		--result;
		return result;
	}
	template <typename... Args>
		requires ::std::constructible_from<mapped_type, Args &&...>
	constexpr iterator emplace_key(string_view_type key, Args &&...args)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> || !::std::is_nothrow_constructible_v<mapped_type, Args &&...>)
	{
		::fast_io::containers::details::str_ranked_btree_multimap_insert_key_with_root<allocator_type, keys_number, node_type>(
			this->imp, key.ptr, key.n, mapped_type(::std::forward<Args>(args)...), allochdl);
		auto result{this->upper_bound(key)};
		--result;
		return result;
	}
	constexpr iterator insert_key_hint(const_iterator, string_view_type key, mapped_type const &mapval)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> || !::std::is_nothrow_copy_constructible_v<mapped_type>)
	{
		return this->insert_key(key, mapval);
	}
	constexpr iterator insert_key_hint(const_iterator, string_view_type key, mapped_type &&mapval)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type>)
	{
		return this->insert_key(key, ::std::move(mapval));
	}
	template <::std::ranges::range R>
		requires(::fast_io::containers::details::str_btree_map_range_has_key_mapped_val<chtype, mappedtype, R>)
	constexpr void insert_range(R &&rg)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> || !::std::is_nothrow_copy_constructible_v<mapped_type>)
	{
		for (auto const &e : rg)
		{
			this->insert_key(e.key(), e.mapped());
		}
	}
	constexpr void insert_range(::std::initializer_list<initializer_list_pair_type> ilist)
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_any<allocator_type> || !::std::is_nothrow_copy_constructible_v<mapped_type>)
	{
		for (auto const &e : ilist)
		{
			this->insert_key(e.key(), e.mapped());
		}
	}
	constexpr iterator erase(const_iterator iter) noexcept
	{
		if (iter.node.ptr == nullptr)
		{
			return this->end();
		}
		auto succ{iter};
		++succ;
		if (succ == this->cend())
		{
			this->erase_one_at(iter.node.ptr, iter.node.pos);
			return this->end();
		}
		cstring_view_type const next_key{succ->key()};
		cstring_view_type const erased_key{iter->key()};
		bool const same_key{next_key == erased_key};
		size_type ordinal{};
		if (same_key)
		{
			auto scan{this->lower_bound(erased_key)};
			while (scan.node.ptr != iter.node.ptr || scan.node.pos != iter.node.pos)
			{
				++ordinal;
				++scan;
			}
		}
		this->erase_one_at(iter.node.ptr, iter.node.pos);
		auto result{this->lower_bound(next_key)};
		while (ordinal != 0)
		{
			++result;
			--ordinal;
		}
		return result;
	}
	constexpr iterator erase(const_iterator first, const_iterator last) noexcept
	{
		if (first == last)
		{
			return first;
		}
		if (last == this->cend())
		{
			while (first != this->cend())
			{
				first = this->erase(first);
			}
			return this->end();
		}
		cstring_view_type const last_key{last->key()};
		size_type ordinal{};
		for (auto scan{this->lower_bound(last_key)};
			 scan.node.ptr != last.node.ptr || scan.node.pos != last.node.pos; ++scan)
		{
			++ordinal;
		}
		for (;;)
		{
			auto current_last{this->lower_bound(last_key)};
			for (size_type i{}; i != ordinal; ++i)
			{
				++current_last;
			}
			if (first.node.ptr == current_last.node.ptr && first.node.pos == current_last.node.pos)
			{
				return first;
			}
			bool const same_key{first->key() == last_key};
			first = this->erase(first);
			if (same_key && ordinal != 0)
			{
				--ordinal;
			}
		}
	}
	constexpr void swap(basic_str_ranked_btree_multimap &other) noexcept
	{
		auto const tmp{this->imp};
		this->imp = other.imp;
		other.imp = tmp;
		auto const hdl{allochdl};
		allochdl = other.allochdl;
		other.allochdl = hdl;
	}

private:
	constexpr void erase_one_at(void const *node_ptr, size_type pos) noexcept
	{
		::fast_io::containers::details::str_ranked_btree_multimap_erase_at<allocator_type, keys_number, node_type>(
			this->imp, const_cast<void *>(node_ptr), pos, allochdl);
	}
	inline constexpr void clear_node(void *nodev) const noexcept
	{
		auto node{static_cast<node_type *>(nodev)};
		if (node == nullptr)
		{
			return;
		}
		::std::size_t const n{node->size};
		for (::std::size_t i{}; i != n; ++i)
		{
			if (!node->leaf)
			{
				clear_node(node->childrens[i]);
			}
			auto ki{node->keys[i]};
			using char_allocator_type = ::fast_io::typed_generic_allocator_adapter<untyped_allocator_type, char_type>;
			::fast_io::containers::details::container_deallocate_n<char_allocator_type>(
				allochdl, const_cast<char_type *>(ki.ptr), static_cast<::std::size_t>(ki.n + 1u));
			::std::destroy_at(node->values + i);
		}
		if (!node->leaf)
		{
			clear_node(node->childrens[n]);
		}
		::fast_io::containers::details::container_deallocate_n<typed_allocator_type>(allochdl, node, 1);
	}

public:
	constexpr void clear() noexcept
	{
		clear_node(this->imp.root);
		this->imp = {};
	}
	constexpr void clear_destroy() noexcept
	{
		this->clear();
	}
	constexpr basic_str_ranked_btree_multimap(basic_str_ranked_btree_multimap &&other) noexcept
		: allochdl{other.allochdl}, imp(other.imp)
	{
		other.imp = {};
	}
	constexpr basic_str_ranked_btree_multimap &operator=(basic_str_ranked_btree_multimap &&other) noexcept
	{
		if (__builtin_addressof(other) == this)
		{
			return *this;
		}
		this->clear();
		this->imp = other.imp;
		allochdl = other.allochdl;
		other.imp = {};
		return *this;
	}
	constexpr const_iterator cbegin() const noexcept
	{
		return {this->imp.leftmost, 0, this->imp.rightmost};
	}
	constexpr const_iterator cend() const noexcept
	{
		return {nullptr, 0, this->imp.rightmost};
	}
	[[nodiscard]] inline constexpr bool is_not_found(const_iterator it) const noexcept
	{
		return it.node.ptr == nullptr;
	}
	constexpr const_iterator begin() const noexcept
	{
		return this->cbegin();
	}
	constexpr const_iterator end() const noexcept
	{
		return this->cend();
	}
	constexpr const_reverse_iterator crbegin() const noexcept
	{
		return reverse_iterator(cend());
	}
	constexpr const_reverse_iterator crend() const noexcept
	{
		return reverse_iterator(cbegin());
	}
	constexpr const_reverse_iterator rbegin() const noexcept
	{
		return this->crbegin();
	}
	constexpr const_reverse_iterator rend() const noexcept
	{
		return this->crend();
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
	constexpr typename const_iterator::value_type front() const
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_on_violations<allocator_type>)
	{
		if (this->imp.leftmost == nullptr) [[unlikely]]
		{
			::fast_io::containers::details::violation_report_on_invalid_argument<::fast_io::containers::details::allocator_throws_on_violations<allocator_type>>();
		}
		return this->front_unchecked();
	}
	constexpr typename const_iterator::value_type back() const
		FAST_IO_HERBCEPTIONS_THROWS_IF(::fast_io::containers::details::allocator_throws_on_violations<allocator_type>)
	{
		if (this->imp.rightmost == nullptr) [[unlikely]]
		{
			::fast_io::containers::details::violation_report_on_invalid_argument<::fast_io::containers::details::allocator_throws_on_violations<allocator_type>>();
		}
		return this->back_unchecked();
	}
	constexpr typename const_iterator::value_type front_unchecked() const noexcept
	{
		return {this->imp.leftmost, 0};
	}
	constexpr typename const_iterator::value_type back_unchecked() const noexcept
	{
		auto node{static_cast<node_type const *>(this->imp.rightmost)};
		return {this->imp.rightmost, ::std::size_t{node->size - 1u}};
	}
	constexpr ~basic_str_ranked_btree_multimap() noexcept
	{
		clear_node(this->imp.root);
	}
};

template <::std::integral chtype, typename mappedtype, typename Allocator, ::std::size_t keys_number>
constexpr void swap(::fast_io::containers::basic_str_ranked_btree_multimap<chtype, mappedtype, Allocator, keys_number> &a,
					::fast_io::containers::basic_str_ranked_btree_multimap<chtype, mappedtype, Allocator, keys_number> &b) noexcept
{
	a.swap(b);
}

template <::std::integral chtype, typename mappedtype, typename Allocator, ::std::size_t keys_number>
constexpr bool operator==(::fast_io::containers::basic_str_ranked_btree_multimap<chtype, mappedtype, Allocator, keys_number> const &lhs,
						  ::fast_io::containers::basic_str_ranked_btree_multimap<chtype, mappedtype, Allocator, keys_number> const &rhs) noexcept
{
	return ::fast_io::algorithms::equal_iters(lhs.cbegin(), lhs.cend(), rhs.cbegin(), rhs.cend());
}

#if __cpp_impl_three_way_comparison >= 201907L
template <::std::integral chtype, typename mappedtype, typename Allocator, ::std::size_t keys_number>
constexpr auto operator<=>(::fast_io::containers::basic_str_ranked_btree_multimap<chtype, mappedtype, Allocator, keys_number> const &lhs,
						   ::fast_io::containers::basic_str_ranked_btree_multimap<chtype, mappedtype, Allocator, keys_number> const &rhs) noexcept
{
	return ::fast_io::algorithms::lexicographical_compare_three_way_iters(lhs.cbegin(), lhs.cend(), rhs.cbegin(), rhs.cend());
}
#endif

} // namespace fast_io::containers
