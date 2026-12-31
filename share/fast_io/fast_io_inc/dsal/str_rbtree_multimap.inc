export namespace fast_io
{
namespace containers
{
using ::fast_io::containers::basic_str_rbtree_multimap;
} // namespace containers

#ifndef FAST_IO_FREESTANDING
using ::fast_io::basic_str_rbtree_multimap;
using ::fast_io::str_rbtree_multimap;
using ::fast_io::wstr_rbtree_multimap;
using ::fast_io::u8str_rbtree_multimap;
using ::fast_io::u16str_rbtree_multimap;
using ::fast_io::u32str_rbtree_multimap;

namespace tlc
{
using ::fast_io::tlc::basic_str_rbtree_multimap;
using ::fast_io::tlc::str_rbtree_multimap;
using ::fast_io::tlc::wstr_rbtree_multimap;
using ::fast_io::tlc::u8str_rbtree_multimap;
using ::fast_io::tlc::u16str_rbtree_multimap;
using ::fast_io::tlc::u32str_rbtree_multimap;
} // namespace tlc
#endif
} // namespace fast_io
