#include "front/msvc.hpp"
#include <algorithm>
#include <cctype>

namespace cf::front {
namespace {
// A decorated name has two independent tables of ten back references.
// A nested function type shares both tables with the enclosing signature.
struct Decoration {
  string out = "?";
  vector<string> names;
  Types parameters;
  bool valid = true;

  void identifier(const string &id) {
    if (id.empty() || std::ranges::any_of(id, [](unsigned char c) {
          return c < 128 && c != '_' && !std::isalnum(c);
        })) {
      valid = false;
      return;
    }
    auto pos = std::ranges::find(names, id);
    if (pos != names.end()) {
      out += char('0' + (pos - names.begin()));
      return;
    }
    out += id + "@";
    if (names.size() < 10)
      names.push_back(id);
  }

  void scope(string name) {
    while (valid && !name.empty()) {
      identifier(unqualified(name));
      name = scope_of(name);
    }
    out += '@';
  }

  void number(int n) {
    if (n <= 0) {
      valid = false;
      return;
    }
    if (n <= 10) {
      out += char('0' + n - 1);
      return;
    }
    string digits;
    while (n) {
      digits += char('A' + n % 16);
      n /= 16;
    }
    out.append(digits.rbegin(), digits.rend());
    out += '@';
  }

  static int cv(Ty t) { return int(t->is_const) + 2 * int(t->is_volatile); }

  void type(Ty t) {
    if (!t || !valid) {
      valid = false;
      return;
    }
    static constexpr string_view builtin[] = {
        "X", "_N", "D", "C", "E", "_Q", "_S", "_U", "_W", "F",
        "G", "H",  "I", "J", "K", "_J", "_K", "M",  "N",  "O"};
    static_assert(std::size(builtin) == int(K::LongDouble) + 1);
    if (t->k <= K::LongDouble) {
      out += builtin[int(t->k)];
      return;
    }
    switch (t->k) {
    case K::Null:
      out += "$$T";
      return;
    case K::Record:
      out += t->record->is_union ? 'T' : t->record->is_class ? 'V' : 'U';
      scope(t->record->name);
      return;
    case K::Enum:
      out += "W4";
      scope(t->plain->name);
      return;
    case K::Ptr:
    case K::Ref:
    case K::RRef:
      if (t->ptr())
        out += char('P' + cv(t));
      else
        out += t->k == K::Ref ? "A" : "$$Q";
      if (auto fn = t->elem; fn->k == K::Fn) {
        out += "6A";
        result(fn->elem);
        arguments(fn->params, fn->variadic, fn->no_throw);
      } else {
        out += 'E';
        out += char('A' + (t->elem->array() ? 0 : cv(t->elem)));
        type(t->elem);
      }
      return;
    case K::Array: {
      Ty elem = t;
      int rank = 0;
      while (elem->array()) {
        ++rank;
        elem = elem->elem;
      }
      out += 'Y';
      number(rank);
      for (; t->array(); t = t->elem)
        number(t->count);
      if (cv(elem)) {
        out += "$$C";
        out += char('A' + cv(elem));
      }
      type(elem);
      return;
    }
    default:
      valid = false;
    }
  }

  void result(Ty t) {
    if (t && (t->object() || t->k == K::Enum || (cv(t) && !t->ptr()))) {
      out += '?';
      out += char('A' + cv(t));
    }
    type(t);
  }

  void arguments(const Types &types, bool variadic, bool no_throw = false) {
    if (types.empty() && !variadic)
      out += 'X';
    else {
      for (auto t : types) {
        if (!t->ptr())
          t = t->plain;
        auto pos = std::ranges::find(parameters, t);
        if (pos != parameters.end()) {
          out += char('0' + (pos - parameters.begin()));
          continue;
        }
        auto start = out.size();
        type(t);
        if (out.size() > start + 1 && parameters.size() < 10)
          parameters.push_back(t);
      }
      out += variadic ? 'Z' : '@';
    }
    out += no_throw ? "_E" : "Z";
  }

