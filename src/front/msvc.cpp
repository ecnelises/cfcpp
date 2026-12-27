#include "front/msvc.hpp"
#include "front/match.hpp"
#include <algorithm>
#include <cctype>

namespace cf::front {
namespace {
// A decorated name has two independent tables of ten back references.
// A nested function type shares both tables with the enclosing signature.
struct Decoration {
  const Context &ctx;
  string out = "?";
  vector<string> names;
  Types parameters;
  bool valid = true;

  void component(const string &id) {
    auto pos = std::ranges::find(names, id);
    if (pos != names.end()) {
      out += char('0' + (pos - names.begin()));
      return;
    }
    out += id + "@";
    if (names.size() < 10)
      names.push_back(id);
  }

  void identifier(const string &id) {
    if (id.empty() || std::ranges::any_of(id, [](unsigned char c) {
          return c < 128 && c != '_' && !std::isalnum(c);
        })) {
      valid = false;
      return;
    }
    component(id);
  }

  void scope(string name) {
    while (valid && !name.empty()) {
      auto id = unqualified(name);
      if (id.contains('<')) {
        // Use the folded arguments of the primary, including defaults.
        // The spelling alone cannot distinguish a type from a value.
        auto found = ctx.type_instances.find(name);
        if (found == ctx.type_instances.end() || !found->second->object()) {
          valid = false;
          return;
        }
        auto t = found->second->plain;
        auto instance = ctx.instances.find(t);
        auto primary = t->record->primary_template;
        if (!primary || instance == ctx.instances.end()) {
          valid = false;
          return;
        }
        Decoration inner{ctx, "?$"};
        inner.identifier(unqualified(instance->second.name));
        inner.template_arguments(*primary, instance->second);
        valid = inner.valid;
        component(inner.out);
      } else
        identifier(id);
      name = scope_of(name);
    }
    out += '@';
  }

