#pragma once

#include "ranked_rbtree_node.h"
#include "associative_string.h"

namespace fast_io::containers::details
{

template <typename iteratortype>
struct str_rbtree_equal_range_result
{
	iteratortype first;
	iteratortype second;
};

template <::std::integral chtype>
struct str_rbtree_key_node_base : rbtree_node_base
{
	using char_type = chtype;
	::fast_io::details::associative_string<char_type> key{};
};

template <::std::integral chtype>
struct str_ranked_rbtree_key_node_base : ranked_rbtree_node_base
{
	using char_type = chtype;
	::fast_io::details::associative_string<char_type> key{};
};

template <::std::integral chtype, typename mappedtype>
struct str_rbtree_map_iterator_proxy
{
	using char_type = chtype;
	using mapped_type = mappedtype;
	::fast_io::details::associative_string<char_type> const *key_{};
	mapped_type *mapped_{};

	constexpr ::fast_io::containers::basic_cstring_view<char_type> key() const noexcept
	{
		return key_->strvw();
	}
	constexpr mapped_type &mapped() const noexcept
	{
		return *mapped_;
	}
	constexpr str_rbtree_map_iterator_proxy const *operator->() const noexcept
	{
		return this;
	}
};

template <::std::integral chtype, typename mappedtype>
inline constexpr bool operator==(str_rbtree_map_iterator_proxy<chtype, mappedtype> const &a,
								 str_rbtree_map_iterator_proxy<chtype, mappedtype> const &b) noexcept
{
	return a.key() == b.key() && a.mapped() == b.mapped();
}

template <::std::integral chtype, typename mappedtype>
inline constexpr bool operator!=(str_rbtree_map_iterator_proxy<chtype, mappedtype> const &a,
								 str_rbtree_map_iterator_proxy<chtype, mappedtype> const &b) noexcept
{
	return !(a == b);
}

template <typename nodetype>
class str_rbtree_map_iterator
{
public:
	using node_type = nodetype;
	using char_type = typename nodetype::char_type;
	using mapped_type = typename nodetype::mapped_type;
	using value_type = str_rbtree_map_iterator_proxy<char_type, mapped_type>;
	using iterator_tag = ::std::bidirectional_iterator_tag;
	using difference_type = ::std::ptrdiff_t;

	::fast_io::containers::details::rbtree_node_base const *node{};
	::fast_io::containers::details::rbtree_node_base const *rightmost{};

