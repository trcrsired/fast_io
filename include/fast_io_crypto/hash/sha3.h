#pragma once

/*
FIPS 202 Keccak / SHA-3 and SHAKE.

The sponge absorbs and squeezes bytes little-endian into the 25-lane
Keccak-f[1600] state.  SHA3-224/256/384/512 use the fixed digest sizes
and domain separator 0x06; SHAKE128/256 use domain separator 0x1f and
expose squeeze_to_ptr() for arbitrary output lengths.

Public API follows the other fast_io hash contexts:

	::fast_io::sha3_256_context ctx;
	ctx.update(data, data + size);
	ctx.do_final();
	ctx.digest_to_byte_ptr(digest);

For SHAKE:

	::fast_io::shake128_context ctx;
	ctx.update(data, data + size);
	ctx.do_final();
	ctx.squeeze_to_ptr(out, out_size);
*/

namespace fast_io::details::sha3
{

inline constexpr ::std::uint_least64_t round_constants[24]{
	0x0000000000000001ULL, 0x0000000000008082ULL, 0x800000000000808aULL,
	0x8000000080008000ULL, 0x000000000000808bULL, 0x0000000080000001ULL,
	0x8000000080008081ULL, 0x8000000000008009ULL, 0x000000000000008aULL,
	0x0000000000000088ULL, 0x0000000080008009ULL, 0x000000008000000aULL,
	0x000000008000808bULL, 0x800000000000008bULL, 0x8000000000008089ULL,
	0x8000000000008003ULL, 0x8000000000008002ULL, 0x8000000000000080ULL,
	0x000000000000800aULL, 0x800000008000000aULL, 0x8000000080008081ULL,
	0x8000000000008080ULL, 0x0000000080000001ULL, 0x8000000080008008ULL};

inline constexpr ::std::uint_least8_t rotation_offsets[24]{
	1, 3, 6, 10, 15, 21, 28, 36, 45, 55, 2, 14,
	27, 41, 56, 8, 25, 43, 62, 18, 39, 61, 20, 44};

inline constexpr ::std::uint_least8_t pi_lanes[24]{
	10, 7, 11, 17, 18, 3, 5, 16, 8, 21, 24, 4,
	15, 23, 19, 13, 12, 2, 20, 14, 22, 9, 6, 1};

inline constexpr ::std::uint_least64_t load_le64(::std::byte const *p) noexcept
{
	::std::uint_least64_t value{};
	for (::std::size_t i{}; i != 8; ++i)
	{
		value |= static_cast<::std::uint_least64_t>(static_cast<::std::uint_least8_t>(p[i])) << (8u * i);
	}
	return value;
}

inline constexpr void store_le64(::std::byte *p, ::std::uint_least64_t value) noexcept
{
	for (::std::size_t i{}; i != 8; ++i)
	{
		p[i] = static_cast<::std::byte>((value >> (8u * i)) & 0xffu);
	}
}

inline constexpr void keccak_f1600(::std::uint_least64_t state[25]) noexcept
{
	for (::std::size_t round{}; round != 24; ++round)
	{
		// theta
		::std::uint_least64_t c[5]{};
		for (::std::size_t x{}; x != 5; ++x)
		{
			c[x] = state[x] ^ state[x + 5] ^ state[x + 10] ^ state[x + 15] ^ state[x + 20];
		}
		::std::uint_least64_t d[5]{};
		for (::std::size_t x{}; x != 5; ++x)
		{
			d[x] = c[(x + 4) % 5] ^ ::std::rotl(c[(x + 1) % 5], 1);
		}
		for (::std::size_t y{}; y != 5; ++y)
		{
			for (::std::size_t x{}; x != 5; ++x)
			{
				state[x + 5 * y] ^= d[x];
			}
		}

		// rho and pi
		::std::uint_least64_t current{state[1]};
		for (::std::size_t i{}; i != 24; ++i)
		{
			::std::size_t const lane{pi_lanes[i]};
			::std::uint_least64_t const next{state[lane]};
			state[lane] = ::std::rotl(current, rotation_offsets[i]);
			current = next;
		}

		// chi
		for (::std::size_t y{}; y != 5; ++y)
		{
			::std::uint_least64_t row[5]{};
			for (::std::size_t x{}; x != 5; ++x)
			{
				row[x] = state[x + 5 * y];
			}
			for (::std::size_t x{}; x != 5; ++x)
			{
				state[x + 5 * y] = row[x] ^ ((~row[(x + 1) % 5]) & row[(x + 2) % 5]);
			}
		}

		// iota
		state[0] ^= round_constants[round];
	}
}

template <::std::size_t rate_bytes, ::std::size_t digest_bytes, ::std::uint_least8_t domain_separator>
class basic_sha3_context
{
	static_assert(rate_bytes >= 8 && rate_bytes % 8 == 0 && rate_bytes <= 200);
	static_assert(digest_bytes <= rate_bytes);

