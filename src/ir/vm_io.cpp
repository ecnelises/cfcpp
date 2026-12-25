#include "ir/vm.hpp"
#include <algorithm>
#include <bit>
#include <cctype>
#include <charconv>
#include <cmath>

namespace cf::ir {
void VM::copy(Value a, Value b, size_t n, bool aggregate,
              string_view copy_name) {
  bool object_copy = !aggregate && !copy_name.empty() && choices &&
                     choices->options.objects() && !strict && n > 0;
  auto [source, off] = resolve(b, n, false, 1, aggregate);
  auto [dest, pos] = resolve(a, n, true, 1, aggregate || object_copy);
  if (n)
    dest->last_write = generation;
  // A trivial aggregate transfer copies representations, including inactive
  // union storage. It does not read that storage as an object. Still reject
  // transfers from or into a dead complete object.
  if (aggregate && n) {
    check_incarnation(*source, b, n);
    check_incarnation(*dest, a, n);
    check_members(*source, b, n, false);
    check_members(*dest, a, n, true);
    auto dead = [n](Region *r, size_t at) {
      if (string_view(r->initialized)
              .substr(at, n)
              .find_first_not_of(inactive_elements) != string_view::npos)
        return false;
      // An active array member may have no live elements. The union
      // itself is still a valid source for a trivial representation copy.
      for (auto it = r->unions.lower_bound({at, {}});
           it != r->unions.end() && it->first.first == at; ++it)
        if (size_t(it->second.extent) == n)
          return false;
      auto i = r->active.find(at);
      return i == r->active.end() ||
             std::ranges::none_of(i->second, [n](const auto &object) {
               return object.size == n;
             });
    };
    if (dead(source, off) || dead(dest, pos))
      ub("lifetime", "copy outside an object's lifetime");
    // Preserve the destination's placement, replace only its subobjects.
    std::map<size_t, vector<Region::Placement>> members;
    for (auto it = source->active.lower_bound(off);
         it != source->active.end() && it->first < off + n; ++it)
      for (auto object : it->second)
        if (object.size < n && object.size <= off + n - it->first)
          members[pos + it->first - off].push_back(object);
    dest->active.erase(dest->active.upper_bound(pos),
                       dest->active.lower_bound(pos + n));
    if (auto it = dest->active.find(pos); it != dest->active.end()) {
      std::erase_if(it->second, [n](auto item) { return item.size < n; });
      if (it->second.empty())
        dest->active.erase(it);
    }
    for (auto &[at, items] : members) {
      auto &objects = dest->active[at];
      objects.insert(objects.end(), items.begin(), items.end());
    }
  }
  auto bytes = source->bytes.substr(off, n);
  check_terminator(a, bytes);
  service_access(b.bits, n, false);
  service_access(a.bits, n, true);
  auto init = source->initialized.substr(off, n);
  std::map<size_t, Provenance> origins;
  for (auto it = source->pointers.lower_bound(off);
       it != source->pointers.end() && it->first + 8 <= off + n; ++it)
    origins[pos + it->first - off] = it->second;
  std::map<size_t, Region::BitState> partial;
  for (auto it = source->partial.lower_bound(off);
       it != source->partial.end() && it->first < off + n; ++it)
    partial[pos + it->first - off] = it->second;
  dest->forget(pos, n);
  dest->partial.insert(partial.begin(), partial.end());
  dest->bytes.replace(pos, n, bytes);
  copy_members(*dest, a, *source, b, n);
  dest->initialized.replace(pos, n, init);
  dest->pointers.insert(origins.begin(), origins.end());
  if (object_copy) {
    if (n > CreationSet::max_allocation_bytes)
      ++choices->creations.oversize;
    else {
      auto mask = choices->select_objects(
          "copy:" + string(copy_name),
          {1, 0, 1, "byte", true, CreationSet::Kind::ByteCopy},
          unsigned(current->id), unsigned(steps), observation_location());
      if (!mask)
        dest->initialized.replace(pos, n, n, Inactive);
    }
  }
}
string VM::cstring(Value p, size_t max) {
  string result;
  while (result.size() < max) {
    if (++steps > limit)
      error("evaluation step limit exceeded", "E.vm.limit");
    auto byte = read_bytes(p, 1)[0];
    if (!byte)
      break;
    result += byte;
    ++p.bits;
  }
  return result;
}
// The IR scalar alone cannot distinguish long from long long or the
// pointee types of two pointers. Use the promoted C++ type when available.
void VM::check_format(string_view type, char spec, string_view length,
                      bool reading) {
  if (!checked || type.empty())
    return;
  string expected;
  if (spec == 's' || spec == '[' || (spec == 'c' && reading)) {
    expected = length == "l" ? "wchar_t" : "char";
    if (!reading && type == expected + " const*")
      return;
    expected += '*';
  } else if (spec == 'c') {
    expected = length == "l" ? "unsigned int" : "int";
  } else if (spec == 'p') {
    expected = reading ? "void**" : "void*";
  } else if (string_view("fFeEgGaA").contains(spec)) {
    expected = length == "L"               ? "long double"
               : reading && length.empty() ? "float"
                                           : "double";
    if (reading)
      expected += '*';
  } else if (string_view("diuoxXbBn").contains(spec)) {
    bool target = reading || spec == 'n';
    bool narrow = length == "h" || length == "hh";
    bool is_unsigned = string_view("uoxXbB").contains(spec);
    if (!target && narrow) {
      // The unsigned narrow types also undergo integral promotion to int.
      if (is_unsigned && type == "unsigned int")
        return;
      expected = "int";
    } else {
      if (is_unsigned)
        expected = "unsigned ";
      if (length == "hh")
        expected += is_unsigned ? "char" : "signed char";
      else if (length == "h")
        expected += "short";
      else if (length == "l")
        expected += "long";
      else if (length == "ll")
        expected += "long long";
      else if (length == "t" || length == "j" || length == "z")
        expected += mod.target.long_size() == 8 ? "long" : "long long";
      else
        expected += "int";
      if (target)
        expected += '*';
    }
  } else
    return;
  if (type != expected)
    ub("format", "expected '" + expected + "' for %" + string(length) + spec +
                     ", received '" + string(type) + "'");
}
// Never pass guest-controlled format strings or pointers to host varargs.
VM::Value VM::print(const string &name, const vector<Value> &args,
                    FormatTypes types) {
  size_t arg = 0;
  auto next = [&] {
    if (arg == args.size())
      ub("format", "missing formatted output argument");
    return args[arg++];
  };
  Value dst;
  size_t space = SIZE_MAX;
  if (name != "printf")
    dst = next();
  if (name == "snprintf")
    space = next().bits;
  auto fmt = cstring(next());
  size_t first = arg;
  string result;
  size_t p = 0;
  auto peek = [&] { return p < fmt.size() ? fmt[p] : '\0'; };
  auto count = [&]() -> int {
    int n = 0;
    if (peek() == '*') {
      ++p;
      auto value = next();
      if (value.type != I32)
        ub("format", "field width and precision arguments must have type int");
      n = int(value.bits);
    } else
      while (peek() >= '0' && peek() <= '9') {
        n = n * 10 + (fmt[p++] - '0');
        if (n > 100000)
          break;
      }
    if (n > 100000 || n < -100000)
      error("formatted width limit exceeded", "E.vm.limit");
    return n;
  };
  while (p < fmt.size()) {
    if (result.size() > memory_limit)
      error("output limit exceeded", "E.vm.limit");
    if (fmt[p++] != '%') {
      result += fmt[p - 1];
      continue;
    }
    if (peek() == '%') {
      ++p;
      result += '%';
      continue;
    }
    string flags;
    while (string_view("-+ #0").contains(peek()))
      flags += fmt[p++];
    int width = count();
    if (width < 0) {
      width = -width;
      flags += '-';
    }
    int precision = -1;
    if (peek() == '.') {
      ++p;
      precision = count();
    }
    string length;
    if (string_view("hlztjL").contains(peek())) {
      length += fmt[p++];
      if ((length == "h" || length == "l") && peek() == length[0])
        length += fmt[p++];
    }
    if (!peek())
      ub("format", "unfinished format specifier");
    char c = fmt[p++];
    check_format(types.at(arg - first), c, length, false);
    Value a = next();
    string prefix, body;
    char buffer[1024];
    int width_bytes = length == "hh"   ? 1
                      : length == "h"  ? 2
                      : length.empty() ? 4
                      : length == "l"  ? mod.target.long_size()
                                       : 8;
    if (c == 'n') {
      if (a.type != Ptr || length == "L" || !flags.empty() || precision >= 0 ||
          width)
        ub("format", "invalid %n conversion");
      resolve(a, width_bytes, true, width_bytes);
      put(a, pack(result.size(), width_bytes), {});
      continue;
    }
    if (c == 's') {
      if (!length.empty() && length != "l")
        ub("format", "invalid string length modifier");
      if (a.type != Ptr)
        ub("format", "expected string pointer for %s");
      size_t bound = precision < 0 ? SIZE_MAX : size_t(precision);
      if (length.empty())
        body = cstring(a, bound);
      else {
        int stride = mod.target.os == Target::Windows ? 2 : 4;
        while (body.size() < bound) {
          if (++steps > limit)
            error("evaluation step limit exceeded", "E.vm.limit");
          auto wc = unpack(a, stride);
          if (!wc)
            break;
          if (wc > 127) {
            file_error(84);
            return -1;
          }
          body += char(wc);
          a.bits += stride;
        }
      }
    } else if (c == 'c') {
      if ((!length.empty() && length != "l") || floating(a.type) ||
          size(a.type) != 4)
        ub("format", "invalid character conversion");
      if (length == "l" && a.bits > 127) {
        file_error(84);
        return -1;
      }
      body += char(a.bits);
    } else if (string_view("diuoxXp").contains(c) ||
               (mod.dialect.year >= 26 && (c == 'b' || c == 'B'))) {
      if (floating(a.type) || (c == 'p') != (a.type == Ptr) ||
          (c == 'p'
               ? !length.empty()
               : length == "L" || size(a.type) != std::max(4, width_bytes)))
        ub("format", "wrong argument type for integer or pointer format");
      int base = c == 'o'                           ? 8
                 : c == 'x' || c == 'X' || c == 'p' ? 16
                 : c == 'b' || c == 'B'             ? 2
                                                    : 10;
      bool signed_value = c == 'i' || c == 'd';
      int bits = c == 'p' ? 64 : width_bytes * 8;
      uint64_t n = a.bits;
      if (bits < 64)
        n &= (uint64_t(1) << bits) - 1;
      if (signed_value) {
        if ((n >> (bits - 1)) & 1) {
          n = 0 - n;
          if (bits < 64)
            n &= (uint64_t(1) << bits) - 1;
          prefix = "-";
        } else if (flags.contains('+'))
          prefix = "+";
        else if (flags.contains(' '))
          prefix = " ";
      }
      if (c == 'p' || (flags.contains('#') && base == 16 && n))
        prefix = c == 'X' ? "0X" : "0x";
      if (flags.contains('#') && base == 2 && n)
        prefix = c == 'B' ? "0B" : "0b";
      if (n || precision != 0) {
        auto r = std::to_chars(buffer, buffer + sizeof(buffer), n, base);
        body.assign(buffer, r.ptr);
      }
      if (c == 'X')
        for (char &ch : body)
          ch = char(std::toupper(uint8_t(ch)));
      if (precision > int(body.size()))
        body.insert(size_t{0}, precision - body.size(), '0');
      if (c == 'o' && flags.contains('#') && !body.starts_with('0'))
        body = "0" + body;
    } else if (string_view("fFeEgGaA").contains(c)) {
      if (a.type != F64 || (!length.empty() && length != "l" && length != "L"))
        ub("format", "wrong argument type for floating format");
      auto num = std::bit_cast<double>(a.bits);
      if (std::signbit(num)) {
        prefix = "-";
        num = -num;
      } else if (flags.contains('+'))
        prefix = "+";
      else if (flags.contains(' '))
        prefix = " ";
      using Format = std::chars_format;
      auto mode = c == 'f' || c == 'F'   ? Format::fixed
                  : c == 'e' || c == 'E' ? Format::scientific
                  : c == 'a' || c == 'A' ? Format::hex
                                         : Format::general;
      if (mode == Format::general && !precision)
        precision = 1;
      int digits = precision < 0 ? 6 : precision;
      body.resize(size_t(digits) + 512);
      char *first = body.data(), *last = first + body.size();
      auto r = mode == Format::hex && precision < 0
                   ? std::to_chars(first, last, num, mode)
                   : std::to_chars(first, last, num, mode, digits);
      if (r.ec != std::errc{})
        error("floating format exceeds buffer", "E.vm.limit");
      body.resize(r.ptr - first);
      if (std::isfinite(num)) {
        if (mode == Format::hex)
          prefix += c == 'A' ? "0X" : "0x";
        if (flags.contains('#')) {
          auto end = body.find_first_of(mode == Format::hex ? "pP" : "eE");
          if (end == string::npos)
            end = body.size();
          if (!body.contains('.'))
            body.insert(end++, 1, '.');
          if (mode == Format::general) {
            int significant = 0;
            for (size_t i = 0; i < end; ++i)
              if (body[i] != '.' && (significant || body[i] != '0'))
                ++significant;
            significant = std::max(significant, 1);
            if (digits > significant)
              body.insert(end, digits - significant, '0');
          }
        }
      } else
        std::erase(flags, '0');
      if (c >= 'A' && c <= 'Z')
        for (char &ch : body)
          ch = char(std::toupper(uint8_t(ch)));
    } else
      ub("format", "invalid conversion in formatted output");
    int pad = width - int(prefix.size() + body.size());
    bool zeros = flags.contains('0') && !flags.contains('-') &&
                 (precision < 0 || floating(a.type)) && c != 's' && c != 'c';
    if (pad > 0 && !zeros && !flags.contains('-'))
      result.append(pad, ' ');
    result += prefix;
    if (pad > 0 && zeros)
      result.append(pad, '0');
    result += body;
    if (pad > 0 && flags.contains('-'))
      result.append(pad, ' ');
  }
  if (name == "printf" || name == "fprintf") {
    if (!stream_write(stream(name == "printf" ? standard_stream(1) : dst),
                      result))
      return -1;
  } else if (space)
    put(dst, result.substr(0, space - 1) + '\0', {});
  return result.size();
}
} // namespace cf::ir
