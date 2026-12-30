export namespace fast_io
{
namespace freestanding
{

using ::fast_io::freestanding::is_zero_default_constructible_v;
using ::fast_io::freestanding::is_trivially_copyable_or_relocatable_v;

using ::fast_io::freestanding::is_trivially_copyable_or_relocatable;
using ::fast_io::freestanding::is_zero_default_constructible;

using ::fast_io::freestanding::my_memcpy;
using ::fast_io::freestanding::my_memmove;
using ::fast_io::freestanding::my_memset;
using ::fast_io::freestanding::my_memcmp;
using ::fast_io::freestanding::nonoverlapped_bytes_copy_n;
using ::fast_io::freestanding::bytes_clear_n;

using ::fast_io::freestanding::from_range_t;
using ::fast_io::freestanding::from_range;
using ::fast_io::freestanding::from_hasher_t;
using ::fast_io::freestanding::from_hasher;
using ::fast_io::freestanding::parse_errc;

} // namespace freestanding

using ::fast_io::for_overwrite_t;
using ::fast_io::for_overwrite;

} // namespace fast_io
