#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
const vector<string> *Parser::pack(const string &name) const {
  for (auto s = scopes.rbegin(); s != scopes.rend(); ++s)
    if (auto p = s->packs.find(name); p != s->packs.end())
      return &p->second.names;
  return nullptr;
}
string Parser::pack_index(const string &name, Loc loc) {
  since(26, loc, "pack indexing");
  need("...");
  need("[");
  Expr index = expression(2);
  need("]");
  bool unscoped_enum =
      index->type && index->type->k == K::Enum && !index->type->scoped;
  if (!index->type || (!index->type->integral() && !unscoped_enum))
    diagnostic(loc, "pack index must be integral or unscoped enumeration",
               "E.template.pack.index");
  if (unscoped_enum)
    index = convert(index, ty.size_type(), Conversion::Implicit);
  auto n = constant(ctx, index);
  auto &elements = *pack(name);
  if (n >= elements.size())
    diagnostic(loc, "index outside parameter pack '" + name + "'",
               "E.template.pack.index");
  return elements[n];
}
namespace {
bool fold_operator(const Token &t) {
  static const std::unordered_set<string> ops = {
      "+",   "-",  "*",  "/",  "%",  "^",  "&",  "|",  "=",  "<",  ">",
      "<<",  ">>", "+=", "-=", "*=", "/=", "%=", "^=", "&=", "|=", "<<=",
      ">>=", "==", "!=", "<=", ">=", "&&", "||", ",",  ".*", "->*"};
  return ops.contains(t.text);
}
bool opening(const Token &t) {
  return t.is("(") || t.is("[") || t.is("{") || t.is("[:");
}
bool closing(const Token &t) {
  return t.is(")") || t.is("]") || t.is("}") || t.is(":]");
}
} // namespace

