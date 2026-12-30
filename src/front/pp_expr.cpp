#include "front/pp.hpp"
#include "ir/ir.hpp"
#include <algorithm>

namespace cf::front {
namespace {
struct Number {
  uint64_t bits = 0;
  bool u = false;
};
struct Expression {
  const Tokens &ts;
  const CompileRequest &options;
  const Loc &where;
  size_t p = 0;
  int depth = 0;
  string word() const { return p == ts.size() ? "" : alternative(ts[p].text); }
  bool take(string_view s) {
    if (word() != s)
      return false;
    ++p;
    return true;
  }
  [[noreturn]] void error(string msg) const {
    fail(p < ts.size() ? ts[p].loc : where, std::move(msg),
         "E.cpp.conditional");
  }
  Number unary(bool active) {
    if (++depth > 512)
      error("preprocessor expression too deep");
    struct Pop {
      int &d;
      ~Pop() { --d; }
    } pop{depth};
    if (take("(")) {
      auto n = parse(1, active);
      if (!take(")"))
        error("missing ')' in preprocessor expression");
      return n;
    }
    if (take("!"))
      return {!unary(active).bits};
    if (take("+"))
      return unary(active);
    if (take("~")) {
      auto v = unary(active);
      v.bits = ~v.bits;
      return v;
    }
    if (take("-")) {
      auto v = unary(active);
      if (active && !v.u && v.bits == (1ull << 63))
        error("overflow in preprocessor expression");
      v.bits = 0 - v.bits;
      return v;
    }
    if (p >= ts.size())
      error("expected preprocessor expression");
    auto &t = ts[p++];
    if (t.id())
      return {t.is("true")};
    if (t.kind == Kind::Character) {
      auto q = character_literal(t, options.dialect, options.target);
      if (!q.suffix.empty())
        error("invalid character constant");
      return {q.bits, q.unsign};
    }
    if (t.kind != Kind::Number)
      error("expected integer constant");
    auto n = integer_literal(t, options.dialect, options.ms_extensions);
    return {n.value, n.unsign || (!n.width && n.value > INT64_MAX)};
  }
  Number parse(int min, bool active) {
    if (++depth > 512)
      error("preprocessor expression too deep");
    struct Pop {
      int &d;
      ~Pop() { --d; }
    } pop{depth};
    auto a = unary(active);
    struct Info {
      int priority;
      ir::Op op;
    };
    static const std::unordered_map<string, Info> ops = {
        {"||", {2, ir::Nop}},   {"&&", {3, ir::Nop}},   {"|", {4, ir::BitOr}},
        {"^", {5, ir::BitXor}}, {"&", {6, ir::BitAnd}}, {"==", {7, ir::Eq}},
        {"!=", {7, ir::Ne}},    {"<", {8, ir::Lt}},     {">", {8, ir::Gt}},
        {"<=", {8, ir::Le}},    {">=", {8, ir::Ge}},    {"<<", {9, ir::Shl}},
        {">>", {9, ir::Shr}},   {"+", {10, ir::Add}},   {"-", {10, ir::Sub}},
        {"*", {11, ir::Mul}},   {"/", {11, ir::Div}},   {"%", {11, ir::Mod}}};
    for (;;) {
      auto token = word();
      auto it = ops.find(token);
      if (it == ops.end() || it->second.priority < min)
        break;
      auto [prec, op] = it->second;
      ++p;
      bool rhs =
          active && !(token == "&&" && !a.bits) && !(token == "||" && a.bits);
      auto b = parse(prec + 1, rhs);
      if (token == "&&") {
        a = {a.bits && b.bits};
        continue;
      }
      if (token == "||") {
        a = {a.bits || b.bits};
        continue;
      }
      bool u = a.u || (b.u && op != ir::Shl && op != ir::Shr);
      auto n = ir::evaluate(op, u ? ir::U64 : ir::I64, ir::U64, a.bits, b.bits,
                            true);
      if (active && !n)
        error("invalid arithmetic in preprocessor expression");
      a = {n.value_or(0), u && !ir::comparison(op)};
    }
    if (min == 1 && take("?")) {
      auto yes = parse(1, active && a.bits);
      if (!take(":"))
        error("expected ':' in conditional");
      auto no = parse(1, active && !a.bits);
      a = {a.bits ? yes.bits : no.bits, yes.u || no.u};
    }
    return a;
  }
};
} // namespace
uint64_t pp_expression(const Tokens &tokens, const CompileRequest &options,
                       const Loc &loc, bool limit) {
  Expression expr{tokens, options, loc};
  auto v = expr.parse(1, true);
  if (expr.p != tokens.size())
    expr.error("trailing tokens in preprocessor expression");
  if (limit && !v.u && int64_t(v.bits) < 0)
    expr.error("negative #embed limit");
  return v.bits;
}
} // namespace cf::front
