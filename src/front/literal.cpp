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
  Overloads cooked;
  for (auto f : set)
    if (f->params.size() == 1 && f->params[0]->type->k == kind)
      cooked.push_back(f);
  if (!cooked.empty()) {
    argument.text += floating ? "L" : "ULL";
    Args values{number(argument)};
    auto f = resolve(cooked, values, nullptr, token.loc, name);
    if (f->literal_max && values.front()->bits > *f->literal_max)
      diagnostic(token.loc,
                 "integer literal exceeds the range of suffix '" + suffix + "'",
                 "E.literal.range");
    return invoke(f, std::move(values), nullptr, token.loc);
  }

  Overloads raw;
  for (auto f : set)
    if (f->params.size() == 1 && f->params[0]->type->ptr() &&
        f->params[0]->type->elem->k == K::Char)
      raw.push_back(f);
  vector<Tokens> digits;
  Overloads templates;
  for (auto &path : function_paths(name)) {
    if (!ctx.generic.contains(path))
      continue;
    if (!raw.empty())
      diagnostic(token.loc,
                 "both a raw literal operator and a literal operator template "
                 "were found",
                 "E.literal.ambiguous");
    if (digits.empty())
      for (auto c : argument.text) {
        auto ch = c == '\'' ? string("'\\''") : string("'") + c + "'";
        digits.push_back({{Kind::Character, ch, token.loc}});
      }
    auto operators = specialize(path, digits, {}, token.loc);
    templates.insert(templates.end(), operators.begin(), operators.end());
  }
  if (!digits.empty()) {
    auto f = resolve(templates, {}, nullptr, token.loc, name);
    return invoke(f, {}, nullptr, token.loc);
  }
  if (!raw.empty()) {
    Quoted text;
    text.bytes = argument.text;
    Args values{ctx.string_node(token, text)};
    auto f = resolve(raw, values, nullptr, token.loc, name);
    return invoke(f, std::move(values), nullptr, token.loc);
  }
  diagnostic(token.loc,
             "no numeric literal operator for suffix '" + suffix + "'",
             "E.literal.suffix");
}
} // namespace cf::front
