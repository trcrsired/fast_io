#pragma once

namespace fast_io::containers::details
{

enum class rbtree_color : unsigned char
{
	black,
	red
};

struct rbtree_node_base
{
	rbtree_node_base *parent{};
	rbtree_node_base *left{};
	rbtree_node_base *right{};
	rbtree_color color{rbtree_color::red};
};

inline constexpr bool rbtree_is_black(rbtree_node_base const *node) noexcept
{
	return node == nullptr || node->color == rbtree_color::black;
}

inline constexpr bool rbtree_is_red(rbtree_node_base const *node) noexcept
{
	return node != nullptr && node->color == rbtree_color::red;
}

inline constexpr rbtree_node_base *rbtree_minimum(rbtree_node_base *node) noexcept
{
	if (node == nullptr)
	{
		return nullptr;
	}
	while (node->left != nullptr)
	{
		node = node->left;
	}
	return node;
}

inline constexpr rbtree_node_base const *rbtree_minimum(rbtree_node_base const *node) noexcept
{
	if (node == nullptr)
	{
		return nullptr;
	}
	while (node->left != nullptr)
	{
		node = node->left;
	}
	return node;
}

inline constexpr rbtree_node_base *rbtree_maximum(rbtree_node_base *node) noexcept
{
	if (node == nullptr)
	{
		return nullptr;
	}
	while (node->right != nullptr)
	{
		node = node->right;
	}
	return node;
}

inline constexpr rbtree_node_base const *rbtree_maximum(rbtree_node_base const *node) noexcept
{
	if (node == nullptr)
	{
		return nullptr;
	}
	while (node->right != nullptr)
	{
		node = node->right;
	}
	return node;
}

inline constexpr rbtree_node_base *rbtree_next(rbtree_node_base *node) noexcept
{
	if (node == nullptr)
	{
		return nullptr;
	}
	if (node->right != nullptr)
	{
		return rbtree_minimum(node->right);
	}
	rbtree_node_base *parent{node->parent};
	while (parent != nullptr && node == parent->right)
	{
		node = parent;
		parent = parent->parent;
	}
	return parent;
}

inline constexpr rbtree_node_base const *rbtree_next(rbtree_node_base const *node) noexcept
{
	if (node == nullptr)
	{
		return nullptr;
	}
	if (node->right != nullptr)
	{
		return rbtree_minimum(node->right);
	}
	rbtree_node_base const *parent{node->parent};
	while (parent != nullptr && node == parent->right)
	{
		node = parent;
		parent = parent->parent;
	}
	return parent;
}

inline constexpr rbtree_node_base *rbtree_prev(rbtree_node_base *node) noexcept
{
	if (node == nullptr)
	{
		return nullptr;
	}
	if (node->left != nullptr)
	{
		return rbtree_maximum(node->left);
	}
	rbtree_node_base *parent{node->parent};
	while (parent != nullptr && node == parent->left)
	{
		node = parent;
		parent = parent->parent;
	}
	return parent;
}

inline constexpr rbtree_node_base const *rbtree_prev(rbtree_node_base const *node) noexcept
{
	if (node == nullptr)
	{
		return nullptr;
	}
	if (node->left != nullptr)
	{
		return rbtree_maximum(node->left);
	}
	rbtree_node_base const *parent{node->parent};
	while (parent != nullptr && node == parent->left)
	{
		node = parent;
		parent = parent->parent;
	}
	return parent;
}

inline constexpr void rbtree_rotate_left(rbtree_node_base *&root, rbtree_node_base *x) noexcept
{
	rbtree_node_base *y{x->right};
	rbtree_node_base *beta{y->left};
	rbtree_node_base *parent{x->parent};
	y->parent = parent;
	if (parent == nullptr)
	{
		root = y;
	}
	else if (parent->left == x)
	{
		parent->left = y;
	}
	else
	{
		parent->right = y;
	}
	y->left = x;
	x->parent = y;
	x->right = beta;
	if (beta != nullptr)
	{
		beta->parent = x;
	}
}

inline constexpr void rbtree_rotate_right(rbtree_node_base *&root, rbtree_node_base *x) noexcept
{
	rbtree_node_base *y{x->left};
	rbtree_node_base *beta{y->right};
	rbtree_node_base *parent{x->parent};
	y->parent = parent;
	if (parent == nullptr)
	{
		root = y;
	}
	else if (parent->left == x)
	{
		parent->left = y;
	}
	else
	{
		parent->right = y;
	}
	y->right = x;
	x->parent = y;
	x->left = beta;
	if (beta != nullptr)
	{
		beta->parent = x;
	}
}

inline constexpr void rbtree_transplant(rbtree_node_base *&root, rbtree_node_base *u,
										rbtree_node_base *v) noexcept
{
	rbtree_node_base *parent{u->parent};
	if (parent == nullptr)
	{
		root = v;
	}
	else if (parent->left == u)
	{
		parent->left = v;
	}
	else
	{
		parent->right = v;
	}
	if (v != nullptr)
	{
		v->parent = parent;
	}
}

inline constexpr void rbtree_insert_fixup(rbtree_node_base *&root, rbtree_node_base *z) noexcept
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
					rbtree_rotate_left(root, z);
					parent = z->parent;
					grandparent = parent->parent;
				}
				parent->color = rbtree_color::black;
				grandparent->color = rbtree_color::red;
				rbtree_rotate_right(root, grandparent);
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
					rbtree_rotate_right(root, z);
					parent = z->parent;
					grandparent = parent->parent;
				}
				parent->color = rbtree_color::black;
				grandparent->color = rbtree_color::red;
				rbtree_rotate_left(root, grandparent);
			}
		}
	}
	if (root != nullptr)
	{
		root->color = rbtree_color::black;
	}
}

inline constexpr void rbtree_delete_fixup(rbtree_node_base *&root, rbtree_node_base *x,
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
				rbtree_rotate_left(root, parent);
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
						rbtree_rotate_right(root, sibling);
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
					rbtree_rotate_left(root, parent);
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
				rbtree_rotate_right(root, parent);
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
						rbtree_rotate_left(root, sibling);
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
					rbtree_rotate_right(root, parent);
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

inline constexpr void rbtree_erase_node(rbtree_node_base *&root, rbtree_node_base *z) noexcept
{
	rbtree_node_base *x{};
	rbtree_node_base *x_parent{};
	rbtree_node_base *y{z};
	rbtree_color y_original_color{y->color};
	if (z->left == nullptr)
	{
		x = z->right;
		x_parent = z->parent;
		rbtree_transplant(root, z, z->right);
	}
	else if (z->right == nullptr)
	{
		x = z->left;
		x_parent = z->parent;
		rbtree_transplant(root, z, z->left);
	}
	else
	{
		y = rbtree_minimum(z->right);
		y_original_color = y->color;
		x = y->right;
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
	}
	if (y_original_color == rbtree_color::black)
	{
		rbtree_delete_fixup(root, x, x_parent);
	}
}

} // namespace fast_io::containers::details
