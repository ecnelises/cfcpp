#include "front/uuid.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
int digit(char c) {
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'a' && c <= 'f')
    return c - 'a' + 10;
  if (c >= 'A' && c <= 'F')
    return c - 'A' + 10;
  return -1;
}

// The three initial fields are integers in target byte order. Data4 is
// an array of bytes in the order written, even on a little-endian target.
string representation(string_view uuid) {
  string bytes;
  for (size_t i = 0; i < uuid.size();) {
    if (uuid[i] == '-') {
      ++i;
      continue;
    }
    bytes += char((digit(uuid[i]) << 4) | digit(uuid[i + 1]));
    i += 2;
  }
  std::reverse(bytes.begin(), bytes.begin() + 4);
  std::swap(bytes[4], bytes[5]);
  std::swap(bytes[6], bytes[7]);
  return bytes;
}
} // namespace

std::optional<string> windows_uuid(string_view text) {
  if (text.size() == 38 && text.front() == '{' && text.back() == '}')
    text = text.substr(1, 36);
  if (text.size() != 36)
    return {};
  string result;
  for (size_t i = 0; i < text.size(); ++i) {
    if (i == 8 || i == 13 || i == 18 || i == 23) {
      if (text[i] != '-')
        return {};
      result += '-';
    } else {
      int n = digit(text[i]);
      if (n < 0)
        return {};
      result += "0123456789abcdef"[n];
    }
  }
  return result;
}

Expr Parser::uuid_expression(Loc loc) {
  need("(");
  Ty type = enclosed_type();
  string value;
  if (!type) {
    ++unevaluated;
    auto operand = expression();
    --unevaluated;
    type = operand->type;
    bool zero = operand->null_constant();
    if (!zero && type && type->integral()) {
      auto number = try_constant(ctx, operand);
      zero = number && number->address.empty() && !number->bits;
    }
    if (zero)
      value = "00000000-0000-0000-0000-000000000000";
  }
  need(")");
  if (value.empty()) {
    // A specialization without an attribute may have one unambiguous
    // identifier among its type arguments. A base class is not a source.
    Types work{type};
    std::unordered_set<Ty> seen;
    while (!work.empty()) {
      auto t = work.back();
      work.pop_back();
      if (!t)
        continue;
      if (t->ref())
        t = t->elem;
      if (t->ptr() || t->array())
        t = t->elem;
      t = t->plain;
      if ((!t->object() && t->k != K::Enum) || !seen.insert(t).second)
        continue;
      if (auto id = ctx.type_uuids.find(t); id != ctx.type_uuids.end()) {
        const auto &uuid = id->second;
        if (!value.empty() && value != uuid)
          diagnostic(loc, "multiple UUIDs for __uuidof", "E.windows.uuid");
        value = uuid;
      } else if (auto it = ctx.instances.find(t); it != ctx.instances.end()) {
        for (const auto &arg : it->second.args)
          if (!arg.value && arg.type)
            work.push_back(arg.type);
      }
    }
    if (value.empty())
      diagnostic(loc, "no UUID associated with this type", "E.windows.uuid");
  }

  // The SDK supplies the layout. A forward declaration suffices for
  // taking the address or passing a const reference.
  auto guid = lookup_type("::_GUID", false, nullptr, LookupKind::TypeOnly);
  if (!guid) {
    guid = ctx.new_record("_GUID", loc).type;
    ctx.names["_GUID"] = guid;
  }
  if (!guid->object() || (!guid->incomplete() && guid->size() != 16))
    diagnostic(loc, "invalid _GUID type", "E.windows.uuid");
  auto &object = ctx.uuid_objects[value];
  if (!object) {
    string symbol = "_GUID_" + value;
    std::ranges::replace(symbol, '-', '_');
    object = ctx.variable(symbol, ty.qualify(guid, true), loc, Storage::Global);
    object->symbol = symbol;
    object->constant = object->inline_storage = true;
    object->image =
        ir::Data{symbol, representation(value), 4, false, true, {}, true};
  }
  return ctx.use(object, loc);
}
} // namespace cf::front
