#include "front/constraints.hpp"
#include "front/diagnostic.hpp"
#include "front/function_pattern.hpp"
#include "front/parser.hpp"
#include "front/precedence.hpp"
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
  auto &elements = *pack(name);
  return elements[require_input(
      checked_pack_index(ctx, index, elements.size(), loc, this))];
}

// [expr.prim.pack.index], [dcl.type.pack.index] Check type, constant and
// function parameter packs together. Preserve substitution failure in
// a deduction context.
Result<size_t> Parser::checked_pack_index(Context &ctx, Expr index,
                                          size_t count, const Loc &loc,
                                          const Parser *access) {
  // Typed template substitution can reach this check without reparsing
  // the original pack-index-expression or pack-index-specifier.
  if (ctx.opt.dialect.year < 26)
    return failure("pack indexing requires C++26", "E.version", loc);
  // [expr.const.const] Form the implicit conversion before evaluation. A
  // class index may select a conversion function with access depending on
  // the enclosing declaration, including inside a compound requirement.
  if (!index->type)
    return failure("pack index must have a type", "E.template.pack.index", loc);
  try {
    Parser conversion(ctx, {});
    if (access) {
      conversion.owner = access->access_owner();
      conversion.fn = access->access_function();
      conversion.unrelated_access = access->ignores_access();
      conversion.template_depth = access->template_depth;
    }
    index = conversion.convert(index, ctx.types.size_type(),
                               Conversion::ConvertedConstant);
  } catch (const Error &e) {
    if (!invalid_signature(e))
      throw;
    return failure(
        "pack index must be a converted constant expression of type size_t",
        "E.template.pack.index", loc);
  }
  auto value = try_constant(ctx, index);
  if (!value || !value->address.empty())
    return failure("pack index must be a constant expression",
                   "E.template.pack.index", loc);
  if (value->bits >= count)
    return failure("index outside parameter pack", "E.template.pack.index",
                   loc);
  return size_t(value->bits);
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

// Scan the enclosing list backwards, skipping balanced subexpressions.
// As in split_argument_views, relational and shift operators inside a
// group cannot open or close an enclosing template-id.
const Token *previous_ungrouped(std::span<const Token> tokens, size_t &pos) {
  int groups = 0;
  while (pos) {
    auto &t = tokens[--pos];
    if (closing(t))
      ++groups;
    else if (opening(t) && groups)
      --groups;
    else if (!groups)
      return &t;
  }
  return nullptr;
}

// During class replay, keep the original pack mapping of a trailing
// requires-clause until constraint satisfaction. A requires-expression
// inside a body, initializer or parameter list still expands here.
bool trailing_constraint(std::span<const Token> tokens, size_t pos) {
  if (tokens[pos + 1].is("{"))
    return false;
  int groups = 0;
  bool parameters = false;
  while (pos) {
    auto &t = tokens[--pos];
    if (!groups && (t.is(";") || t.is("}") || t.is("{")))
      break;
    if (closing(t))
      ++groups;
    else if (opening(t)) {
      if (!groups)
        return false;
      --groups;
      parameters |= !groups && t.is("(");
    } else if (!groups &&
               (t.is("return") || t.is("requires") ||
                (t.is("=") && (!pos || !tokens[pos - 1].is("operator")))))
      return false;
  }
  return parameters;
}

// Expansion and constraint normalization must assign each ellipsis to
// the same pattern, including inside a template-id or another fold.
struct FoldSyntax {
  bool unary_left, unary_right, binary;
};

FoldSyntax fold_syntax(std::span<const Token> tokens, size_t i) {
  auto &before = tokens[i - 1];
  auto &after = tokens[i + 1];
  bool unary_left = before.is("(") && fold_operator(after);
  bool unary_right = after.is(")") && fold_operator(before);
  bool binary = fold_operator(before) && fold_operator(after) &&
                before.text == after.text;
  // A template-id can end immediately before an ellipsis, as in
  // Box<Wrap<T>...>. Its '>' is a delimiter, not a fold operator.
  if (before.is(">") || before.is(">>")) {
    int angles = 0;
    auto j = i;
    while (auto *t = previous_ungrouped(tokens, j)) {
      if (t->is(">") || t->is(">>"))
        angles += t->is(">") ? 1 : 2;
      else if (t->is("<") && --angles == 0) {
        if (template_opener(tokens.first(j)))
          unary_right = binary = false;
        break;
      } else if (t->is(";") || opening(*t))
        break;
    }
  }
  return {unary_left, unary_right, binary};
}

std::pair<size_t, size_t> fold_group(std::span<const Token> tokens, size_t i) {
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
  return {first, last};
}

size_t list_pattern(std::span<const Token> tokens, size_t i) {
  int angles = 0;
  while (auto *t = previous_ungrouped(tokens, i)) {
    if (opening(*t) ||
        (!angles && (t->is("<") || t->is(",") || t->is(";") || t->is("=") ||
                     t->is(":") || t->is("using") || t->is("friend"))))
      return i + 1;
    if (t->is(">") || t->is(">>"))
      angles += t->is(">") ? 1 : 2;
    else if (t->is("<"))
      --angles;
  }
  return 0;
}

// [temp.dep] Save the syntactic list that owns the ellipsis before
// erasing it. Earlier arguments can contain nested calls and type-ids.
void mark_expansion(Tokens &tokens, size_t first) {
  int angles = 0;
  while (auto *t = previous_ungrouped(tokens, first)) {
    if (opening(*t)) {
      tokens[first].expanded_pack = true;
      return;
    }
    if (t->is(";") || t->is(":"))
      return;
    if (t->is(">") || t->is(">>"))
      angles += t->is(">") ? 1 : 2;
    if (t->is("<") && template_opener(std::span(tokens).first(first))) {
      if (!angles) {
        tokens[first].expanded_pack = true;
        return;
      }
      --angles;
    }
  }
}
} // namespace