  void number(uint64_t n) {
    if (!n) {
      out += "A@";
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

  void this_type(bool is_const, bool is_volatile, K ref) {
    out += 'E';
    if (ref != K::Void)
      out += ref == K::Ref ? 'G' : 'H';
    out += char('A' + int(is_const) + 2 * int(is_volatile));
  }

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
    case K::Auto:
      out += t->plain == ctx.types.decltype_auto ? "_T" : "_P";
      return;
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
    case K::Member: {
      if (!t->ms_member) {
        valid = false;
        return;
      }
      out += char('P' + cv(t));
      if (!t->member_function()) {
        out += 'E';
        out += char('Q' + cv(t->elem));
        scope(t->record->name);
        type(t->elem);
        return;
      }
      auto fn = t->elem;
      out += '8';
      scope(t->record->name);
      this_type(fn->function_const, fn->function_volatile, fn->function_ref);
      out += 'A';
      result(fn->elem);
      arguments(fn->params, fn->variadic, fn->no_throw);
      return;
    }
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
      for (; t->array(); t = t->elem) {
        if (t->count <= 0) {
          valid = false;
          return;
        }
        number(t->count);
      }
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
    if (t && (t->object() || t->k == K::Enum || t->k == K::Auto ||
              (cv(t) && !t->ptr() && !t->member()))) {
      out += '?';
      out += char('A' + cv(t));
    }
    type(t);
  }

  void arguments(const Types &types, bool variadic, bool no_throw = false,
                 bool explicit_object = false) {
    if (types.empty() && !variadic)
      out += 'X';
    else {
      for (auto t : types) {
        if (!t->ptr() && !t->member())
          t = t->plain;
        if (explicit_object) {
          // _V is part of the parameter encoding. It consumes a
          // back-reference slot, even for a built-in type, but an
          // ordinary parameter of the same type cannot reuse it.
          out += "_V";
          type(t);
          if (parameters.size() < 10)
            parameters.push_back(nullptr);
          explicit_object = false;
          continue;
        }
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

  void template_type(Ty t) {
    if (t->k == K::Fn) {
      if (t->function_const || t->function_volatile ||
          t->function_ref != K::Void) {
        valid = false;
        return;
      }
      out += "$$A6A";
      result(t->elem);
      arguments(t->params, t->variadic, t->no_throw);
      return;
    }
    if (t->k == K::Deduced && t->deduction && t->deduction->record) {
      auto &body = t->deduction->body;
      if (body.empty() || (!body[0].is("struct") && !body[0].is("class") &&
                           !body[0].is("union"))) {
        valid = false;
        return;
      }
      out += body[0].is("union") ? 'T' : body[0].is("class") ? 'V' : 'U';
      scope(t->deduction->name);
      return;
    }
    if (t->array())
      out += "$$B";
    else if (cv(t) && !t->ptr() && !t->member()) {
      out += "$$C";
      out += char('A' + cv(t));
    }
    type(t);
  }

  void template_value(const TemplateArgument &arg, bool deduced) {
    if (!arg.value || arg.value->kind != N::Literal ||
        (!arg.type->integral() && arg.type->k != K::Enum)) {
      valid = false;
      return;
    }
    out += '$';
    if (deduced) {
      out += 'M';
      template_type(arg.type);
    }
    out += '0';
    auto bits = ir::normalize(arg.value->bits, arg.type->ir_type());
    if (int64_t(bits) < 0) {
      out += '?';
      bits = 0 - bits;
    }
    number(bits);
  }

  // The template-id has its own name and parameter tables. In the
  // enclosing table a class specialization occupies one slot, while
  // a function template-id occupies none.
  void template_arguments(const Template &def,
                          const TemplateInstance &instance) {
    auto args = std::span(instance.args);
    auto packs = std::ranges::count(def.params, true, &TemplateParam::pack);
    if (!valid || packs > 1 || args.size() + packs < def.params.size()) {
      valid = false;
      return;
    }
    for (auto &param : def.params) {
      bool deduced = !param.type &&
                     std::ranges::any_of(param.declared, [](const Token &t) {
                       return t.is("auto");
                     });
      auto count =
          param.pack ? instance.args.size() + 1 - def.params.size() : 1;
      if (!count)
        out += param.type ? "$$V" : deduced ? "$M$$VS" : "$S";
      for (auto &arg : args.first(count)) {
        if (!arg.type || arg.type->unit_local ||
            param.type == bool(arg.value)) {
          valid = false;
          return;
        }
        if (param.type)
          template_type(arg.type);
        else
          template_value(arg, deduced);
        if (!valid)
          return;
      }
      args = args.subspan(count);
    }
    valid = args.empty();
  }

  void function_id(const Function &f) {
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
  }
};
} // namespace

// Keep internal names for signatures without a supported representation.
std::optional<string> msvc_symbol(const Context &ctx, const Function &f,
                                  const Template *pattern,
                                  const Scope *binding) {
  if (f.constrained || (f.owner && f.owner->lambda))
    return std::nullopt;
  Decoration d{ctx};
  if (f.function_template) {
    if (!pattern || !binding || !pattern->constraint.empty() ||
        !pattern->trailing.empty() || binding->local_arguments)
      return std::nullopt;
    Decoration inner{ctx, "?$"};
    inner.function_id(f);
    inner.template_arguments(*pattern, template_instance(*pattern, *binding));
    if (!inner.valid)
      return std::nullopt;
    d.out += inner.out + '@';
  } else
    d.function_id(f);
  d.scope(f.owner ? f.owner->name : scope_of(f.name));
  if (!f.owner)
    d.out += 'Y';
  else {
    char access = f.access == Access::Public      ? 'Q'
                  : f.access == Access::Protected ? 'I'
                                                  : 'A';
    // An explicit object is a regular first argument in the x64 ABI.
    d.out += char(access + (!f.implicit_object() ? 2 : f.is_virtual ? 4 : 0));
    if (f.implicit_object())
      d.this_type(f.is_const, f.is_volatile, f.ref_qualifier);
  }
  d.out += 'A';
  // Only a function template spells a deduced return pattern in the
  // name. An ordinary member of a class template omits it too.
  auto result = f.return_pattern ? f.return_pattern : f.result;
  if (f.ctor || f.dtor ||
      (!f.function_template && result && result->placeholder()))
    d.out += '@';
  else
    d.result(result);
  Types params;
  for (auto v : f.params)
    params.push_back(v->type);
  d.arguments(params, f.variadic, false, f.explicit_object());
  if (!d.valid)
    return std::nullopt;
  return std::move(d.out);
}

std::optional<string> msvc_symbol(const Context &ctx, const Variable &v) {
  Decoration d{ctx};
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
  if (v.type->ms_member) {
    d.out += 'E';
    d.out += char('Q' + d.cv(v.type->elem));
    d.scope(v.type->record->name);
  } else
    d.out += char('A' + d.cv(t));
  if (!d.valid)
    return std::nullopt;
  return std::move(d.out);
}
} // namespace cf::front
