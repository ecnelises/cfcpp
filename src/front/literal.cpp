#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
string literal_name(const string &suffix) { return "operator\"\"" + suffix; }
} // namespace

Expr Parser::user_literal(const Token &token, const string &suffix, Args args) {
  auto name = literal_name(suffix);
  auto set = candidates(name);
  if (set.empty())
    diagnostic(token.loc, "no literal operator for suffix '" + suffix + "'",
               "E.literal.suffix");
  auto f = resolve(set, args, nullptr, token.loc, name);
  return invoke(f, std::move(args), nullptr, token.loc);
}

Expr Parser::numeric_literal(const Token &token, size_t offset, bool floating) {
  auto suffix = token.text.substr(offset);
  auto name = literal_name(suffix);
  auto set = candidates(name);
  auto argument = token;
  argument.text.resize(offset);
  // [lex.ext] A cooked operator of the exact prescribed type takes priority.
  K kind = floating ? K::LongDouble : K::ULLong;
  for (auto f : set) {
    if (f->params.size() != 1 || f->params[0]->type->k != kind)
      continue;
    argument.text += floating ? "L" : "ULL";
    return invoke(f, {number(argument)}, nullptr, token.loc);
  }

  Function *raw = nullptr;
  for (auto f : set)
    if (f->params.size() == 1 && f->params[0]->type->ptr() &&
        f->params[0]->type->elem->k == K::Char)
      raw = f;
  for (auto &path : paths(name)) {
    if (!ctx.generic.contains(path))
      continue;
    if (raw)
      diagnostic(token.loc,
                 "both a raw literal operator and a literal operator template "
                 "were found",
                 "E.literal.ambiguous");
    vector<Tokens> digits;
    for (auto c : argument.text) {
      auto ch = c == '\'' ? string("'\\''") : string("'") + c + "'";
      digits.push_back({{Kind::Character, ch, token.loc}});
    }
    auto operators = specialize(path, digits, {}, token.loc);
    auto f = resolve(operators, {}, nullptr, token.loc, path);
    return invoke(f, {}, nullptr, token.loc);
  }
  if (raw) {
    Quoted text;
    text.bytes = argument.text;
    return invoke(raw, {ctx.string_node(token, text)}, nullptr, token.loc);
  }
  diagnostic(token.loc,
             "no numeric literal operator for suffix '" + suffix + "'",
             "E.literal.suffix");
}
} // namespace cf::front