// sizeof... and pack indexing consume the named pack. References in the
// subscript can still participate in a surrounding expansion.
bool pack_query(std::span<const Token> pattern, size_t i) {
  return (i >= 3 && pattern[i - 3].is("sizeof") && pattern[i - 2].is("...") &&
          pattern[i - 1].is("(")) ||
         (i + 2 < pattern.size() && pattern[i + 1].is("...") &&
          pattern[i + 2].is("["));
}

// [temp.variadic] A pack used by an inner ellipsis is not an
// unexpanded occurrence in this operand. Mask occurrences, not names:
// the same pack may also occur directly in the outer fold.
vector<size_t>
ConstraintForm::unexpanded_packs(const Template &def,
                                 std::span<const Token> operand) {
  vector<bool> bound(operand.size());
  for (size_t i = 1; i < operand.size(); ++i) {
    if (!operand[i].is("...") || operand[i - 1].is("sizeof") ||
        (i + 1 < operand.size() && operand[i + 1].is("[")))
      continue;
    if (i + 1 < operand.size()) {
      auto syntax = fold_syntax(operand, i);
      if (syntax.unary_left || syntax.unary_right || syntax.binary) {
        auto [first, last] = fold_group(operand, i);
        if (last < operand.size() && operand[first].is("(") &&
            operand[last].is(")")) {
          for (auto j = first; j <= last; ++j)
            bound[j] = true;
          i = last;
          continue;
        }
      }
    }
    for (auto j = list_pattern(operand, i); j < i; ++j)
      bound[j] = true;
  }
  vector<size_t> result;
  for (size_t k = 0; k < def.params.size(); ++k) {
    auto &p = def.params[k];
    if (!p.pack)
      continue;
    for (size_t i = 0; i < operand.size(); ++i)
      if (!bound[i] && operand[i].text == p.name && !pack_query(operand, i) &&
          (!i || !(operand[i - 1].is("::") || operand[i - 1].is(".") ||
                   operand[i - 1].is("->")))) {
        result.push_back(k);
        break;
      }
  }
  return result;
}

