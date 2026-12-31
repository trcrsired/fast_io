#pragma once

namespace fast_io::containers::details
{
template <::std::integral char_type>
inline constexpr auto str_btree_multi_compare_keys(
	char_type const *a, ::std::size_t an, char_type const *b, ::std::size_t bn) noexcept
{
	return ::fast_io::algorithms::lexicographical_compare_three_way_iters(
		a, a + an, b, b + bn, ::fast_io::algorithms::compare_three_way{});
}


template <typename nodetype>
inline constexpr ::std::size_t str_btree_multi_node_lower_bound_pos(
	nodetype const *node, typename nodetype::char_type const *keystrptr, ::std::size_t keystrn) noexcept
{
	using char_type = typename nodetype::char_type;
	auto *b{node->keys}, *i{b}, *e{b + node->size};
	for (; i != e; ++i)
	{
		if (str_btree_multi_compare_keys(keystrptr, keystrn, i->ptr, i->n) <= 0)
		{
			break;
		}
	}
	return static_cast<::std::size_t>(i - b);
}

template <typename nodetype>
inline constexpr ::std::size_t str_btree_multi_node_upper_bound_pos(
	nodetype const *node, typename nodetype::char_type const *keystrptr, ::std::size_t keystrn) noexcept
{
	using char_type = typename nodetype::char_type;
	auto *b{node->keys}, *i{b}, *e{b + node->size};
	for (; i != e; ++i)
	{
		if (str_btree_multi_compare_keys(keystrptr, keystrn, i->ptr, i->n) < 0)
		{
			break;
		}
	}
	return static_cast<::std::size_t>(i - b);
}

template <typename nodetype>
inline constexpr ::fast_io::containers::details::find_btree_insert_result str_btree_multi_lower_bound(
	nodetype *node, typename nodetype::char_type const *keystrptr, ::std::size_t keystrn) noexcept
{
	::fast_io::containers::details::find_btree_insert_result result{};
	while (node != nullptr)
	{
		auto const pos{::fast_io::containers::details::str_btree_multi_node_lower_bound_pos(node, keystrptr, keystrn)};
		if (pos < node->size)
		{
			result = {node, pos};
		}
		if (node->leaf)
		{
			break;
		}
		node = node->childrens[pos];
	}
	return result;
}

template <typename nodetype>
inline constexpr ::fast_io::containers::details::find_btree_insert_result str_btree_multi_upper_bound(
	nodetype *node, typename nodetype::char_type const *keystrptr, ::std::size_t keystrn) noexcept
{
	::fast_io::containers::details::find_btree_insert_result result{};
	while (node != nullptr)
	{
		auto const pos{::fast_io::containers::details::str_btree_multi_node_upper_bound_pos(node, keystrptr, keystrn)};
		if (pos < node->size)
		{
			result = {node, pos};
		}
		if (node->leaf)
		{
			break;
		}
		node = node->childrens[pos];
	}
	return result;
}

template <typename nodetype>
inline constexpr bool str_btree_multi_key_equal(nodetype const *node, ::std::size_t pos,
												typename nodetype::char_type const *keystrptr, ::std::size_t keystrn) noexcept
{
	return node != nullptr && pos < node->size &&
		   str_btree_multi_compare_keys(node->keys[pos].ptr, node->keys[pos].n, keystrptr, keystrn) == 0;
}

template <typename nodetype>
inline constexpr ::fast_io::containers::details::find_btree_insert_result str_btree_multi_find(
	nodetype *node, typename nodetype::char_type const *keystrptr, ::std::size_t keystrn) noexcept
{
	auto result{::fast_io::containers::details::str_btree_multi_lower_bound(node, keystrptr, keystrn)};
	if (result.node != nullptr &&
		::fast_io::containers::details::str_btree_multi_key_equal(static_cast<nodetype *>(result.node), result.pos,
																   keystrptr, keystrn))
	{
		return result;
	}
	return {};
}

} // namespace fast_io::containers::details
