#include <cstddef>
#include <cstdint>

export namespace fast_io::jsonb
{

using u8 = ::std::uint_least8_t;
using u32 = ::std::uint_least32_t;
using u64 = ::std::uint_least64_t;
using i64 = ::std::int_least64_t;
using sz = ::std::size_t;
using byte_vector = ::fast_io::vector<u8>;

inline constexpr sz max_collection_size{65535};
inline constexpr sz max_string_size{65535};
inline constexpr sz max_depth{512};
inline constexpr sz max_strings{65535};

inline constexpr u8 tag_null{0};
inline constexpr u8 tag_false{1};
inline constexpr u8 tag_true{2};
inline constexpr u8 tag_uint{3};
inline constexpr u8 tag_negint{4};
inline constexpr u8 tag_string{5};
inline constexpr u8 tag_array{6};
inline constexpr u8 tag_object{7};

struct document
{
	u8 const *data{};
	sz size{};
	::fast_io::vector<::fast_io::u8string_view> strings{};
	u8 const *root{};
};

using json::value;
using json::value_kind;

namespace details
{

[[noreturn]] inline void jsonb_fail(char const *, ::std::size_t = 0) throws
{
	throw throws ::std::errc::invalid_argument;
}



struct cursor
{
	u8 const *p{};
};

void need(cursor const &cur, u8 const *end, sz count) throws
{
	if (static_cast<sz>(end - cur.p) < count)
	{
		jsonb_fail("truncated binary JSON value", 0);
	}
}

void write_varint(byte_vector &out, u64 value) throws
{
	while (value >= 0x80u)
	{
		out.push_back(static_cast<u8>((value & 0x7fu) | 0x80u));
		value >>= 7u;
	}
	out.push_back(static_cast<u8>(value));
}

u64 read_varint(cursor &cur, u8 const *end) throws
{
	u64 value{};
	unsigned shift{};
	for (unsigned i{}; i != 10; ++i)
	{
		need(cur, end, 1);
		u8 const byte{*cur.p++};
		value |= static_cast<u64>(byte & 0x7fu) << shift;
		if ((byte & 0x80u) == 0)
		{
			return value;
		}
		shift += 7u;
	}
	jsonb_fail("invalid binary JSON varint", 0);
}

u8 const *skip_value(u8 const *p, u8 const *end, sz depth) throws
{
	if (depth > max_depth)
	{
		jsonb_fail("binary JSON nesting too deep", 0);
	}
	cursor cur{p};
	need(cur, end, 1);
	u8 const value_tag{*cur.p++};
	switch (value_tag)
	{
	case tag_null:
	case tag_false:
	case tag_true:
		return cur.p;
	case tag_uint:
	case tag_negint:
		(void)read_varint(cur, end);
		return cur.p;
	case tag_string:
		(void)read_varint(cur, end);
		return cur.p;
	case tag_array:
	{
		u64 const count{read_varint(cur, end)};
		if (count > max_collection_size)
		{
			jsonb_fail("binary JSON array too large", 0);
		}
		for (u64 i{}; i != count; ++i)
		{
			cur.p = skip_value(cur.p, end, depth + 1);
		}
		return cur.p;
	}
	case tag_object:
	{
		u64 const count{read_varint(cur, end)};
		if (count > max_collection_size)
		{
			jsonb_fail("binary JSON object too large", 0);
		}
		for (u64 i{}; i != count; ++i)
		{
			(void)read_varint(cur, end);
			cur.p = skip_value(cur.p, end, depth + 1);
		}
		return cur.p;
	}
	default:
		jsonb_fail("unknown binary JSON value tag", 0);
	}
}

void validate_string_index(document const &doc, u64 index) throws
{
	if (index >= doc.strings.size())
	{
		jsonb_fail("binary JSON string index out of range", 0);
	}
}

void validate_value(document const &doc, u8 const *p, u8 const *end, sz depth) throws
{
	if (depth > max_depth)
	{
		jsonb_fail("binary JSON nesting too deep", 0);
	}
	cursor cur{p};
	need(cur, end, 1);
	u8 const value_tag{*cur.p++};
	switch (value_tag)
	{
	case tag_null:
	case tag_false:
	case tag_true:
		return;
	case tag_uint:
	case tag_negint:
	case tag_string:
	{
		u64 const number{read_varint(cur, end)};
		if (value_tag == tag_string)
		{
			validate_string_index(doc, number);
		}
		return;
	}
	case tag_array:
	{
		u64 const count{read_varint(cur, end)};
		if (count > max_collection_size)
		{
			jsonb_fail("binary JSON array too large", 0);
		}
		for (u64 i{}; i != count; ++i)
		{
			validate_value(doc, cur.p, end, depth + 1);
			cur.p = skip_value(cur.p, end, depth + 1);
		}
		return;
	}
	case tag_object:
	{
		u64 const count{read_varint(cur, end)};
		if (count > max_collection_size)
		{
			jsonb_fail("binary JSON object too large", 0);
		}
		for (u64 i{}; i != count; ++i)
		{
			u64 const key{read_varint(cur, end)};
			validate_string_index(doc, key);
			validate_value(doc, cur.p, end, depth + 1);
			cur.p = skip_value(cur.p, end, depth + 1);
		}
		return;
	}
	default:
		jsonb_fail("unknown binary JSON value tag", 0);
	}
}

struct encoder
{
	vector<u8string_view> strings;

