#include "front/allocation.hpp"
#include "front/builtin.hpp"
#include "front/parser.hpp"
#include "front/precedence.hpp"
#include <algorithm>
#include <bit>
#include <cctype>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <utility>

namespace cf::front {
namespace {
Expr independent(Expr value) {
  value->type_dependence = TypeDependence::Independent;
  return value;
}

// [temp.dep.expr] Only the written target type determines a cast's type
// dependence. Converting an operand to its own type can return it unchanged.
struct CastTarget {
  TypeDependence dependence;
  explicit CastTarget(bool fixed)
      : dependence(fixed ? TypeDependence::Independent
                         : TypeDependence::Dependent) {}
  Expr mark(Expr value) const {
    value->type_dependence = dependence;
    return value;
  }
};
} // namespace

Args Parser::list(string_view end, bool trailing) {
  Args args;
  if (take(end))
    return args;
  for (;;) {
    args.push_back(is("{") ? braced() : expression(2));
    if (take(end))
      return args;
    need(",");
    if (trailing && take(end))
      return args;
  }
}
Expr Parser::braced() {
  Depth guard(*this);
  auto open = need("{");
  auto loc = open.loc;
  if (!is(".")) {
    auto result = ctx.make(N::Init, loc, nullptr, list("}", true));
    if (open.expanded_pack)
      result->type_dependence = TypeDependence::Dependent;
    return result;
  }
  Args members;
  for (;;) {
    if (!take("."))
      diagnostic(peek().loc,
                 "cannot mix designated and positional initializers",
                 "E.init.designator");
    auto field = identifier();
    bool direct = is("{");
    if (!direct)
      need("=");
    auto value = is("{") ? braced() : expression(2);
    auto item = ctx.make(N::Init, field.loc, nullptr, {value}, field.text);
    item->bits = direct;
    members.push_back(item);
    if (take("}"))
      break;
    need(",");
    if (take("}"))
      break;
  }
  return ctx.make(N::Init, loc, nullptr, std::move(members), "designated");
}
Expr Parser::conditional_tail(Expr condition, Loc question) {
  auto yes = expression();
  need(":");
  return conditional(condition, yes, expression(2), question);
}
Expr Parser::expression(int min) {
  Depth guard(*this);
  auto a = prefix();
  for (;;) {
    int prec = precedence(peek().text);
    if (prec < min)
      break;
    auto op = pop();
    if (op.is("?"))
      a = conditional_tail(a, op.loc);
    else if (prec == 2)
      a = assign(op.text, a, is("{") ? braced() : expression(2), op.loc);
    else
      a = binary(op.text, a, expression(prec + 1), op.loc);
  }
  return a;
}
Expr Parser::number(const Token &t) {
  auto s = t.text;
  bool hex = s.starts_with("0x") || s.starts_with("0X");
  size_t pos = hex || s.starts_with("0b") || s.starts_with("0B") ? 2 : 0;
  bool bad_separator = false;
  auto digits = [&](bool hexadecimal) {
    auto digit = [&](unsigned char c) {
      return hexadecimal ? std::isxdigit(c) : std::isdigit(c);
    };
    auto first = pos;
    while (pos < s.size()) {
      if (s[pos] == '\'') {
        if (pos == first || pos + 1 == s.size() || !digit(s[pos + 1]))
          bad_separator = true;
      } else if (!digit(s[pos]))
        break;
      ++pos;
    }
    return pos != first;
  };
  bool significand = digits(hex);
  bool floating = false, exponent = false;
  if (pos < s.size() && s[pos] == '.') {
    floating = true;
    ++pos;
    significand |= digits(hex);
  }
  if (pos < s.size() && (hex ? (s[pos] == 'p' || s[pos] == 'P')
                             : (s[pos] == 'e' || s[pos] == 'E'))) {
    floating = exponent = true;
    ++pos;
    if (pos < s.size() && (s[pos] == '+' || s[pos] == '-'))
      ++pos;
    if (!digits(false))
      diagnostic(t.loc, "expected digits in floating literal exponent",
                 "E.literal.floating");
  }
  if (floating && (!significand || bad_separator || (hex && !exponent)))
    diagnostic(t.loc, "invalid floating literal '" + t.text + "'",
               "E.literal.floating");
  K type = K::Double;
  if (pos < s.size()) {
    auto tail = string_view(s).substr(pos);
    bool fixed = floating && ctx.opt.dialect.year >= 23;
    if (floating && (tail == "f" || tail == "F"))
      type = K::Float;
    else if (floating && (tail == "l" || tail == "L"))
      type = K::LongDouble;
    else if (fixed && (tail == "f32" || tail == "F32"))
      type = K::Float32;
    else if (fixed && (tail == "f64" || tail == "F64"))
      type = K::Float64;
    else if ((floating || !ctx.opt.ms_extensions || !ms_integer_width(tail)) &&
             tail.find_first_not_of(floating ? "fFlL" : "uUlLzZ") !=
                 tail.npos &&
             (tail.starts_with('_') ||
              std::isalpha(static_cast<unsigned char>(tail.front()))))
      return numeric_literal(t, pos, floating);
    if (type != K::Double)
      s.resize(pos);
  }
  if (!floating) {
    auto n = integer_literal(t, ctx.opt.dialect, ctx.opt.ms_extensions);
    auto literal = ctx.literal(t.loc, ty.integer(n, t.loc), n.value);
    literal->integer_literal = true;
    return literal;
  }
  std::erase(s, '\'');
  bool small = type == K::Float || type == K::Float32;
  char *end = nullptr;
  // Convert directly to the selected precision. ERANGE can also mean
  // a correctly rounded subnormal or zero at the bottom of the range.
  auto convert = [&]<class Word>(auto value) -> uint64_t {
    if (end != s.data() + s.size() || !std::isfinite(value))
      diagnostic(t.loc, "invalid or out-of-range floating literal",
                 "E.literal.floating");
    return std::bit_cast<Word>(value);
  };
  uint64_t bits =
      small ? convert.operator()<uint32_t>(std::strtof(s.c_str(), &end))
            : convert.operator()<uint64_t>(std::strtod(s.c_str(), &end));
  return independent(literal(t.loc, bits, type));
}
Expr Parser::string_value() {
  auto first = pop();
  auto joined = decode(first, ctx.opt.dialect);
  while (peek().kind == Kind::String) {
    auto next = decode(pop(), ctx.opt.dialect);
    if (joined.prefix.empty())
      joined.prefix = next.prefix;
    if (!next.prefix.empty() && next.prefix != joined.prefix)
      diagnostic(first.loc, "incompatible string encodings");
    joined.units.insert(joined.units.end(), next.units.begin(),
                        next.units.end());
    joined.bytes += next.bytes;
    joined.largest_escape =
        std::max(joined.largest_escape, next.largest_escape);
    if (!next.suffix.empty()) {
      if (!joined.suffix.empty() && joined.suffix != next.suffix)
        diagnostic(first.loc,
                   "different suffixes in concatenated string literals",
                   "E.literal.concat");
      joined.suffix = next.suffix;
    }
  }
  auto string = ctx.string_node(first, joined);
  if (joined.suffix.empty())
    return string;
  auto length = ctx.literal(first.loc, ty.size_type(), string->type->count - 1);
  return user_literal(first, joined.suffix, {string, length});
}
// A type name alone does not distinguish a cast from the beginning of a
// parenthesized expression, e.g. (Widget{1}, Widget{2}). Prefer the type-id
// interpretation only when it consumes the complete operand.
Ty Parser::enclosed_type(bool cast) {
  if (!type_start())
    return nullptr;
  // A functional conversion such as (int(n) + 1) first looks like a
  // function type. A failed parameter-clause can leave one or more
  // scopes open. Popping only the innermost scope at the end of the
  // function would expose its locals to subsequent declarations.
  auto saved = pos;
  auto outer = scopes.size();
  auto enclosing = owner;
  auto operand = unevaluated;
  auto spliced = spliced_access;
  auto accesses = specifier_access ? specifier_access->size() : 0;
  auto prefix = std::exchange(annotations, {});
  auto trace = ctx.opt.semantics;
  auto first = trace ? trace->checkpoint() : 0;
  // [dcl.ambig.res] A type-id takes precedence only if it can be
  // followed by the operand of a cast. (T())+n can be a cast to a
  // function type (and is ill-formed), while (T()).m must be parsed
  // as an expression. Other contexts such as sizeof accept a type-id
  // without a following operand.
  auto cast_operand = [&] {
    size_t i = 1;
    while (is("++", i) || is("--", i))
      ++i;
    const auto &next = peek(i);
    if (next.is("("))
      return !is(")", i + 1);
    if (next.is("["))
      return peek(i + 1).id() || is("]", i + 1) || is("=", i + 1) ||
             is("&", i + 1) || is("*", i + 1) || is("...", i + 1);
    return next.id() || next.kind == Kind::Number ||
           next.kind == Kind::Character || next.kind == Kind::String ||
           next.is("::") || next.is("*") || next.is("&") || next.is("+") ||
           next.is("-") || next.is("~") || next.is("!") || next.is("^^") ||
           next.is("[:");
  };
  try {
    auto type = type_id(false, SpecifierUse::Operand);
    if (is(")") && (!cast || cast_operand())) {
      annotations = std::move(prefix);
      return type;
    }
  } catch (const Error &ex) {
    // In (bool(ns::f<I>())) the speculative function type would
    // require f to name a class template. Retry as an expression if
    // that lookup failed in the immediate context.
    // An error in the instantiated class body is outside the
    // tentative type-id. Retrying as an expression loses its location.
    if (ex.code == "E.lookup.type" && !ex.notes.empty())
      throw;
    if (ex.code != "E.parse" && ex.code != "E.lookup.type" &&
        !((ex.code == "E.splice.type" || ex.code == "E.splice.qualifier") &&
          !tokens[saved].is("typename")) &&
        !(ex.code == "E.template" && ex.notes.empty()))
      throw;
  }
  pos = saved;
  while (scopes.size() > outer)
    leave();
  owner = enclosing;
  unevaluated = operand;
  spliced_access = spliced;
  annotations = std::move(prefix);
  if (specifier_access)
    specifier_access->resize(accesses);
  if (trace)
    trace->abandon(first);
  return nullptr;
}
Expr Parser::prefix() {
  Depth guard(*this);
  auto t = peek();
  if (take("^^"))
    return reflect_expression(t.loc);
  if (is("&") && is("[:", 1)) {
    pop();
    if (followed_by_scope())
      if (auto e = member_address(t.loc))
        return e;
    return splice_expression(nullptr, false, true);
  }
  if (take("co_await") || take("co_yield")) {
    start_coroutine(t.loc);
    if (handler_depth || static_init_depth)
      diagnostic(t.loc, "await outside a suspension context",
                 "E.coroutine.context");
    if (t.is("co_await"))
      return await_expression(prefix(), t.loc, "explicit");
    auto item = is("{") ? braced() : expression(2);
    return await_expression(coroutine_call("yield_value", {item}, t.loc), t.loc,
                            "yield");
  }
  if (is("+") || is("-") || is("!") || is("~") || is("*") || is("&") ||
      is("++") || is("--")) {
    pop();
    bool qualified =
        t.is("&") &&
        (is("::") || (is("decltype") && followed_by_scope()) ||
         (peek().id() && !keyword(peek().text) &&
          (is("::", 1) || is("<", 1) || (is("...", 1) && is("[", 2)))));
    if (qualified)
      if (auto e = member_address(t.loc))
        return e;
    auto operand = prefix();
    if (t.is("&") && operand->kind == N::Function && operand->fn &&
        operand->fn->explicit_object() &&
        (!qualified || operand->parenthesized))
      diagnostic(t.loc,
                 "address of an explicit object member requires a qualified-id",
                 "E.object.address");
    return unary(t.text, operand, t.loc);
  }
  if (is("sizeof") && is("...", 1)) {
    pos += 2;
    need("(");
    auto id = identifier();
    need(")");
    auto entries = pack(id.text);
    if (!entries)
      diagnostic(id.loc, "expected a parameter pack", "E.template.pack");
    return independent(ctx.literal(id.loc, ty.size_type(), entries->size()));
  }
  if (take("sizeof") || take("alignof")) {
    Ty type = nullptr;
    auto inspect = [&](Expr operand) {
      if (operand->bit_field())
        diagnostic(t.loc, t.text + " cannot be applied to a bit-field",
                   "E.bitfield.sizeof");
      return operand->type;
    };
    if (take("(")) {
      type = enclosed_type();
      if (!type) {
        ++unevaluated;
        type = inspect(expression());
        --unevaluated;
      }
      need(")");
    } else {
      ++unevaluated;
      type = inspect(prefix());
      --unevaluated;
    }
    if (type && type->ref())
      type = type->elem;
    // [expr.alignof] An array can have unknown bound. Its element
    // type must still be a complete object type.
    if (t.is("alignof"))
      while (type && type->array())
        type = type->elem;
    complete_class(type, t.loc);
    if (!type || type->incomplete())
      diagnostic(t.loc, t.text + " requires a complete type");
    return independent(ctx.literal(
        t.loc, ty.size_type(), t.is("sizeof") ? type->size() : type->align()));
  }
  if (take("noexcept")) {
    need("(");
    ++unevaluated;
    auto value = expression();
    --unevaluated;
    need(")");
    return independent(literal(t.loc, !can_throw(value), K::Bool));
  }
  if (take("throw"))
    return throw_expression(t.loc);
  if (ctx.opt.ms_extensions && ctx.opt.target.windows_x64() &&
      (take("__uuidof") || take("_uuidof")))
    return postfix(independent(uuid_expression(t.loc)));
  if (take("typeid"))
    return postfix(independent(type_id_expression(t.loc)));
  if (take("dynamic_cast") || take("static_cast") || take("reinterpret_cast") ||
      take("const_cast")) {
    need("<");
    auto begin = pos;
    Ty target = type_id();
    CastTarget cast(fixed_type_tokens(begin, pos));
    need(">");
    need("(");
    auto e = expression();
    need(")");
    auto result = t.is("dynamic_cast") ? dynamic_conversion(e, target, t.loc)
                                       : named_cast(t, e, target);
    return postfix(cast.mark(result));
  }
  if (is("(")) {
    ++pos;
    auto begin = pos;
    if (auto type = enclosed_type(true)) {
      CastTarget cast(fixed_type_tokens(begin, pos));
      need(")");
      require_destructor(type, t.loc);
      if (type->object())
        return cast.mark(construct(type, {prefix()}, t.loc));
      return cast.mark(convert(prefix(), type, Conversion::Explicit));
    }
    --pos;
  }
  bool global_storage = is("::") && (is("new", 1) || is("delete", 1));
  if (global_storage)
    pop();
  if (take("new"))
    return allocation(t.loc, false, global_storage);
  if (take("delete")) {
    bool array = take("[");
    if (array)
      need("]");
    auto arg = decay(prefix());
    if (!arg->type->ptr() || arg->type->elem->k == K::Void ||
        arg->type->elem->k == K::Fn)
      diagnostic(t.loc, "delete requires a pointer to object type",
                 "E.delete.type");
    complete_class(arg->type->elem, t.loc);
    if (ctx.opt.dialect.year >= 26 && arg->type->elem->incomplete())
      diagnostic(t.loc, "deleting an incomplete class type",
                 "E.delete.incomplete");
    auto type = arg->type->elem;
    auto deallocate = select_deallocation(type, t.loc, array, global_storage);
    if (!delete_form(deallocate, ty).destroying)
      require_destructor(type, t.loc);
    auto n = ctx.make(N::Delete, t.loc, ty[K::Void], {arg},
                      global_storage ? "global" : "");
    n->fn = deallocate;
    n->bits = array;
    n->array_cookie = array && array_cookie(type, t.loc);
    return n;
  }
  return postfix(primary());
}
Expr Parser::primary() {
  Token t = peek();
  if (t.is("::") && peek(1).id() && is("(", 2) &&
      builtin_expression(peek(1).text, ctx.opt.target)) {
    ++pos;
    t = peek();
  }
  if (is("[:") || (is("template") && is("[:", 1)))
    return splice_expression();
  if (is("[")) {
    try {
      return lambda();
    } catch (Error &e) {
      // [temp.deduct.general] Substitution inside a lambda appearing in
      // a signature is outside that signature's immediate context.
      if (template_depth && unevaluated && e.notes.empty())
        e.notes.emplace_back(t.loc, "in the instantiation of this lambda");
      throw;
    }
  }
  if (is("requires"))
    return independent(requires_expression());
  if (t.kind == Kind::Number)
    return number(pop());
  if (t.kind == Kind::Character) {
    auto q = character_literal(pop(), ctx.opt.dialect, ctx.opt.target);
    K kind = q.multi            ? K::Int
             : q.prefix == "u8" ? K::Char8
             : q.prefix == "u"  ? K::Char16
             : q.prefix == "U"  ? K::Char32
             : q.prefix == "L"  ? K::WChar
                                : K::Char;
    auto value = literal(t.loc, q.bits, kind);
    value->integer_literal = false;
    return q.suffix.empty() ? independent(value)
                            : user_literal(t, q.suffix, {value});
  }
  if (t.kind == Kind::String)
    return string_value();
  if (auto op = string_builtin(t.text)) {
    pop();
    need("(");
    using B = StringBuiltin;
    auto element = ty[op->unit == B::Byte   ? K::Void
                      : op->unit == B::Wide ? K::WChar
                      : op->unit == B::UTF8 ? K::Char8
                                            : K::Char];
    auto pointer = ty.ptr(ty.qualify(element, true));
    Args args{convert(expression(2), pointer)};
    auto result = ty.size_type();
    if (op->operation != B::Length) {
      need(",");
      if (op->operation == B::Find) {
        auto needle =
            op->unit == B::Wide || op->unit == B::UTF8 ? element : ty[K::Int];
        args.push_back(convert(expression(2), needle));
        result = ty.ptr(element);
      } else {
        args.push_back(convert(expression(2), pointer));
        result = ty[K::Int];
      }
    }
    if (op->bounded) {
      need(",");
      args.push_back(convert(expression(2), ty.size_type()));
    }
    need(")");
    return ctx.make(N::StringOperation, t.loc, result, std::move(args), t.text);
  }
  if (auto op = floating_builtin(t.text)) {
    pop();
    need("(");
    using B = FloatingBuiltin;
    auto kind = op->format == B::Float        ? K::Float
                : op->format == B::LongDouble ? K::LongDouble
                                              : K::Double;
    // Construct target bits directly. Converting a signaling NaN
    // through the host's floating-point registers can quiet it.
    bool single = kind == K::Float;
    uint64_t bits = single ? 0x7f800000ull : 0x7ff0000000000000ull;
    if (op->value != B::Infinity) {
      auto loc = peek().loc;
      if (peek().kind != Kind::String)
        diagnostic(loc, "NaN payload requires a string literal",
                   "E.builtin.nan");
      string payload;
      do {
        auto q = decode(pop(), ctx.opt.dialect);
        if (!q.prefix.empty() || !q.suffix.empty())
          diagnostic(loc, "expected an ordinary NaN payload string",
                     "E.builtin.nan");
        payload += q.bytes;
      } while (peek().kind == Kind::String);
      uint64_t value = 0;
      if (!payload.empty()) {
        string_view digits = payload;
        int base = 10;
        if (digits.starts_with("0x") || digits.starts_with("0X")) {
          digits.remove_prefix(2);
          base = 16;
        } else if (digits.starts_with('0'))
          base = 8;
        auto end = digits.data() + digits.size();
        auto result = std::from_chars(digits.data(), end, value, base);
        if (result.ec != std::errc{} || result.ptr != end)
          diagnostic(loc, "invalid numeric NaN payload", "E.builtin.nan");
      }
      uint64_t quiet = uint64_t(1) << (single ? 22 : 51);
      value &= quiet - 1;
      if (op->value == B::Quiet)
        value |= quiet;
      else if (!value)
        value = quiet >> 1;
      bits |= value;
    }
    need(")");
    return independent(literal(t.loc, bits, kind));
  }
  if (take("true") || take("false"))
    return independent(literal(t.loc, t.is("true"), K::Bool));
  if (take("nullptr"))
    return independent(literal(t.loc, 0, K::Null));
  if (take("this")) {
    if (owner && owner->lambda) {
      if (!owner->field("__cf_host"))
        diagnostic(t.loc, "'this' is not captured");
      auto host = named("__cf_host", t.loc);
      return host->type->ptr() ? host : address(host, t.loc);
    }
    if (!self)
      diagnostic(t.loc, "invalid use of 'this'", "E.object.this");
    return id_expression(self, t.loc);
  }
  if (take("(")) {
    auto e = expression();
    need(")");
    if (t.expanded_pack)
      e->type_dependence = TypeDependence::Dependent;
    if (e->kind == N::Name || e->kind == N::Field || e->kind == N::Function)
      e->parenthesized = true;
    return e;
  }
  if (take("__builtin_cfcpp_exception")) {
    need("(");
    auto action = identifier().text;
    auto type = ty[K::Void];
    Args args;
    if (action == "get_terminate" || action == "set_terminate") {
      type = ty.ptr(ty.function(ty[K::Void], {}));
      if (action == "set_terminate") {
        need(",");
        args.push_back(convert(expression(2), type));
      }
    } else if (action == "count")
      type = ty[K::Int];
    else if (action == "current")
      type = ty.ptr(ty[K::Void]);
    else if (action == "retain" || action == "release" || action == "rethrow") {
      need(",");
      args.push_back(convert(expression(2), ty.ptr(ty[K::Void])));
    } else if (action != "terminate")
      diagnostic(t.loc, "invalid exception operation");
    need(")");
    ctx.exceptions = true;
    return ctx.make(N::ExceptionOp, t.loc, type, std::move(args), action);
  }
  if (take("__builtin_launder")) {
    need("(");
    auto p = decay(expression(2));
    need(")");
    if (!p->type->ptr() || p->type->elem->k == K::Void ||
        p->type->elem->k == K::Fn)
      diagnostic(t.loc, "launder requires a pointer to an object",
                 "E.lifetime.type");
    return ctx.make(N::Launder, t.loc, p->type, {p});
  }
  if (take("__builtin_cfcpp_start_lifetime_as")) {
    since(23, t.loc, "explicit object creation in storage");
    need("(");
    auto p = decay(expression(2));
    if (!p->type->ptr() || p->type->elem->incomplete() ||
        p->type->elem->k == K::Void || p->type->elem->k == K::Fn)
      diagnostic(t.loc, "start_lifetime_as requires a complete object type",
                 "E.lifetime.type");
    need(",");
    auto count = convert(expression(2), ty.size_type());
    need(",");
    Args arguments{p, count, boolean(expression(2))};
    if (take(",")) {
      arguments.push_back(boolean(expression(2)));
      need(",");
      arguments.push_back(boolean(expression(2)));
    }
    need(")");
    return ctx.make(N::StartLifetime, t.loc, p->type, std::move(arguments),
                    "as");
  }
  if (take("__builtin_cfcpp_start_lifetime")) {
    since(26, t.loc, "explicit lifetime start");
    need("(");
    auto object = expression(2);
    need(")");
    if (!object->type || !object->lvalue || object->type->incomplete() ||
        (!object->type->array() && !object->type->object()))
      diagnostic(t.loc, "start_lifetime requires a complete aggregate lvalue",
                 "E.lifetime.type");
    return ctx.make(N::StartLifetime, t.loc, ty[K::Void], {object});
  }
  if (take("__builtin_cfcpp_within_lifetime")) {
    since(26, t.loc, "lifetime query");
    need("(");
    auto p = decay(expression(2));
    if (!p->type || !p->type->ptr())
      diagnostic(t.loc, "within_lifetime requires a pointer operand",
                 "E.lifetime.type");
    Args args{p};
    if (take(",")) {
      auto type = type_id();
      if (type->ref())
        diagnostic(t.loc, "lifetime query cannot form a pointer to a reference",
                   "E.lifetime.type");
      // [meta.const.eval] Require a well-formed static_cast. Lower only
      // its type, since a failing constant conversion yields false.
      auto target = ty.ptr(ty.qualify(type, true, true));
      args.push_back(convert(p, target, Conversion::StaticCast));
    }
    need(")");
    return ctx.make(N::StartLifetime, t.loc, ty[K::Bool], std::move(args),
                    "within");
  }
  if (take("__builtin_cfcpp_construct_at"))
    return allocation(t.loc, true);
  if (take("__builtin_cfcpp_allocate"))
    return storage_operation(t.loc, false);
  if (take("__builtin_cfcpp_deallocate"))
    return storage_operation(t.loc, true);
  if (take("__is_pointer_interconvertible_with_class"))
    return member_relationship(t.loc, false, true);
  if (take("__is_corresponding_member"))
    return member_relationship(t.loc, true, true);
  if (take("__builtin_cfcpp_interconvertible"))
    return member_relationship(t.loc, false);
  if (take("__builtin_cfcpp_corresponding"))
    return member_relationship(t.loc, true);
  if (take("__builtin_cfcpp_offsetof") || take("__builtin_offsetof"))
    return parse_offsetof(t.loc);
  if (take("__builtin_addressof")) {
    need("(");
    auto object = expression(2);
    need(")");
    return address(object, t.loc);
  }
  if (is("__builtin_cfcpp_varargs") ||
      (windows_va_start(t.text, ctx.opt.target) && is("(", 1)))
    return variable_arguments(t.loc);
  if (is("__builtin_cfcpp_atomic") || sync_builtin(t.text) ||
      padding_builtin(t.text))
    return atomic_expression(t.loc);
  if (take("__builtin_cfcpp_breakpoint")) {
    need("(");
    need(")");
    return ctx.make(N::Breakpoint, t.loc, ty[K::Void]);
  }
  if (take("__builtin_cfcpp_setjmp") || take("__builtin_cfcpp_longjmp")) {
    bool save = t.is("__builtin_cfcpp_setjmp");
    auto buffer = lookup_type("std::__cf_jump_state");
    if (!buffer)
      diagnostic(t.loc, "expected a jmp_buf declared by <csetjmp>",
                 "E.jump.buffer");
    need("(");
    auto env = decay(expression(2));
    if (!env->type || env->type != ty.ptr(buffer))
      diagnostic(t.loc, "expected a writable jmp_buf", "E.jump.buffer");
    Args args{env};
    if (!save) {
      need(",");
      args.push_back(convert(expression(2), ty[K::Int]));
    }
    need(")");
    return ctx.make(N::NonlocalJump, t.loc, ty[save ? K::Int : K::Void],
                    std::move(args));
  }
  if (take("__builtin_ia32_rdtsc") || take("__builtin_ia32_rdtscp") ||
      take("__builtin_readcyclecounter")) {
    if (ctx.opt.target.arch != Target::X64)
      diagnostic(t.loc, "timestamp counter requires an x86-64 target",
                 "E.builtin.timestamp");
    need("(");
    Args args;
    if (t.is("__builtin_ia32_rdtscp"))
      args.push_back(convert(expression(2), ty.ptr(ty[K::UInt])));
    need(")");
    return ctx.make(N::X86Timestamp, t.loc, ty[K::ULLong], std::move(args));
  }
  if (take("__builtin_cfcpp_x86_cpuid")) {
    if (ctx.opt.target.arch != Target::X64)
      diagnostic(t.loc, "CPUID requires an x86-64 target", "E.builtin.cpuid");
    need("(");
    auto output = convert(expression(2), ty.ptr(ty[K::Int]));
    need(",");
    auto leaf = convert(expression(2), ty[K::Int]);
    need(",");
    auto subleaf = convert(expression(2), ty[K::Int]);
    need(")");
    return ctx.make(N::X86Cpuid, t.loc, ty[K::Void], {output, leaf, subleaf});
  }
  if (take("__builtin_cfcpp_fenv_get")) {
    need("(");
    need(")");
    return ctx.make(N::Fenv, t.loc, ty[K::ULLong]);
  }
  if (take("__builtin_cfcpp_fenv_set")) {
    need("(");
    auto image = convert(expression(2), ty[K::ULLong]);
    need(")");
    return ctx.make(N::Fenv, t.loc, ty[K::Void], {image});
  }
  if (auto op = bit_builtin(t.text)) {
    using B = BitBuiltin;
    auto parameter = ty[op->width == B::LongLong ? K::LLong
                        : op->width == B::Long   ? K::Long
                                                 : K::Int];
    auto bits = ty.unsigned_of(parameter);
    bool signed_input =
        op->operation == B::First || op->operation == B::Redundant;
    pop();
    need("(");
    auto x = convert(expression(2), signed_input ? parameter : bits);
    need(")");
    auto count = [&](string operation) {
      auto value = ctx.make(N::Unary, t.loc, bits, {convert(x, bits)},
                            std::move(operation));
      return convert(value, ty[K::Int]);
    };
    switch (op->operation) {
    case B::Leading:
      return count("clz.nonzero");
    case B::Trailing:
      return count("ctz.nonzero");
    case B::Population:
      return count("popcount");
    case B::Parity:
      return binary("&", count("popcount"), literal(t.loc, 1), t.loc);
    case B::First: {
      // Our total ctz operation returns the width on zero. Map just
      // that result to zero without evaluating the argument twice.
      auto position = binary("+", count("ctz"), literal(t.loc, 1), t.loc);
      return binary("%", position, literal(t.loc, 8 * bits->size() + 1), t.loc);
    }
    case B::Redundant:
      return binary("-", count("clz.sign"), literal(t.loc, 1), t.loc);
    }
  }
  if (take("__builtin_cfcpp_clz") || take("__builtin_cfcpp_ctz") ||
      take("__builtin_cfcpp_popcount")) {
    need("(");
    auto x = decay(expression(2));
    need(")");
    if (!x->type || !x->type->integral() ||
        !ir::unsigned_integer(x->type->ir_type()))
      diagnostic(t.loc, "bit count requires an unsigned integer operand",
                 "E.bit.count");
    auto type = x->type->plain;
    return ctx.make(N::Unary, t.loc, type, {convert(x, type)},
                    t.text.substr(string_view("__builtin_cfcpp_").size()));
  }
  if (take("__builtin_cfcpp_sqrt")) {
    need("(");
    auto x = decay(expression(2));
    need(")");
    if (!x->type || !x->type->real())
      diagnostic(t.loc, "square root requires a floating operand",
                 "E.sqrt.type");
    auto type = x->type->plain;
    return ctx.make(N::Unary, t.loc, type, {convert(x, type)}, "sqrt");
  }
  if (take("__builtin_cfcpp_bit_cast") || take("__builtin_bit_cast"))
    return parse_bit_cast(t.loc);
  if (is("__builtin_cfcpp_trait") || (is("(", 1) && type_predicate(t.text)))
    return trait();
  if (take("__builtin_cfcpp_constexpr_error")) {
    need("(");
    auto message =
        convert(expression(2), ty.ptr(ty.qualify(ty[K::Char], true)));
    need(")");
    return ctx.make(N::Trap, t.loc, ty[K::Void], {message},
                    "constant-diagnostic");
  }
  if (take("__builtin_cfcpp_string_data")) {
    need("(");
    auto data = decay(expression(2));
    if (!data->type->ptr() || data->type->elem->incomplete() ||
        data->type->elem->k == K::Fn || data->type->elem->k == K::Void)
      diagnostic(t.loc, "expected a pointer to a complete character type",
                 "E.string.data");
    need(",");
    auto count = convert(expression(2), ty.size_type());
    need(")");
    return ctx.make(N::StringData, t.loc, data->type, {data, count});
  }
  if (take("__builtin_cfcpp_precondition")) {
    need("(");
    auto cond = boolean(expression());
    need(")");
    return ctx.make(N::Trap, t.loc, ty[K::Void], {cond}, "precondition");
  }
  if (take("__builtin_frame_address")) {
    need("(");
    auto level = expression(2);
    need(")");
    if (!level->type || !level->type->integral())
      diagnostic(t.loc, "frame level must be an integer constant",
                 "E.builtin.frame");
    auto depth = try_constant(ctx, level);
    if (!depth || !depth->address.empty() || depth->bits != 0)
      diagnostic(t.loc,
                 "only the current frame (constant level zero) is supported",
                 "E.builtin.frame");
    return ctx.make(N::FrameAddress, t.loc, ty.ptr(ty[K::Void]));
  }
  if (ctx.opt.ms_extensions && ctx.opt.target.windows_x64() &&
      take("__assume")) {
    need("(");
    auto condition = expression();
    need(")");
    // Keep the argument for constant evaluation. At run time it is an
    // optimizer hint, including __assume(0) for an unreachable path.
    bool unreachable = condition->kind == N::Literal &&
                       condition->type->integral() && !condition->bits;
    return ctx.make(N::Cast, t.loc, ty[K::Void], {boolean(condition)},
                    unreachable ? "ms-unreachable" : "ms-assume");
  }
  if (take("__builtin_is_constant_evaluated")) {
    need("(");
    need(")");
    return ctx.make(N::IsConstant, t.loc, ty[K::Bool]);
  }
  if (take("__builtin_trap") || take("__builtin_unreachable")) {
    need("(");
    need(")");
    return ctx.make(N::Trap, t.loc, ty[K::Void]);
  }
  Qualifier qualifier;
  auto named_expression = [&](const string &name, const MemberId &component) {
    auto first = pos;
    auto bind = [&]() -> Expr {
      // A qualified-id that uses the implicit object must keep the
      // qualifier's base subobject, even if lookup found a method in a
      // more distant base. Use the same route as this->Base::member.
      if (self && owner && qualifier.type && qualifier.type->object() &&
          owner->offset_to(qualifier.type->record, false) >= 0) {
        auto id = unqualified(name);
        auto from = member_owner(qualifier.type->record, id, t.loc);
        if (from) {
          auto key = from->name + "::" + id;
          if (from->field(id) || id == "operator=" ||
              ((is("(") || is(")") || is("<")) &&
               (ctx.overloads.contains(key) || ctx.generic.contains(key))))
            return member(id_expression(self, t.loc), name, t.loc, true, true,
                          component.conversion, qualifier.type);
        }
      }
      return named(name, t.loc,
                   qualifier.type && qualifier.type->object()
                       ? qualifier.type->record
                       : nullptr);
    };
    auto use = bind();
    if (component.template_keyword && pos == first)
      diagnostic(t.loc, "expected a template-id", "E.template");
    return use;
  };
  if (type_start() &&
      (is("::", 1) || is("::") || is("<", 1) || (is("...", 1) && is("[", 2)) ||
       (is("decltype") && followed_by_scope()))) {
    auto start = pos;
    MemberId named_component;
    auto name = qualified_id(true, nullptr, &named_component, &qualifier);
    if (lookup(name) || !candidates(name).empty() ||
        (self && unqualified(name) == "operator="))
      return named_expression(name, named_component);
    // A dependent qualifier can name a base specialization. Route its
    // non-static data members through the ordinary implicit object and
    // unevaluated-operand checks before considering a functional cast.
    if (name.contains("::")) {
      auto scope = qualifier.type ? qualifier.type
                                  : lookup_type(scope_of(name), false, nullptr,
                                                LookupKind::TypeOnly);
      if (scope && scope->object()) {
        auto id = unqualified(name);
        auto parent = member_owner(scope->record, id, t.loc);
        if (parent && parent->field(id))
          return named_expression(name, named_component);
      }
    }
    // A class template-id at the head of a qualified-id does not say
    // whether its last component is a type. Before a static member
    // template's first instantiation there is no ordinary overload yet.
    for (auto &path : paths(name)) {
      auto it = ctx.generic.find(path);
      if (it == ctx.generic.end())
        continue;
      if (std::ranges::any_of(it->second, [](auto decl) {
            return !decl->record && !decl->alias && !decl->guide &&
                   !decl->constructor && !decl->is_concept &&
                   !decl->hidden_friend();
          }))
        return named_expression(name, named_component);
      break;
    }
    pos = start;
  }
  if (type_start()) {
    auto begin = pos;
    Spec spec;
    auto type = specifiers(spec, SpecifierUse::Operand);
    CastTarget cast(fixed_type_tokens(begin, pos));
    if (type->k == K::Auto) {
      // [dcl.type.auto.deduct] Both forms deduce from one expression.
      // Braces affect constructor selection after deduction.
      since(23, t.loc, "auto in a functional cast");
      if (!t.is("auto") || type != ty[K::Auto])
        diagnostic(t.loc, "expected plain auto in a functional cast",
                   "E.type.auto");
      Expr braces = nullptr;
      Args args;
      if (is("{")) {
        braces = braced();
        args = braces->children;
      } else {
        need("(");
        args = list(")");
      }
      if (args.size() != 1 || !args[0]->type || args[0]->type->k == K::Void)
        diagnostic(t.loc, "auto conversion requires one typed expression",
                   "E.type.auto");
      type = deduce(type, args[0], t.loc);
      require_destructor(type, t.loc);
      if (!type->object())
        return convert(args[0], type, Conversion::Explicit);
      if (braces) {
        auto init = direct_list(type, braces);
        if (!init->lvalue && !init->xvalue)
          return init;
        args[0] = init;
      }
      return construct(type, std::move(args), t.loc);
    }
    if (type->k == K::Deduced) {
      bool list_init = is("{");
      Expr init;
      if (list_init)
        init = braced();
      else {
        need("(");
        init = ctx.make(N::Init, t.loc, nullptr, list(")"), "direct");
      }
      type = deduce_class(type, init, t.loc);
      require_destructor(type, t.loc);
      return initialize(type, init, list_init);
    }
    require_destructor(type, t.loc);
    if (is("{"))
      return cast.mark(functional_conversion(type, t.loc, {}, braced()));
    if (take("("))
      return cast.mark(functional_conversion(type, t.loc, list(")"), nullptr));
    error("expected a functional cast or braced initialization");
  }
  if (!t.id() && !is("::"))
    error("expected an expression");
  MemberId component;
  auto name = qualified_id(true, nullptr, &component, &qualifier);
  return named_expression(name, component);
}
// [expr.type.conv] Delay choosing the initialization rule until both the
// target and the number of arguments after pack expansion are known.
Expr Parser::functional_conversion(Ty type, const Loc &loc, Args args,
                                   Expr braces) {
  if (type->k == K::Void) {
    if (braces ? braces->children.empty() : args.empty())
      return ctx.literal(loc, ty[K::Void], 0);
    if (!braces && args.size() == 1 &&
        !(args.front()->kind == N::Init && !args.front()->type))
      return convert(args.front(), ty[K::Void], Conversion::Explicit);
    diagnostic(loc, "invalid initializer in conversion to void",
               "E.type.conversion");
  }
  if (braces)
    return direct_list(type, braces);
  if (type->array())
    diagnostic(loc, "parenthesized type conversion to an array",
               "E.type.array");
  if (type->object())
    return construct(type, std::move(args), loc);
  if (args.empty()) {
    if (type->ref())
      diagnostic(loc, "a reference requires an initializer", "E.type.reference");
    return ctx.literal(loc, type, type->zero_bits());
  }
  if (args.size() != 1)
    diagnostic(loc, "expected a single expression");
  return convert(args.front(), type, Conversion::Explicit);
}

Expr Parser::postfix(Expr e) {
  for (;;) {
    auto t = peek();
    if (take("(")) {
      if (t.expanded_pack && e->kind == N::Function)
        e->type_dependence = TypeDependence::Dependent;
      e = call(e, list(")"), t.loc);
    } else if (take("[")) {
      Args indices;
      if (ctx.opt.dialect.year >= 23)
        indices = list("]");
      else {
        indices.push_back(is("{") ? braced() : expression());
        need("]");
      }
      if (e->type && e->type->object()) {
        auto op = member(e, "operator[]", t.loc, false, false);
        e = call(op, std::move(indices), t.loc);
      } else {
        if (indices.size() != 1 || !indices.front()->type)
          diagnostic(t.loc, "built-in subscripting requires one expression",
                     "E.subscript.arity");
        e = deref(binary("+", e, indices.front(), t.loc), t.loc);
        e->text = "[]";
      }
    } else if (take(".") || take("->")) {
      if (is("[:") || (is("template") && is("[:", 1))) {
        e = splice_expression(e, t.is("->"));
        continue;
      }
      if (take("~")) {
        e = explicit_destructor(e, t.is("->"), t.loc);
        continue;
      }
      MemberId selected;
      selected.template_keyword = take("template");
      if (t.is("->"))
        e = deref(arrow_pointer(e, t.loc), t.loc);
      auto object = e->type && e->type->object() ? e->type->record : nullptr;
      if (object)
        complete_class(e->type, t.loc);
      Qualifier qualifier;
      auto id = qualified_id(true, object, &selected, &qualifier);
      if (selected.destructor)
        e = explicit_destructor(e, false, t.loc, &selected);
      else {
        auto start = pos;
        e = member(e, id, t.loc, false, true, selected.conversion,
                   qualifier.type);
        // [temp.names] After 'template', '<' cannot start a comparison.
        // A non-template member is a substitution failure in a requirement.
        if (selected.template_keyword && start == pos)
          diagnostic(t.loc, "expected a member template-id", "E.template");
      }
    } else if (take("++") || take("--"))
      e = unary(t.text, e, t.loc, true);
    else
      break;
  }
  return e;
}
} // namespace cf::front