  void function_name(const Function &f) {
    static const Map<string> operators = {
        {"operator new", "2"},        {"operator delete", "3"},
        {"operator=", "4"},           {"operator>>", "5"},
        {"operator<<", "6"},          {"operator!", "7"},
        {"operator==", "8"},          {"operator!=", "9"},
        {"operator[]", "A"},          {"operator->", "C"},
        {"operator*", "D"},           {"operator++", "E"},
        {"operator--", "F"},          {"operator-", "G"},
        {"operator+", "H"},           {"operator&", "I"},
        {"operator->*", "J"},         {"operator/", "K"},
        {"operator%", "L"},           {"operator<", "M"},
        {"operator<=", "N"},          {"operator>", "O"},
        {"operator>=", "P"},          {"operator,", "Q"},
        {"operator()", "R"},          {"operator~", "S"},
        {"operator^", "T"},           {"operator|", "U"},
        {"operator&&", "V"},          {"operator||", "W"},
        {"operator*=", "X"},          {"operator+=", "Y"},
        {"operator-=", "Z"},          {"operator/=", "_0"},
        {"operator%=", "_1"},         {"operator>>=", "_2"},
        {"operator<<=", "_3"},        {"operator&=", "_4"},
        {"operator|=", "_5"},         {"operator^=", "_6"},
        {"operator new[]", "_U"},     {"operator delete[]", "_V"},
        {"operator co_await", "__L"}, {"operator<=>", "__M"}};
    auto id = unqualified(f.name);
    if (f.ctor || f.dtor)
      out += f.ctor ? "?0" : "?1";
    else if (auto it = operators.find(id); it != operators.end())
      out += "?" + it->second;
    else if (f.owner && id.starts_with("operator "))
      out += "?B";
    else
      identifier(id);
    scope(f.owner ? f.owner->name : scope_of(f.name));
  }
};
} // namespace

// Keep the internal encoding for signatures with no supported MSVC
// representation. In particular, a template needs its own name table.
std::optional<string> msvc_symbol(const Function &f) {
  if (f.instantiated || f.function_template || f.explicit_object() ||
      (f.owner && f.owner->lambda))
    return std::nullopt;
  Decoration d;
  d.function_name(f);
  if (!f.owner)
    d.out += 'Y';
  else {
    char access = f.access == Access::Public      ? 'Q'
                  : f.access == Access::Protected ? 'I'
                                                  : 'A';
    d.out += char(access + (f.is_static ? 2 : f.is_virtual ? 4 : 0));
    if (!f.is_static) {
      d.out += 'E';
      if (f.ref_qualifier != K::Void)
        d.out += f.ref_qualifier == K::Ref ? 'G' : 'H';
      d.out += char('A' + int(f.is_const) + 2 * int(f.is_volatile));
    }
  }
  d.out += 'A';
  if (f.ctor || f.dtor)
    d.out += '@';
  else
    d.result(f.result);
  Types params;
  for (auto v : f.params)
    params.push_back(v->type);
  d.arguments(params, f.variadic);
  if (!d.valid)
    return std::nullopt;
  return std::move(d.out);
}

std::optional<string> msvc_symbol(const Variable &v) {
  Decoration d;
  d.scope(v.name);
  d.out += !v.owner                        ? '3'
           : v.access == Access::Public    ? '2'
           : v.access == Access::Protected ? '1'
                                           : '0';
  auto t = v.type;
  if (t->array()) {
    t = t->elem;
    d.out += char('P' + d.cv(t));
    d.out += char('A' + d.cv(t));
    d.type(t);
  } else {
    d.type(t);
    if (t->ptr() || t->ref()) {
      d.out += 'E';
      t = t->elem;
    }
  }
  d.out += char('A' + d.cv(t));
  if (!d.valid)
    return std::nullopt;
  return std::move(d.out);
}
} // namespace cf::front
