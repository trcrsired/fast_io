#pragma once

namespace fast_io::containers::details
{

template <typename key_type, typename mapped_type>
struct rbtree_map_entry
{
	using key_type_t = key_type;
	using mapped_type_t = mapped_type;

	key_type const first;
#ifndef __INTELLISENSE__
#if __has_cpp_attribute(msvc::no_unique_address)
	[[msvc::no_unique_address]]
#elif __has_cpp_attribute(no_unique_address) >= 201803
	[[no_unique_address]]
#endif
#endif
	mapped_type second;

	constexpr rbtree_map_entry() requires(::std::default_initializable<key_type> &&
										 ::std::default_initializable<mapped_type>) = default;

	template <typename K, typename V>
		requires(::std::constructible_from<key_type, K &&> &&
				 ::std::constructible_from<mapped_type, V &&>)
	constexpr rbtree_map_entry(K &&k, V &&v)
		noexcept(::std::is_nothrow_constructible_v<key_type, K &&> &&
				 ::std::is_nothrow_constructible_v<mapped_type, V &&>)
		: first(::std::forward<K>(k)), second(::std::forward<V>(v))
	{
	}
};

} // namespace fast_io::containers::details