	u32 intern(u8string_view text) throws
	{
		for (sz i{}; i != strings.size(); ++i)
		{
			if (strings[i].size() == text.size())
			{
				bool same{true};
				for (sz j{}; j != text.size(); ++j)
				{
					if (strings[i][j] != text[j])
					{
						same = false;
						break;
					}
				}
				if (same)
				{
					return static_cast<u32>(i);
				}
			}
		}
		if (strings.size() >= max_strings)
		{
			jsonb_fail("too many distinct strings in config", 0);
		}
		strings.push_back(text);
		return static_cast<u32>(strings.size() - 1);
	}

	void collect(value const &v) throws
	{
		switch (v.kind)
		{
		case value_kind::string:
			(void)intern(v.as_string());
			break;
		case value_kind::array:
			for (u32 index{v.first_child}; index != json::no_index;)
			{
				value const &child{strings_doc->index_unchecked(index)};
				collect(child);
				index = child.next_sibling;
			}
			break;
		case value_kind::object:
			for (u32 index{v.first_child}; index != json::no_index;)
			{
				json::member const &m{strings_doc->members.index_unchecked(index)};
				(void)intern(m.key);
				collect(strings_doc->index_unchecked(m.value_index));
				index = m.next_sibling;
			}
			break;
		default:
			break;
		}
	}

	json::document const *strings_doc{};

