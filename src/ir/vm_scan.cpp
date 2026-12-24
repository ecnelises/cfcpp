#include "ir/vm.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <charconv>

namespace cf::ir {
namespace {
bool whitespace(int c) { return c == ' ' || (c >= '\t' && c <= '\r'); }
int digit(int c) {
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'a' && c <= 'f')
    return c - 'a' + 10;
  if (c >= 'A' && c <= 'F')
    return c - 'A' + 10;
  return 16;
}
} // namespace

// A directive can fail after consuming a prefix of an input item. Peek
// without advancing so that the following byte remains on the stream.
VM::Value VM::scan(const string &name, const vector<Value> &args,
                   FormatTypes types) {
  size_t arg = 0;
  auto next = [&] {
    if (arg >= args.size() || args[arg].type != Ptr)
      ub("format", "expected pointer argument in formatted input");
    return args[arg++];
  };
  Stream local;
  if (name == "sscanf") {
    local.readable = true;
    local.file = std::make_shared<File>();
    local.file->data = cstring(next());
  }
  Stream &file = local.file
                     ? local
                     : stream(name == "scanf" ? standard_stream(0) : next());
  auto fmt = cstring(next());
  size_t first = arg;
  stream_read(file);
  if (!file.readable)
    return -1;
  auto &input_bytes = contents(file);
  int matched = 0;
  bool converted = false;
  size_t consumed = 0;
  auto peek = [&]() -> int {
    if (file.pushed >= 0)
      return file.pushed;
    if (file.eof || file.position >= input_bytes.size()) {
      file.eof = true;
      file.reading = false;
      return -1;
    }
    return uint8_t(input_bytes[file.position]);
  };
  auto get = [&] {
    if (++steps > limit)
      error("evaluation step limit exceeded", "E.vm.limit");
    ++consumed;
    return stream_get(file);
  };
  auto spaces = [&] {
    while (whitespace(peek()))
      get();
  };
  auto failure = [&] { return file.eof && !converted ? -1 : matched; };
  size_t i = 0;
  auto token = [&] { return i < fmt.size() ? fmt[i] : '\0'; };
  while (i < fmt.size()) {
    int c = uint8_t(fmt[i++]);
    if (whitespace(c)) {
      spaces();
      continue;
    }
    if (c != '%' || token() == '%') {
      if (c == '%')
        ++i;
      if (peek() != c)
        return failure();
      get();
      continue;
    }
    bool skip = token() == '*';
    if (skip)
      ++i;
    bool bounded = digit(token()) < 10;
    size_t width = 0;
    while (digit(token()) < 10) {
      width = width * 10 + digit(fmt[i++]);
      if (width > INT32_MAX)
        error("input field width limit exceeded", "E.vm.limit");
    }
    if (bounded && !width)
      ub("format", "zero field width in formatted input");
    string length;
    if (string_view("hlztjL").contains(token())) {
      length += fmt[i++];
      if ((length == "h" || length == "l") && token() == length[0])
        length += fmt[i++];
    }
    if (!token())
      ub("format", "unfinished input conversion");
    char conversion = fmt[i++];
    if (!skip)
      check_format(types.at(arg - first), conversion, length, true);
    int size = length == "hh"   ? 1
               : length == "h"  ? 2
               : length.empty() ? 4
               : length == "l"  ? mod.target.long_size()
                                : 8;
    if (!bounded)
      width = conversion == 'c' ? 1 : SIZE_MAX;
    auto store = [&](uint64_t value, Provenance origin = {}) {
      if (!skip) {
        auto p = next();
        resolve(p, size, true, size);
        put(p, pack(value, size), origin);
        if (conversion != 'n')
          ++matched;
      }
      converted = true;
    };
    if (conversion == 'n') {
      if (bounded || skip || length == "L")
        ub("format", "invalid %n input conversion");
      store(consumed);
      continue;
    }
    std::array<bool, 256> set{};
    if (conversion == '[') {
      bool invert = token() == '^';
      if (invert)
        ++i;
      set.fill(invert);
      size_t start = i;
      while (token() && (i == start || token() != ']')) {
        int lo = uint8_t(fmt[i++]);
        int hi = lo;
        if (token() == '-' && i + 1 < fmt.size() && fmt[i + 1] != ']' &&
            lo <= uint8_t(fmt[i + 1])) {
          hi = uint8_t(fmt[i + 1]);
          i += 2;
        }
        std::fill(set.begin() + lo, set.begin() + hi + 1, !invert);
      }
      if (token() != ']')
        ub("format", "missing end of input scanset");
      ++i;
    } else if (conversion != 'c')
      spaces();
    if (peek() == -1)
      return failure();
    auto look = [&] { return width ? peek() : -1; };
    auto take = [&] {
      --width;
      return get();
    };
    if (conversion == 's' || conversion == 'c' || conversion == '[') {
      if (!length.empty() && length != "l")
        ub("format", "invalid character length modifier");
      int stride = length.empty()                     ? 1
                   : mod.target.os == Target::Windows ? 2
                                                      : 4;
      size_t start = consumed;
      string bytes;
      while (look() >= 0 &&
             (conversion == 's' ? !whitespace(look())
                                : conversion == 'c' || set[look()])) {
        int byte = take();
        if (stride > 1 && byte > 127) {
          file_error(84);
          return converted ? matched : -1;
        }
        if (!skip) {
          if (bytes.size() + stride > memory_limit)
            error("input field limit exceeded", "E.vm.limit");
          bytes += pack(byte, stride);
        }
      }
      if (start == consumed || (conversion == 'c' && width))
        return failure();
      if (!skip) {
        if (conversion != 'c')
          bytes.append(stride, '\0');
        auto p = next();
        resolve(p, bytes.size(), true, stride);
        put(p, bytes, {});
        ++matched;
      }
      converted = true;
      continue;
    }
    bool negative = look() == '-';
    if (negative || look() == '+')
      take();
    if (string_view("diouxXp").contains(conversion) ||
        (mod.dialect.year >= 26 && conversion == 'b')) {
      if (length == "L" || (conversion == 'p' && !length.empty()))
        ub("format", "invalid input integer conversion");
      int base = conversion == 'o'                         ? 8
                 : conversion == 'b'                       ? 2
                 : string_view("xXp").contains(conversion) ? 16
                                                           : 10;
      bool automatic = conversion == 'i';
      bool any = false;
      if (look() == '0') {
        take();
        any = true;
        if ((base == 16 || automatic) && (look() == 'x' || look() == 'X')) {
          take();
          base = 16;
          any = false;
        } else if ((base == 2 || (automatic && mod.dialect.year >= 26)) &&
                   (look() == 'b' || look() == 'B')) {
          take();
          base = 2;
          any = false;
        } else if (automatic)
          base = 8;
      }
      uint64_t value = 0;
      bool overflow = false;
      while (digit(look()) < base) {
        uint64_t part = digit(take());
        overflow |= value > (UINT64_MAX - part) / base;
        value = value * base + part;
        any = true;
      }
      if (!any)
        return matched;
      if (conversion == 'p')
        size = 8;
      bool signed_value = conversion == 'd' || automatic;
      auto max = UINT64_MAX >> (64 - size * 8 + int(signed_value));
      if (signed_value && negative)
        ++max;
      if (!skip && (overflow || value > max))
        ub("format-range",
           "input integer cannot be represented in the destination");
      if (negative)
        value = 0 - value;
      store(value, conversion == 'p' ? pointer(value).origin : Provenance{});
      continue;
    }
    if (!string_view("aAeEfFgG").contains(conversion) ||
        (!length.empty() && length != "l" && length != "L"))
      ub("format", "invalid conversion in formatted input");
    string item;
    auto accept = [&](char ch) {
      if (look() != ch)
        return false;
      item += char(take());
      return true;
    };
    auto word = [&](string_view part) {
      for (char ch : part)
        if (!accept(ch) && !accept(char(ch - 'a' + 'A')))
          return false;
      return true;
    };
    bool hex = false;
    if (look() == 'i' || look() == 'I') {
      if (!word("inf") || ((look() == 'i' || look() == 'I') && !word("inity")))
        return matched;
    } else if (look() == 'n' || look() == 'N') {
      if (!word("nan"))
        return matched;
      if (accept('(')) {
        while ((look() >= 'a' && look() <= 'z') ||
               (look() >= 'A' && look() <= 'Z') || digit(look()) < 10 ||
               look() == '_')
          item += char(take());
        if (!accept(')'))
          return matched;
      }
    } else {
      if (accept('0') && (accept('x') || accept('X'))) {
        hex = true;
        item.clear();
      }
      int base = hex ? 16 : 10;
      while (digit(look()) < base)
        item += char(take());
      if (accept('.'))
        while (digit(look()) < base)
          item += char(take());
      if (item.empty() || item == ".")
        return matched;
      if (hex ? accept('p') || accept('P') : accept('e') || accept('E')) {
        if (!accept('-'))
          accept('+');
        if (digit(look()) >= 10)
          return matched;
        while (digit(look()) < 10)
          item += char(take());
      }
    }
    auto convert = [&]<class Float>() {
      Float value = 0;
      auto end = item.data() + item.size();
      auto result = std::from_chars(item.data(), end, value,
                                    hex ? std::chars_format::hex
                                        : std::chars_format::general);
      if (!skip && result.ec == std::errc::result_out_of_range)
        ub("format-range", "input floating value outside destination range");
      if (result.ptr != end)
        return false;
      size = sizeof(Float);
      if (negative)
        value = -value;
      if constexpr (sizeof(Float) == 4)
        store(std::bit_cast<uint32_t>(value));
      else
        store(std::bit_cast<uint64_t>(value));
      return true;
    };
    if (!(length.empty() ? convert.operator()<float>()
                         : convert.operator()<double>()))
      return matched;
  }
  return matched;
}
} // namespace cf::ir
