export namespace fast_io
{
namespace containers
{
using ::fast_io::containers::basic_rbtree_multiset;
} // namespace containers

#ifndef FAST_IO_FREESTANDING
using ::fast_io::zu_rbtree_multiset;
using ::fast_io::basic_rbtree_multiset;
using ::fast_io::rbtree_multiset;

namespace tlc
{
using ::fast_io::tlc::zu_rbtree_multiset;
using ::fast_io::tlc::basic_rbtree_multiset;
using ::fast_io::tlc::rbtree_multiset;
} // namespace tlc
#endif
} // namespace fast_io
