export namespace fast_io
{
namespace containers
{
using ::fast_io::containers::basic_rbtree_map;
} // namespace containers

#ifndef FAST_IO_FREESTANDING
using ::fast_io::zu_rbtree_map;
using ::fast_io::basic_rbtree_map;
using ::fast_io::rbtree_map;

namespace tlc
{
using ::fast_io::tlc::zu_rbtree_map;
using ::fast_io::tlc::basic_rbtree_map;
using ::fast_io::tlc::rbtree_map;
} // namespace tlc
#endif
} // namespace fast_io
