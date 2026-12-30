export namespace fast_io
{
namespace containers
{
using ::fast_io::containers::basic_btree_multiset;
} // namespace containers

#ifndef FAST_IO_FREESTANDING
using ::fast_io::zu_btree_multiset;
using ::fast_io::basic_btree_multiset;
using ::fast_io::btree_multiset;

namespace tlc
{
using ::fast_io::tlc::zu_btree_multiset;
using ::fast_io::tlc::basic_btree_multiset;
using ::fast_io::tlc::btree_multiset;
} // namespace tlc
#endif
} // namespace fast_io