	void encode_value(byte_vector &out, value const &v) throws
	{
		switch (v.kind)
		{
		case value_kind::null:
			out.push_back(tag_null);
			break;
		case value_kind::boolean:
			out.push_back(v.as_bool() ? tag_true : tag_false);
			break;
		case value_kind::integer:
		{
			i64 const number{v.as_int64()};
			if (number >= 0)
			{
				out.push_back(tag_uint);
				write_varint(out, static_cast<u64>(number));
			}
			else
			{
				out.push_back(tag_negint);
				write_varint(out, static_cast<u64>(0) - static_cast<u64>(number));
			}
			break;
		}
		case value_kind::string:
		{
			out.push_back(tag_string);
			write_varint(out, intern(v.as_string()));
			break;
		}
		case value_kind::array:
		{
			u64 count{};
			for (u32 index{v.first_child}; index != json::no_index;)
			{
				++count;
				index = strings_doc->index_unchecked(index).next_sibling;
			}
			out.push_back(tag_array);
			write_varint(out, count);
			for (u32 index{v.first_child}; index != json::no_index;)
			{
				value const &child{strings_doc->index_unchecked(index)};
				encode_value(out, child);
				index = child.next_sibling;
			}
			break;
		}
		case value_kind::object:
		{
			u64 count{};
			for (u32 index{v.first_child}; index != json::no_index;)
			{
				++count;
				index = strings_doc->members.index_unchecked(index).next_sibling;
			}
			out.push_back(tag_object);
			write_varint(out, count);
			for (u32 index{v.first_child}; index != json::no_index;)
			{
				json::member const &m{strings_doc->members.index_unchecked(index)};
				write_varint(out, intern(m.key));
				encode_value(out, strings_doc->index_unchecked(m.value_index));
				index = m.next_sibling;
			}
			break;
		}
		default:
			jsonb_fail("unsupported JSON value kind", 0);
		}
	}
};

void append_char_string(::fast_io::string &out, u8string_view text) throws
{
	static constexpr char digits[16]{'0', '1', '2', '3', '4', '5', '6', '7',
									 '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};
	out.push_back('"');
	for (sz i{}; i != text.size(); ++i)
	{
		u8 const byte{static_cast<u8>(text[i])};
		switch (byte)
		{
		case '"':
			out.push_back('\\');
			out.push_back('"');
			break;
		case '\\':
			out.push_back('\\');
			out.push_back('\\');
			break;
		case '\b':
			out.push_back('\\');
			out.push_back('b');
			break;
		case '\f':
			out.push_back('\\');
			out.push_back('f');
			break;
		case '\n':
			out.push_back('\\');
			out.push_back('n');
			break;
		case '\r':
			out.push_back('\\');
			out.push_back('r');
			break;
		case '\t':
			out.push_back('\\');
			out.push_back('t');
			break;
		default:
			if (byte < 0x20)
			{
				out.push_back('\\');
				out.push_back('u');
				out.push_back('0');
				out.push_back('0');
				out.push_back(digits[byte >> 4u]);
				out.push_back(digits[byte & 0x0fu]);
			}
			else
			{
				out.push_back(static_cast<char>(byte));
			}
			break;
		}
	}
	out.push_back('"');
}

void append_decimal(::fast_io::string &out, i64 value) throws
{
	if (value == 0)
	{
		out.push_back('0');
		return;
	}
	u64 magnitude{};
	bool negative{value < 0};
	if (negative)
	{
		magnitude = static_cast<u64>(0) - static_cast<u64>(value);
	}
	else
	{
		magnitude = static_cast<u64>(value);
	}
	char buffer[24]{};
	sz count{};
	while (magnitude != 0)
	{
		buffer[count++] = static_cast<char>('0' + (magnitude % 10u));
		magnitude /= 10u;
	}
	if (negative)
	{
		out.push_back('-');
	}
	while (count != 0)
	{
		out.push_back(buffer[--count]);
	}
}

void append_indent(::fast_io::string &out, sz depth) throws
{
	for (sz i{}; i != depth * 2; ++i)
	{
		out.push_back(' ');
	}
}

void dump_value(document const &doc, u8 const *p, u8 const *end, ::fast_io::string &out, sz depth) throws
{
	cursor cur{p};
	need(cur, end, 1);
	u8 const value_tag{*cur.p++};
	switch (value_tag)
	{
	case tag_null:
		out.push_back('n');
		out.push_back('u');
		out.push_back('l');
		out.push_back('l');
		break;
	case tag_false:
		out.push_back('f');
		out.push_back('a');
		out.push_back('l');
		out.push_back('s');
		out.push_back('e');
		break;
	case tag_true:
		out.push_back('t');
		out.push_back('r');
		out.push_back('u');
		out.push_back('e');
		break;
	case tag_uint:
	{
		u64 const value{read_varint(cur, end)};
		append_decimal(out, static_cast<i64>(value));
		break;
	}
	case tag_negint:
	{
		u64 const magnitude{read_varint(cur, end)};
		append_decimal(out, static_cast<i64>(static_cast<u64>(0) - magnitude));
		break;
	}
	case tag_string:
	{
		u64 const index{read_varint(cur, end)};
		validate_string_index(doc, index);
		append_char_string(out, doc.strings[index]);
		break;
	}
	case tag_array:
	{
		u64 const count{read_varint(cur, end)};
		if (count == 0)
		{
			out.push_back('[');
			out.push_back(']');
			break;
		}
		out.push_back('[');
		out.push_back('\n');
		u8 const *item{cur.p};
		for (u64 i{}; i != count; ++i)
		{
			append_indent(out, depth + 1);
			dump_value(doc, item, end, out, depth + 1);
			item = skip_value(item, end, depth + 1);
			if (i + 1 != count)
			{
				out.push_back(',');
			}
			out.push_back('\n');
		}
		append_indent(out, depth);
		out.push_back(']');
		break;
	}
	case tag_object:
	{
		u64 const count{read_varint(cur, end)};
		if (count == 0)
		{
			out.push_back('{');
			out.push_back('}');
			break;
		}
		out.push_back('{');
		out.push_back('\n');
		for (u64 i{}; i != count; ++i)
		{
			u64 const key_index{read_varint(cur, end)};
			validate_string_index(doc, key_index);
			append_indent(out, depth + 1);
			append_char_string(out, doc.strings[key_index]);
			out.push_back(':');
			out.push_back(' ');
			dump_value(doc, cur.p, end, out, depth + 1);
			cur.p = skip_value(cur.p, end, depth + 1);
			if (i + 1 != count)
			{
				out.push_back(',');
			}
			out.push_back('\n');
		}
		append_indent(out, depth);
		out.push_back('}');
		break;
	}
	default:
		jsonb_fail("unknown binary JSON value tag", 0);
	}
}

} // namespace details

using namespace details;

u8 tag(u8 const *value) noexcept
{
	return *value;
}

bool boolean(u8 const *value) throws
{
	if (*value == tag_true)
	{
		return true;
	}
	if (*value == tag_false)
	{
		return false;
	}
	jsonb_fail("expected binary JSON boolean", 0);
}

i64 integer(u8 const *value) throws
{
	if (*value == tag_uint)
	{
		cursor cur{value + 1};
		// The value bytes were validated when the document was loaded.
		u64 result{};
		unsigned shift{};
		for (;;)
		{
			u8 const byte{*cur.p++};
			result |= static_cast<u64>(byte & 0x7fu) << shift;
			if ((byte & 0x80u) == 0)
			{
				break;
			}
			shift += 7u;
		}
		return static_cast<i64>(result);
	}
	if (*value == tag_negint)
	{
		cursor cur{value + 1};
		u64 result{};
		unsigned shift{};
		for (;;)
		{
			u8 const byte{*cur.p++};
			result |= static_cast<u64>(byte & 0x7fu) << shift;
			if ((byte & 0x80u) == 0)
			{
				break;
			}
			shift += 7u;
		}
		return static_cast<i64>(static_cast<u64>(0) - result);
	}
	jsonb_fail("expected binary JSON integer", 0);
}

u8string_view string(document const &doc, u8 const *value) throws
{
	if (*value != tag_string)
	{
		jsonb_fail("expected binary JSON string", 0);
	}
	cursor cur{value + 1};
	u64 const index{read_varint(cur, doc.data + doc.size)};
	validate_string_index(doc, index);
	return doc.strings[index];
}

u8 const *object_get(document const &doc, u8 const *object, u8string_view key) throws
{
	if (*object != tag_object)
	{
		jsonb_fail("expected binary JSON object", 0);
	}
	cursor cur{object + 1};
	u8 const *const end{doc.data + doc.size};
	u64 const count{read_varint(cur, end)};
	u8 const *found{};
	for (u64 i{}; i != count; ++i)
	{
		u64 const key_index{read_varint(cur, end)};
		validate_string_index(doc, key_index);
		u8string_view const member_key{doc.strings[key_index]};
		if (member_key.size() == key.size())
		{
			bool same{true};
			for (sz j{}; j != key.size(); ++j)
			{
				if (member_key[j] != key[j])
				{
					same = false;
					break;
				}
			}
			if (same)
			{
				found = cur.p;
			}
		}
		cur.p = skip_value(cur.p, end, 0);
	}
	return found;
}

vector<u8 const *> array_items(document const &doc, u8 const *array) throws
{
	if (*array != tag_array)
	{
		jsonb_fail("expected binary JSON array", 0);
	}
	cursor cur{array + 1};
	u8 const *const end{doc.data + doc.size};
	u64 const count{read_varint(cur, end)};
	vector<u8 const *> items;
	items.reserve(count);
	for (u64 i{}; i != count; ++i)
	{
		items.push_back(cur.p);
		cur.p = skip_value(cur.p, end, 0);
	}
	return items;
}

document load(u8 const *data, sz size) throws
{
	document doc;
	doc.data = data;
	doc.size = size;
	u8 const *const end{data + size};
	if (size < 4)
	{
		jsonb_fail("binary JSON payload too small", 0);
	}
	u32 const string_count{static_cast<u32>(data[0]) | (static_cast<u32>(data[1]) << 8u) |
						   (static_cast<u32>(data[2]) << 16u) | (static_cast<u32>(data[3]) << 24u)};
	if (string_count > max_strings)
	{
		jsonb_fail("binary JSON string table too large", 0);
	}
	cursor cur{data + 4};
	doc.strings.reserve(string_count);
	for (u32 i{}; i != string_count; ++i)
	{
		u64 const length{read_varint(cur, end)};
		if (length > max_string_size)
		{
			jsonb_fail("binary JSON string too large", 0);
		}
		need(cur, end, static_cast<sz>(length));
		doc.strings.push_back(u8string_view{reinterpret_cast<char8_t const *>(cur.p),
											static_cast<sz>(length)});
		cur.p += length;
	}
	doc.root = cur.p;
	validate_value(doc, cur.p, end, 0);
	cur.p = skip_value(cur.p, end, 0);
	if (cur.p != end)
	{
		jsonb_fail("trailing bytes in binary JSON payload", 0);
	}
	return doc;
}

byte_vector encode(json::document const &source) throws
{
	encoder enc;
	enc.strings_doc = __builtin_addressof(source);
	json::value const &root{source.root()};
	if (root.kind == value_kind::real)
	{
		jsonb_fail("floating point numbers are unsupported in config", 0);
	}
	enc.collect(root);
	byte_vector out;
	u32 const count{static_cast<u32>(enc.strings.size())};
	out.push_back(static_cast<u8>(count & 0xffu));
	out.push_back(static_cast<u8>((count >> 8u) & 0xffu));
	out.push_back(static_cast<u8>((count >> 16u) & 0xffu));
	out.push_back(static_cast<u8>((count >> 24u) & 0xffu));
	for (u8string_view const &text : enc.strings)
	{
		write_varint(out, text.size());
		for (sz i{}; i != text.size(); ++i)
		{
			out.push_back(static_cast<u8>(text[i]));
		}
	}
	enc.encode_value(out, root);
	return out;
}

byte_vector encode_json(::fast_io::u8string_view source) throws
{
	json::document doc = json::parse<::fast_io::json::json_policy::none>(source);
	return encode(doc);
}

::fast_io::string dump(document const &doc) throws
{
	::fast_io::string out;
	out.reserve(doc.size * 2u);
	dump_value(doc, doc.root, doc.data + doc.size, out, 0);
	out.push_back('\n');
	return out;
}

} // namespace fast_io::jsonb
