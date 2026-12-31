#include <ranges>
#include <fast_io_dsal/rbtree_multimap.h>
#include <fast_io.h>
#include <fast_io_driver/timer.h>

int main()
{
	constexpr ::std::size_t n{1000000};
	::fast_io::timer t(u8"zu_rbtree_multimap<::std::size_t>");
	::fast_io::zu_rbtree_multimap<::std::size_t> bmap;
	{
		::fast_io::timer t(u8"insert");
		for (::std::size_t i{}; i != n; ++i)
		{
			bmap.insert(i, i);
		}
	}
	{
		::std::size_t count{};
		{
			::fast_io::timer t(u8"contains");
			for (::std::size_t i{}; i != n; ++i)
			{
				count += static_cast<::std::size_t>(bmap.contains(i));
			}
		}
		::fast_io::io::perrln("count=", count);
	}
	{
		::std::size_t total_key{};
		::std::size_t total_mapped{};
		{
			::fast_io::timer t(u8"iteration");
			for (auto const &e : bmap)
			{
				total_key += e.first;
				total_mapped += e.second;
			}
		}
		::fast_io::io::perrln("total_key=", total_key, " total_mapped=", total_mapped);
	}
	{
		::std::size_t total_key{};
		::std::size_t total_mapped{};
		{
			::fast_io::timer t(u8"reverse iteration");
			for (auto const &e : ::std::ranges::reverse_view(bmap))
			{
				total_key += e.first;
				total_mapped += e.second;
			}
		}
		::fast_io::io::perrln("total_key=", total_key, " total_mapped=", total_mapped);
	}
}