	::std::uint_least64_t state_[25]{};
	::std::size_t position_{};
	bool finalized_{};

	inline constexpr void xor_byte(::std::size_t offset, ::std::uint_least8_t value) noexcept
	{
		state_[offset / 8] ^= static_cast<::std::uint_least64_t>(value) << (8u * (offset % 8));
	}

	inline constexpr ::std::uint_least8_t get_byte(::std::size_t offset) const noexcept
	{
		return static_cast<::std::uint_least8_t>((state_[offset / 8] >> (8u * (offset % 8))) & 0xffu);
	}

	inline constexpr void absorb_block() noexcept
	{
		keccak_f1600(state_);
		position_ = 0;
	}

public:
	static inline constexpr ::std::size_t digest_size{digest_bytes};
	static inline constexpr ::std::size_t block_size{rate_bytes};

	inline constexpr basic_sha3_context() noexcept = default;

	inline constexpr void reset() noexcept
	{
		for (::std::size_t i{}; i != 25; ++i)
		{
			state_[i] = 0;
		}
		position_ = 0;
		finalized_ = false;
	}

	inline constexpr void update(::std::byte const *first, ::std::byte const *last) noexcept
	{
		if (finalized_)
		{
			return;
		}
		while (first != last)
		{
			xor_byte(position_, static_cast<::std::uint_least8_t>(*first));
			++position_;
			++first;
			if (position_ == rate_bytes)
			{
				absorb_block();
			}
		}
	}

	inline constexpr void update(::std::byte const *data, ::std::size_t size) noexcept
	{
		update(data, data + size);
	}

	inline constexpr void do_final() noexcept
	{
		if (finalized_)
		{
			return;
		}
		xor_byte(position_, domain_separator);
		xor_byte(rate_bytes - 1, 0x80u);
		keccak_f1600(state_);
		position_ = 0;
		finalized_ = true;
	}

	inline constexpr void digest_to_byte_ptr(::std::byte *digest) const noexcept
	{
		for (::std::size_t i{}; i != digest_bytes; ++i)
		{
			digest[i] = static_cast<::std::byte>(get_byte(i));
		}
	}

	inline constexpr void squeeze_to_ptr(::std::byte *out, ::std::size_t count) noexcept
	{
		if (!finalized_)
		{
			do_final();
		}
		while (count != 0)
		{
			if (position_ == rate_bytes)
			{
				keccak_f1600(state_);
				position_ = 0;
			}
			::std::size_t const chunk{count < rate_bytes - position_ ? count : rate_bytes - position_};
			for (::std::size_t i{}; i != chunk; ++i)
			{
				out[i] = static_cast<::std::byte>(get_byte(position_ + i));
			}
			position_ += chunk;
			out += chunk;
			count -= chunk;
		}
	}
};

} // namespace fast_io::details::sha3

namespace fast_io
{

using sha3_224_context = ::fast_io::details::sha3::basic_sha3_context<144, 28, 0x06>;
using sha3_256_context = ::fast_io::details::sha3::basic_sha3_context<136, 32, 0x06>;
using sha3_384_context = ::fast_io::details::sha3::basic_sha3_context<104, 48, 0x06>;
using sha3_512_context = ::fast_io::details::sha3::basic_sha3_context<72, 64, 0x06>;
using shake128_context = ::fast_io::details::sha3::basic_sha3_context<168, 0, 0x1f>;
using shake256_context = ::fast_io::details::sha3::basic_sha3_context<136, 0, 0x1f>;

} // namespace fast_io
