#pragma once

#include "rbtree_node.h"

namespace fast_io::containers::details
{

struct ranked_rbtree_node_base : rbtree_node_base
{
	::std::size_t subtree_size{1};
};

inline constexpr ranked_rbtree_node_base *ranked_rbtree_node(rbtree_node_base *node) noexcept
{
	return static_cast<ranked_rbtree_node_base *>(node);
}

inline constexpr ranked_rbtree_node_base const *ranked_rbtree_node(rbtree_node_base const *node) noexcept
{
	return static_cast<ranked_rbtree_node_base const *>(node);
}

inline constexpr ::std::size_t ranked_rbtree_size(rbtree_node_base const *node) noexcept
{
	return node == nullptr ? 0u : ranked_rbtree_node(node)->subtree_size;
}

inline constexpr void ranked_rbtree_update_size(rbtree_node_base *node) noexcept
{
	auto *ranked{ranked_rbtree_node(node)};
	ranked->subtree_size = 1u + ranked_rbtree_size(ranked->left) + ranked_rbtree_size(ranked->right);
}

inline constexpr void ranked_rbtree_increment_ancestors(rbtree_node_base *node) noexcept
{
	while (node != nullptr)
	{
		++ranked_rbtree_node(node)->subtree_size;
		node = node->parent;
	}
}

inline constexpr void ranked_rbtree_decrement_ancestors(rbtree_node_base *node) noexcept
{
	while (node != nullptr)
	{
		--ranked_rbtree_node(node)->subtree_size;
		node = node->parent;
	}
}

inline constexpr void ranked_rbtree_rotate_left(rbtree_node_base *&root, rbtree_node_base *x) noexcept
{
	rbtree_node_base *y{x->right};
	rbtree_rotate_left(root, x);
	ranked_rbtree_update_size(x);
	ranked_rbtree_update_size(y);
}

inline constexpr void ranked_rbtree_rotate_right(rbtree_node_base *&root, rbtree_node_base *x) noexcept
{
	rbtree_node_base *y{x->left};
	rbtree_rotate_right(root, x);
	ranked_rbtree_update_size(x);
	ranked_rbtree_update_size(y);
}

inline constexpr void ranked_rbtree_insert_fixup(rbtree_node_base *&root, rbtree_node_base *z) noexcept
{
	while (z->parent != nullptr && z->parent->color == rbtree_color::red)
	{
		rbtree_node_base *parent{z->parent};
		rbtree_node_base *grandparent{parent->parent};
		if (parent == grandparent->left)
		{
			rbtree_node_base *uncle{grandparent->right};
			if (uncle != nullptr && uncle->color == rbtree_color::red)
			{
				parent->color = rbtree_color::black;
				uncle->color = rbtree_color::black;
				grandparent->color = rbtree_color::red;
				z = grandparent;
			}
			else
			{
				if (z == parent->right)
				{
					z = parent;
					ranked_rbtree_rotate_left(root, z);
					parent = z->parent;
					grandparent = parent->parent;
				}
				parent->color = rbtree_color::black;
				grandparent->color = rbtree_color::red;
				ranked_rbtree_rotate_right(root, grandparent);
			}
		}
		else
		{
			rbtree_node_base *uncle{grandparent->left};
			if (uncle != nullptr && uncle->color == rbtree_color::red)
			{
				parent->color = rbtree_color::black;
				uncle->color = rbtree_color::black;
				grandparent->color = rbtree_color::red;
				z = grandparent;
			}
			else
			{
				if (z == parent->left)
				{
					z = parent;
					ranked_rbtree_rotate_right(root, z);
					parent = z->parent;
					grandparent = parent->parent;
				}
				parent->color = rbtree_color::black;
				grandparent->color = rbtree_color::red;
				ranked_rbtree_rotate_left(root, grandparent);
			}
		}
	}
	if (root != nullptr)
	{
		root->color = rbtree_color::black;
	}
}

inline constexpr void ranked_rbtree_delete_fixup(rbtree_node_base *&root, rbtree_node_base *x,
												 rbtree_node_base *x_parent) noexcept
{
	while (x != root && rbtree_is_black(x))
	{
		rbtree_node_base *parent{x != nullptr ? x->parent : x_parent};
		if (parent == nullptr)
		{
			break;
		}
		if (parent->left == x)
		{
			rbtree_node_base *sibling{parent->right};
			if (rbtree_is_red(sibling))
			{
				sibling->color = rbtree_color::black;
				parent->color = rbtree_color::red;
				ranked_rbtree_rotate_left(root, parent);
				sibling = parent->right;
			}
			if (rbtree_is_black(sibling == nullptr ? nullptr : sibling->left) &&
				rbtree_is_black(sibling == nullptr ? nullptr : sibling->right))
			{
				if (sibling != nullptr)
				{
					sibling->color = rbtree_color::red;
				}
				x = parent;
				x_parent = x->parent;
			}
			else
			{
				if (rbtree_is_black(sibling == nullptr ? nullptr : sibling->right))
				{
					if (sibling != nullptr)
					{
						if (sibling->left != nullptr)
						{
							sibling->left->color = rbtree_color::black;
						}
						sibling->color = rbtree_color::red;
						ranked_rbtree_rotate_right(root, sibling);
					}
					sibling = parent->right;
				}
				if (sibling != nullptr)
				{
					sibling->color = parent->color;
					if (sibling->right != nullptr)
					{
						sibling->right->color = rbtree_color::black;
					}
					parent->color = rbtree_color::black;
					ranked_rbtree_rotate_left(root, parent);
				}
				x = root;
				x_parent = nullptr;
			}
		}
		else
		{
			rbtree_node_base *sibling{parent->left};
			if (rbtree_is_red(sibling))
			{
				sibling->color = rbtree_color::black;
				parent->color = rbtree_color::red;
				ranked_rbtree_rotate_right(root, parent);
				sibling = parent->left;
			}
			if (rbtree_is_black(sibling == nullptr ? nullptr : sibling->left) &&
				rbtree_is_black(sibling == nullptr ? nullptr : sibling->right))
			{
				if (sibling != nullptr)
				{
					sibling->color = rbtree_color::red;
				}
				x = parent;
				x_parent = x->parent;
			}
			else
			{
				if (rbtree_is_black(sibling == nullptr ? nullptr : sibling->left))
				{
					if (sibling != nullptr)
					{
						if (sibling->right != nullptr)
						{
							sibling->right->color = rbtree_color::black;
						}
						sibling->color = rbtree_color::red;
						ranked_rbtree_rotate_left(root, sibling);
					}
					sibling = parent->left;
				}
				if (sibling != nullptr)
				{
					sibling->color = parent->color;
					if (sibling->left != nullptr)
					{
						sibling->left->color = rbtree_color::black;
					}
					parent->color = rbtree_color::black;
					ranked_rbtree_rotate_right(root, parent);
				}
				x = root;
				x_parent = nullptr;
			}
		}
	}
	if (x != nullptr)
	{
		x->color = rbtree_color::black;
	}
}

inline constexpr void ranked_rbtree_erase_node(rbtree_node_base *&root, rbtree_node_base *z) noexcept
{
	rbtree_node_base *x{};
	rbtree_node_base *x_parent{};
	rbtree_color y_original_color{z->color};
	if (z->left == nullptr)
	{
		x = z->right;
		x_parent = z->parent;
		ranked_rbtree_decrement_ancestors(z->parent);
		rbtree_transplant(root, z, z->right);
	}
	else if (z->right == nullptr)
	{
		x = z->left;
		x_parent = z->parent;
		ranked_rbtree_decrement_ancestors(z->parent);
		rbtree_transplant(root, z, z->left);
	}
	else
	{
		rbtree_node_base *y{rbtree_minimum(z->right)};
		y_original_color = y->color;
		x = y->right;
		ranked_rbtree_decrement_ancestors(y->parent);
		if (y->parent == z)
		{
			x_parent = y;
		}
		else
		{
			x_parent = y->parent;
			rbtree_transplant(root, y, y->right);
			y->right = z->right;
			y->right->parent = y;
		}
		rbtree_transplant(root, z, y);
		y->left = z->left;
		y->left->parent = y;
		y->color = z->color;
		ranked_rbtree_update_size(y);
	}
	if (y_original_color == rbtree_color::black)
	{
		ranked_rbtree_delete_fixup(root, x, x_parent);
	}
}

inline constexpr rbtree_node_base *ranked_rbtree_nth(rbtree_node_base *node, ::std::size_t n) noexcept
{
	while (node != nullptr)
	{
		::std::size_t const left_size{ranked_rbtree_size(node->left)};
		if (n < left_size)
		{
			node = node->left;
			continue;
		}
		n -= left_size;
		if (n == 0)
		{
			return node;
		}
		--n;
		node = node->right;
	}
	return nullptr;
}

} // namespace fast_io::containers::details
