#include "ir/vm.hpp"
#include <algorithm>
#include <bit>
#include <cctype>
#include <charconv>
#include <cmath>

namespace cf::ir {
void VM::copy(Value a, Value b, size_t n, bool aggregate) {
  auto [source, off] = resolve(b, n, false, 1, aggregate);
  auto [dest, pos] = resolve(a, n, true, 1, aggregate);
  // A trivial aggregate transfer copies representations, including inactive
  // union storage. It does not read that storage as an object. Still reject
  // transfers from or into a dead complete object.
  if (aggregate && n) {
    check_members(*source, b, n, false);
    check_members(*dest, a, n, true);
    auto dead = [n](Region *r, size_t at) {
      if (string_view(r->initialized)
              .substr(at, n)
              .find_first_not_of(Inactive) != string_view::npos)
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
  auto init = source->initialized.substr(off, n);
  std::map<size_t, Provenance> origins;
  for (auto it = source->pointers.lower_bound(off);
       it != source->pointers.end() && it->first + 8 <= off + n; ++it)
    origins[pos + it->first - off] = it->second;
  std::map<size_t, uint8_t> partial;
  for (auto it = source->partial.lower_bound(off);
       it != source->partial.end() && it->first < off + n; ++it)
    partial[pos + it->first - off] = it->second;
  dest->forget(pos, n);
  dest->partial.insert(partial.begin(), partial.end());
  dest->bytes.replace(pos, n, bytes);
  copy_members(*dest, a, *source, b, n);
  dest->initialized.replace(pos, n, init);
  dest->pointers.insert(origins.begin(), origins.end());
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
// Never pass guest-controlled format strings or pointers to host varargs.
VM::Value VM::print(const string &name, const vector<Value> &args) {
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
  string result;
  size_t p = 0;
  auto peek = [&] { return p < fmt.size() ? fmt[p] : '\0'; };
  auto count = [&]() -> int {
    int n = 0;
    if (peek() == '*') {
      ++p;
      n = int(next().bits);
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
    Value a = next();
    string prefix, body;
    char buffer[1024];
    if (c == 's') {
      if (!length.empty())
        error("wide formatted output not implemented");
      if (a.type != Ptr)
        ub("format", "expected string pointer for %s");
      body = cstring(a, precision < 0 ? SIZE_MAX : size_t(precision));
    } else if (c == 'c')
      body += char(a.bits);
    else if (string_view("diuoxXp").contains(c)) {
      if (floating(a.type) || (c == 'p') != (a.type == Ptr))
        ub("format", "wrong argument type for integer or pointer format");
      int base = c == 'o' ? 8 : c == 'x' || c == 'X' || c == 'p' ? 16 : 10;
      bool signed_value = c == 'i' || c == 'd';
      int bits = c == 'p'         ? 64
                 : length == "hh" ? 8
                 : length == "h"  ? 16
                 : length.empty() ? 32
                 : length == "l"  ? mod.target.long_size() * 8
                                  : 64;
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
      if (n || precision != 0) {
        auto r = std::to_chars(buffer, buffer + sizeof(buffer), n, base);
        body.assign(buffer, r.ptr);
      }
      if (c == 'X')
        for (char &ch : body)
          ch = char(std::toupper(uint8_t(ch)));
      if (precision > int(body.size()))
        body.insert(0, precision - body.size(), '0');
      if (c == 'o' && flags.contains('#') && !body.starts_with('0'))
        body = "0" + body;
    } else if (string_view("fFeEgG").contains(c)) {
      if (a.type != F64)
        ub("format", "wrong argument type for floating format");
      auto num = std::bit_cast<double>(a.bits);
      if (std::signbit(num)) {
        prefix = "-";
        num = -num;
      } else if (flags.contains('+'))
        prefix = "+";
      else if (flags.contains(' '))
        prefix = " ";
      auto mode = c == 'f' || c == 'F'   ? std::chars_format::fixed
                  : c == 'e' || c == 'E' ? std::chars_format::scientific
                                         : std::chars_format::general;
      auto r = std::to_chars(buffer, buffer + sizeof(buffer), num, mode,
                             precision < 0 ? 6 : precision);
      if (r.ec != std::errc{})
        error("floating format exceeds buffer", "E.vm.limit");
      body.assign(buffer, r.ptr);
      if (c >= 'A' && c <= 'Z')
        for (char &ch : body)
          ch = char(std::toupper(uint8_t(ch)));
    } else
      error("unsupported conversion in formatted output", "E.vm.format");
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
  if (name == "printf") {
    if (result.size() + output.size() > memory_limit)
      error("output limit exceeded", "E.vm.limit");
    output += result;
  } else if (space)
    put(dst, result.substr(0, space - 1) + '\0', {});
  return result.size();
}
} // namespace cf::ir
