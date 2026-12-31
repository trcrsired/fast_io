#pragma once

namespace fast_io::containers::details
{

template <typename nodetype>
inline constexpr ::std::size_t str_btree_multi_node_lower_bound_pos(
	nodetype const *node, typename nodetype::char_type const *keystrptr, ::std::size_t keystrn) noexcept
{
	using char_type = typename nodetype::char_type;
	auto *b{node->keys}, *i{b}, *e{b + node->size};
	::fast_io::containers::basic_string_view<char_type> newkey(keystrptr, keystrn);
	for (; i != e; ++i)
	{
		if ((newkey <=> i->strvw()) <= 0)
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
	::fast_io::containers::basic_string_view<char_type> newkey(keystrptr, keystrn);
	for (; i != e; ++i)
	{
		if ((newkey <=> i->strvw()) < 0)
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
		   (node->keys[pos].strvw() <=>
			::fast_io::containers::basic_string_view<typename nodetype::char_type>(keystrptr, keystrn)) == 0;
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