// Specializations have a distinct type/variable binding for each element.
// Expand each pattern in a private token stream before parsing the body so
// ordinary overload resolution still applies to each expanded argument.
void Parser::expand_packs(unsigned depth, const Template *pending) {
  auto unexpanded = [&](const Tokens &pattern, size_t i) {
    return pattern[i].id() && !pack_query(pattern, i) ? pack(pattern[i].text)
                                                      : nullptr;
  };
  auto arity = [&](const Tokens &pattern) -> int {
    // During deduction of a member template, an expansion that also
    // contains a member pack must wait for its elements. A class pack
    // alone can already determine the arity of a parameter list.
    if (pending && !ConstraintForm::unexpanded_packs(*pending, pattern).empty())
      return -1;
    int n = -1;
    for (size_t i = 0; i < pattern.size(); ++i)
      if (auto p = unexpanded(pattern, i)) {
        if (n >= 0 && int(p->size()) != n)
          diagnostic(pattern[i].loc, "parameter packs have unequal lengths",
                     "E.template.pack");
        n = int(p->size());
      }
    return n;
  };
  auto instantiate = [&](Tokens &result, const Tokens &pattern, int index) {
    for (size_t i = 0; i < pattern.size(); ++i) {
      auto &token = result.emplace_back(pattern[i]);
      if (auto p = unexpanded(pattern, i))
        token.text = p->at(index);
    }
  };
  auto replace = [&](size_t from, size_t to, const Tokens &result) {
    if (tokens.size() + result.size() > 2000000)
      error("pack expansion token limit exceeded");
    tokens.erase(tokens.begin() + from, tokens.begin() + to);
    tokens.insert(tokens.begin() + from, result.begin(), result.end());
  };
  for (size_t i = std::max<size_t>(1, pos); i + 1 < tokens.size(); ++i) {
    // A member template can expand a class pack and a member pack
    // together. Let template_decl capture it before inspecting its body.
    // record_body resumes this scan at the next member.
    if (expanding_class_packs && tokens[i].is("template") &&
        tokens[i + 1].is("<") &&
        (i == pos || tokens[i - 1].is("{") || tokens[i - 1].is("}") ||
         tokens[i - 1].is(";") || tokens[i - 1].is(":")))
      return;
    if (expanding_class_packs && tokens[i].is("requires") &&
        trailing_constraint(tokens, i)) {
      auto saved = pos;
      pos = i;
      requires_clause();
      i = pos - 1;
      pos = saved;
      continue;
    }
    if (!tokens[i].is("...") || tokens[i - 1].is("sizeof") ||
        tokens[i + 1].is("["))
      continue;
    auto dots = tokens[i];
    Token left{Kind::Punct, "(", dots.loc}, right{Kind::Punct, ")", dots.loc};
    auto before = tokens[i - 1], after = tokens[i + 1];
    auto [unary_left, unary_right, binary] = fold_syntax(tokens, i);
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
      auto [first, last] = fold_group(tokens, i);
      if (last == tokens.size() || !tokens[first].is("(") ||
          !tokens[last].is(")"))
        continue;
      auto op = unary_left ? after : before;
      Tokens lhs, rhs;
      if (!unary_left)
        lhs.assign(tokens.begin() + first + 1, tokens.begin() + i - 1);
      if (!unary_right)
        rhs.assign(tokens.begin() + i + 2, tokens.begin() + last);
      // The left-to-right scan has already expanded the left operand.
      // Expand nested lists and folds on the right before attributing
      // unexpanded names to the outer ellipsis ([temp.variadic]).
      if (std::ranges::any_of(rhs, [](auto &t) { return t.is("..."); })) {
        if (depth >= 64)
          diagnostic(dots.loc, "pack expansion nesting limit exceeded",
                     "E.template.pack");
        Parser inner(ctx, std::move(rhs));
        inner.scopes = scopes;
        inner.ns = ns;
        inner.owner = owner;
        inner.fn = fn;
        inner.self = self;
        inner.expand_packs(depth + 1, pending);
        rhs = std::move(inner.tokens);
      }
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
      tokens[first].expanded_pack = true;
      replace(first + 1, last, result);
      i = first;
      continue;
    }
    // A list expansion may include nested calls and template-ids.
    size_t start = list_pattern(tokens, i), end = i + 1;
    Tokens pattern(tokens.begin() + start, tokens.begin() + i);
    int n = arity(pattern);
    if (n < 0)
      continue;
    mark_expansion(tokens, start);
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