	constexpr str_rbtree_map_iterator &operator++() noexcept
	{
		node = ::fast_io::containers::details::rbtree_next(node);
		return *this;
	}
	constexpr str_rbtree_map_iterator operator++(int) noexcept
	{
		auto tmp{*this};
		++*this;
		return tmp;
	}
	constexpr str_rbtree_map_iterator &operator--() noexcept
	{
		if (node == nullptr)
		{
			node = rightmost;
			return *this;
		}
		node = ::fast_io::containers::details::rbtree_prev(node);
		return *this;
	}
	constexpr str_rbtree_map_iterator operator--(int) noexcept
	{
		auto tmp{*this};
		--*this;
		return tmp;
	}
	constexpr value_type operator*() const noexcept
	{
		auto const *typed{static_cast<node_type const *>(node)};
		return {__builtin_addressof(typed->key),
				const_cast<node_type *>(typed)->mapped_ptr()};
	}
	constexpr value_type operator->() const noexcept
	{
		return **this;
	}
};

template <typename nodetype>
inline constexpr bool operator==(str_rbtree_map_iterator<nodetype> const &a,
								 str_rbtree_map_iterator<nodetype> const &b) noexcept
{
	return a.node == b.node;
}

template <typename nodetype>
inline constexpr bool operator!=(str_rbtree_map_iterator<nodetype> const &a,
								 str_rbtree_map_iterator<nodetype> const &b) noexcept
{
	return a.node != b.node;
}

template <::std::integral char_type>
inline constexpr int str_rbtree_compare_strings(
	char_type const *a, ::std::size_t an, char_type const *b, ::std::size_t bn) noexcept
{
	auto const cmp{::fast_io::algorithms::lexicographical_compare_three_way_iters(
		a, a + an, b, b + bn, ::fast_io::algorithms::compare_three_way{})};
	if (cmp < 0)
	{
		return -1;
	}
	if (cmp > 0)
	{
		return 1;
	}
	return 0;
}

template <::std::integral char_type>
inline constexpr int str_rbtree_compare_key(
	::fast_io::details::associative_string<char_type> const &node_key,
	char_type const *keyptr, ::std::size_t keylen) noexcept
{
	return ::fast_io::containers::details::str_rbtree_compare_strings<char_type>(
		node_key.ptr, node_key.n, keyptr, keylen);
}

template <typename key_node_base>
inline constexpr key_node_base *str_rbtree_find_node(
	rbtree_node_base *node,
	typename key_node_base::char_type const *keyptr, ::std::size_t keylen) noexcept
{
	using char_type = typename key_node_base::char_type;
	while (node != nullptr)
	{
		auto *typed{static_cast<key_node_base *>(node)};
		int const cmp{::fast_io::containers::details::str_rbtree_compare_key<char_type>(typed->key, keyptr, keylen)};
		if (cmp < 0)
		{
			node = node->right;
		}
		else if (cmp > 0)
		{
			node = node->left;
		}
		else
		{
			return typed;
		}
	}
	return nullptr;
}

template <typename key_node_base>
inline constexpr key_node_base const *str_rbtree_find_node(
	rbtree_node_base const *node,
	typename key_node_base::char_type const *keyptr, ::std::size_t keylen) noexcept
{
	using char_type = typename key_node_base::char_type;
	while (node != nullptr)
	{
		auto const *typed{static_cast<key_node_base const *>(node)};
		int const cmp{::fast_io::containers::details::str_rbtree_compare_key<char_type>(typed->key, keyptr, keylen)};
		if (cmp < 0)
		{
			node = node->right;
		}
		else if (cmp > 0)
		{
			node = node->left;
		}
		else
		{
			return typed;
		}
	}
	return nullptr;
}

template <typename key_node_base>
inline constexpr rbtree_node_base *str_rbtree_lower_bound_node(
	rbtree_node_base *node,
	typename key_node_base::char_type const *keyptr, ::std::size_t keylen) noexcept
{
	using char_type = typename key_node_base::char_type;
	rbtree_node_base *result{};
	while (node != nullptr)
	{
		auto *typed{static_cast<key_node_base *>(node)};
		if (::fast_io::containers::details::str_rbtree_compare_key<char_type>(typed->key, keyptr, keylen) < 0)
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

template <typename key_node_base>
inline constexpr rbtree_node_base const *str_rbtree_lower_bound_node(
	rbtree_node_base const *node,
	typename key_node_base::char_type const *keyptr, ::std::size_t keylen) noexcept
{
	using char_type = typename key_node_base::char_type;
	rbtree_node_base const *result{};
	while (node != nullptr)
	{
		auto const *typed{static_cast<key_node_base const *>(node)};
		if (::fast_io::containers::details::str_rbtree_compare_key<char_type>(typed->key, keyptr, keylen) < 0)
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

template <typename key_node_base>
inline constexpr rbtree_node_base *str_rbtree_upper_bound_node(
	rbtree_node_base *node,
	typename key_node_base::char_type const *keyptr, ::std::size_t keylen) noexcept
{
	using char_type = typename key_node_base::char_type;
	rbtree_node_base *result{};
	while (node != nullptr)
	{
		auto *typed{static_cast<key_node_base *>(node)};
		if (::fast_io::containers::details::str_rbtree_compare_key<char_type>(typed->key, keyptr, keylen) <= 0)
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

template <typename key_node_base>
inline constexpr rbtree_node_base const *str_rbtree_upper_bound_node(
	rbtree_node_base const *node,
	typename key_node_base::char_type const *keyptr, ::std::size_t keylen) noexcept
{
	using char_type = typename key_node_base::char_type;
	rbtree_node_base const *result{};
	while (node != nullptr)
	{
		auto const *typed{static_cast<key_node_base const *>(node)};
		if (::fast_io::containers::details::str_rbtree_compare_key<char_type>(typed->key, keyptr, keylen) <= 0)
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

} // namespace fast_io::containers::details