// Specializations have a distinct type/variable binding for each element.
// Expand each pattern in a private token stream before parsing the body so
// ordinary overload resolution still applies to each expanded argument.
void Parser::expand_packs() {
  auto arity = [&](const Tokens &pattern) -> int {
    int n = -1;
    for (auto &t : pattern)
      if (t.id()) {
        auto p = pack(t.text);
        if (!p)
          continue;
        if (n >= 0 && int(p->size()) != n)
          diagnostic(t.loc, "parameter packs have unequal lengths",
                     "E.template.pack");
        n = int(p->size());
      }
    return n;
  };
  auto instantiate = [&](Tokens &result, const Tokens &pattern, int index) {
    for (auto t : pattern) {
      if (t.id())
        if (auto p = pack(t.text))
          t.text = p->at(index);
      result.push_back(std::move(t));
    }
  };
  auto replace = [&](size_t from, size_t to, const Tokens &result) {
    if (tokens.size() + result.size() > 2000000)
      error("pack expansion token limit exceeded");
    tokens.erase(tokens.begin() + from, tokens.begin() + to);
    tokens.insert(tokens.begin() + from, result.begin(), result.end());
  };
  for (size_t i = std::max<size_t>(1, pos); i + 1 < tokens.size(); ++i) {
    if (!tokens[i].is("...") || tokens[i - 1].is("sizeof") ||
        tokens[i + 1].is("["))
      continue;
    auto dots = tokens[i];
    Token left{Kind::Punct, "(", dots.loc}, right{Kind::Punct, ")", dots.loc};
    auto before = tokens[i - 1], after = tokens[i + 1];
    bool unary_left = before.is("(") && fold_operator(after);
    bool unary_right = after.is(")") && fold_operator(before);
    bool binary = fold_operator(before) && fold_operator(after) &&
                  before.text == after.text;
    // A template-id can end immediately before an ellipsis, as in
    // Box<Wrap<T>...>. Its '>' is a delimiter, not a fold operator.
    if (before.is(">") || before.is(">>")) {
      int angles = 0;
      for (auto j = i; j > 0;) {
        auto &t = tokens[--j];
        if (t.is(">") || t.is(">>"))
          angles += t.is(">") ? 1 : 2;
        else if (t.is("<") && --angles == 0) {
          if (j && tokens[j - 1].id())
            unary_right = binary = false;
          break;
        } else if (t.is(";") || t.is("(") || t.is("{"))
          break;
      }
    }
    // f(T&&...) declares an unnamed parameter pack. In (v && ...)
    // the same punctuation makes a fold over a value pack. Preserve
    // that distinction even if no elements were supplied.
    if (unary_right && (before.is("&&") || before.is("&") || before.is("*"))) {
      size_t type_end = i - 1;
      while (type_end && (tokens[type_end - 1].is("const") ||
                          tokens[type_end - 1].is("volatile") ||
                          tokens[type_end - 1].is("*")))
        --type_end;
      if (type_end && tokens[type_end - 1].id())
        for (auto s = scopes.rbegin(); s != scopes.rend(); ++s)
          if (auto p = s->packs.find(tokens[type_end - 1].text);
              p != s->packs.end()) {
            unary_right = !p->second.type;
            break;
          }
    }
    if (unary_left || unary_right || binary) {
      size_t first = i, last = i + 1;
      int nested = 0;
      while (first) {
        auto &t = tokens[--first];
        if (opening(t) && !nested)
          break;
        nested += int(closing(t)) - int(opening(t));
      }
      nested = 0;
      while (last < tokens.size()) {
        auto &t = tokens[last];
        if (closing(t) && !nested)
          break;
        nested += int(opening(t)) - int(closing(t));
        ++last;
      }
      if (last == tokens.size() || !tokens[first].is("(") ||
          !tokens[last].is(")"))
        continue;
      auto op = unary_left ? after : before;
      Tokens lhs, rhs;
      if (!unary_left)
        lhs.assign(tokens.begin() + first + 1, tokens.begin() + i - 1);
      if (!unary_right)
        rhs.assign(tokens.begin() + i + 2, tokens.begin() + last);
      int a = arity(lhs), b = arity(rhs);
      if (a < 0 && b < 0)
        continue;
      if (a >= 0 && b >= 0)
        diagnostic(dots.loc, "both operands of fold contain packs",
                   "E.template.fold");
      auto &pattern = a >= 0 ? lhs : rhs;
      auto &initial = a >= 0 ? rhs : lhs;
      int n = std::max(a, b);
      int terms = n + int(binary);
      if (terms > 512)
        diagnostic(dots.loc, "fold expression nesting limit exceeded",
                   "E.template.fold");
      Tokens result;
      if (!terms) {
        if (op.is("&&") || op.is("||"))
          result.push_back(
              {Kind::Id, op.is("&&") ? "true" : "false", dots.loc});
        else if (op.is(",")) {
          result = lex("static_cast<void>(0)", dots.loc.file, ctx.opt.dialect);
          std::erase_if(result,
                        [](auto &t) { return t.kind == Kind::Newline; });
          for (auto &t : result)
            t.loc = dots.loc;
        } else
          diagnostic(dots.loc,
                     "empty unary fold has no identity for '" + op.text + "'",
                     "E.template.fold");
      } else {
        bool fold_left = b >= 0;
        if (fold_left)
          result.insert(result.end(), terms - 1, left);
        for (int k = 0; k < terms; ++k) {
          if (k)
            result.push_back(op);
          if (!fold_left && k + 1 < terms)
            result.push_back(left);
          if (binary && (fold_left ? k == 0 : k == terms - 1))
            result.insert(result.end(), initial.begin(), initial.end());
          else
            instantiate(result, pattern, k - (binary && fold_left));
          if (fold_left && k)
            result.push_back(right);
        }
        if (!fold_left)
          result.insert(result.end(), terms - 1, right);
      }
      replace(first + 1, last, result);
      i = first;
      continue;
    }
    // A list expansion may include nested calls and template-ids.
    size_t start = i, end = i + 1;
    int nested = 0;
    while (start) {
      auto &t = tokens[start - 1];
      if (!nested &&
          (opening(t) || t.is("<") || t.is(",") || t.is(";") || t.is("=") ||
           t.is(":") || t.is("using") || t.is("friend")))
        break;
      if (closing(t) || t.is(">"))
        ++nested;
      else if (t.is(">>"))
        nested += 2;
      else if (opening(t) || t.is("<"))
        --nested;
      --start;
    }
    Tokens pattern(tokens.begin() + start, tokens.begin() + i);
    int n = arity(pattern);
    if (n < 0)
      continue;
    // [temp.variadic] A friend expansion repeats its type specifier.
    // Preserve the introducer once for the entire comma-separated list.
    bool friends = start && tokens[start - 1].is("friend") &&
                   (after.is(";") || after.is(","));
    if (friends)
      since(26, dots.loc, "friend type pack expansion");
    if (after.id()) {
      auto &names = scopes.back().packs[after.text].names;
      names.clear();
      for (int k = 0; k < n; ++k)
        names.push_back("__cf_elements_" + after.text + "_" + to_string(k));
      pattern.push_back(after);
      ++end;
    }
    Tokens result;
    if (size_t(n) * pattern.size() > 1000000)
      diagnostic(dots.loc, "pack expansion size limit exceeded");
    // [temp.variadic] Each element yields a separate alignment
    // specifier. Expanding an empty pack removes the whole specifier.
    if (start >= 2 && tokens[start - 2].is("alignas") &&
        tokens[start - 1].is("(") && after.is(")")) {
      for (int k = 0; k < n; ++k) {
        result.push_back(tokens[start - 2]);
        result.push_back(tokens[start - 1]);
        instantiate(result, pattern, k);
        result.push_back(after);
      }
      replace(start - 2, end + 1, result);
      i = start - 2 + result.size();
      if (i)
        --i;
      continue;
    }
    for (int k = 0; k < n; ++k) {
      if (k)
        result.push_back({Kind::Punct, ",", dots.loc});
      instantiate(result, pattern, k);
    }
    if (!n) {
      // [temp.variadic] Substitution of an empty list preserves the
      // syntactic interpretation. In T x(args...) the empty parentheses
      // still introduce an initializer. In T f(Types...) they do not.
      if (start && tokens[start - 1].is("(") && after.is(")")) {
        bool type_pack = false;
        for (auto s = scopes.rbegin(); s != scopes.rend(); ++s)
          if (auto p = s->packs.find(tokens[start].text); p != s->packs.end()) {
            type_pack = p->second.type;
            break;
          }
        auto saved = pos;
        pos = start;
        if (before.is("}") || (!type_pack && !type_start()))
          tokens[start - 1].pack_initializer = true;
        pos = saved;
      }
      if (start && tokens[start - 1].is(","))
        --start;
      else if (end < tokens.size() && tokens[end].is(","))
        ++end;
      // Remove the introducer when the only element expands to nothing.
      else if (friends ||
               (start && ((tokens[start - 1].is(":") && after.is("{")) ||
                          (tokens[start - 1].is("using") && after.is(";")))))
        --start;
    }
    replace(start, end, result);
    i = start + result.size();
    if (i)
      i--;
  }
}
} // namespace cf::front
