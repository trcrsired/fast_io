export namespace fast_io
{
namespace containers
{
using ::fast_io::containers::basic_rbtree_set;
} // namespace containers

#ifndef FAST_IO_FREESTANDING
using ::fast_io::zu_rbtree_set;
using ::fast_io::basic_rbtree_set;
using ::fast_io::rbtree_set;

namespace tlc
{
using ::fast_io::tlc::zu_rbtree_set;
using ::fast_io::tlc::basic_rbtree_set;
using ::fast_io::tlc::rbtree_set;
} // namespace tlc
#endif
} // namespace fast_io
