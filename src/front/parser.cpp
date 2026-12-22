#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
Parser::Parser(Context &c, Tokens ts)
    : ctx(c), ty(c.types), tokens(std::move(ts)) {
  if (!tokens.empty()) {
    eof.loc = tokens.back().loc;
    eof.loc.column += tokens.back().text.size();
  }
  eof.text = "<eof>";
  push();
}
[[noreturn]] void Parser::diagnostic(const Loc &l, string msg,
                                     string code) const {
  fail(l, std::move(msg), std::move(code));
}
[[noreturn]] void Parser::error(string message) const {
  diagnostic(peek().loc, std::move(message) + " before '" + peek().text + "'",
             "E.parse");
}
void Parser::since(int year, Loc loc, string feature) const {
  if (ctx.opt.dialect.year < year)
    diagnostic(loc, feature + " requires C++" + to_string(year), "E.version");
}
Token Parser::pop() {
  if (done())
    error("unexpected end of input");
  return tokens[pos++];
}
bool Parser::take(string_view s) {
  if (!is(s) || done())
    return false;
  ++pos;
  return true;
}
Token Parser::need(string_view s) {
  if (!is(s))
    error("expected '" + string(s) + "'");
  return pop();
}
Token Parser::identifier() {
  static const std::unordered_set<string> keywords = {"alignas",
                                                      "alignof",
                                                      "asm",
                                                      "auto",
                                                      "bool",
                                                      "break",
                                                      "case",
                                                      "catch",
                                                      "char",
                                                      "char8_t",
                                                      "char16_t",
                                                      "char32_t",
                                                      "class",
                                                      "concept",
                                                      "const",
                                                      "consteval",
                                                      "constexpr",
                                                      "constinit",
                                                      "const_cast",
                                                      "continue",
                                                      "co_await",
                                                      "co_return",
                                                      "co_yield",
                                                      "decltype",
                                                      "default",
                                                      "delete",
                                                      "do",
                                                      "double",
                                                      "dynamic_cast",
                                                      "else",
                                                      "enum",
                                                      "explicit",
                                                      "export",
                                                      "extern",
                                                      "false",
                                                      "float",
                                                      "for",
                                                      "friend",
                                                      "goto",
                                                      "if",
                                                      "inline",
                                                      "int",
                                                      "long",
                                                      "mutable",
                                                      "namespace",
                                                      "new",
                                                      "noexcept",
                                                      "nullptr",
                                                      "operator",
                                                      "private",
                                                      "protected",
                                                      "public",
                                                      "register",
                                                      "reinterpret_cast",
                                                      "requires",
                                                      "return",
                                                      "short",
                                                      "signed",
                                                      "sizeof",
                                                      "static",
                                                      "static_assert",
                                                      "static_cast",
                                                      "struct",
                                                      "switch",
                                                      "template",
                                                      "this",
                                                      "thread_local",
                                                      "throw",
                                                      "true",
                                                      "try",
                                                      "typedef",
                                                      "typeid",
                                                      "typename",
                                                      "union",
                                                      "unsigned",
                                                      "using",
                                                      "virtual",
                                                      "void",
                                                      "volatile",
                                                      "wchar_t",
                                                      "while"};
  if (!peek().id() || keywords.contains(peek().text))
    error("expected an identifier");
  return pop();
}
Tokens Parser::group(string_view open, string_view close, bool edges) {
  size_t start = pos;
  need(open);
  int nested = 1;
  while (nested) {
    if (done())
      error("expected '" + string(close) + "'");
    if (is(open))
      ++nested;
    else if (is(close))
      --nested;
    ++pos;
  }
  return Tokens(tokens.begin() + start + !edges, tokens.begin() + pos - !edges);
}
void Parser::attributes() {
  while (is("[") && is("[", 1)) {
    auto all = group("[", "]");
    if (all.size() < 2 || !all.front().is("[") || !all.back().is("]"))
      error("malformed attribute list");
    for (auto &t : all)
      if (t.is("assume"))
        since(23, t.loc, "[[assume]]");
  }
}
void Parser::skip_statement() {
  Depth guard(*this);
  if (is("{")) {
    group("{", "}");
    return;
  }
  if (take("try")) {
    group("{", "}");
    do {
      need("catch");
      group("(", ")");
      group("{", "}");
    } while (is("catch"));
    return;
  }
  if (take("if")) {
    take("constexpr");
    if (is("("))
      group("(", ")");
    else {
      take("!");
      need("consteval");
    }
    skip_statement();
    if (take("else"))
      skip_statement();
    return;
  }
  if (take("for") || take("while") || take("switch")) {
    group("(", ")");
    skip_statement();
    return;
  }
  while (!take(";")) {
    if (is("{"))
      group("{", "}");
    else if (is("("))
      group("(", ")");
    else
      pop();
  }
}
string Parser::scope_name() const { return owner ? owner->name : ns; }
string Parser::qualify(string_view name) const {
  if (name.starts_with("::"))
    return string(name.substr(2));
  auto s = scope_name();
  // qualified_id has already canonicalized a type in a nested-name-specifier.
  // An out-of-class member definition keeps that type's enclosing namespace.
  if (s.empty() || (name.contains("::") && ctx.names.contains(scope_of(name))))
    return string(name);
  return s + "::" + string(name);
}
vector<string> Parser::paths(const string &name) const {
  vector<string> result;
  auto append = [&](string path) {
    // Class-qualified lookup can find static data, nested types and
    // member templates in a base even without an object expression.
    if (path.contains("::")) {
      auto it = ctx.names.find(scope_of(path));
      if (it != ctx.names.end() && it->second->object()) {
        auto r = it->second->record;
        if (!r->bases.empty()) {
          auto id = unqualified(path);
          if (auto found = member_owner(r, id, peek().loc);
              found && found != r) {
            path = found->name + "::" + id;
          }
        }
      }
    }
    result.push_back(std::move(path));
    if (ctx.inline_namespaces.empty())
      return;
    // [namespace.def] The implicit using-directive of an inline namespace
    // survives leaving the namespace body and applies to qualified lookup.
    size_t first = result.size() - 1;
    for (size_t i = first; i < result.size(); ++i) {
      auto it = ctx.inline_namespaces.find(scope_of(result[i]));
      if (it == ctx.inline_namespaces.end())
        continue;
      auto id = unqualified(result[i]);
      for (auto &child : it->second)
        result.push_back(child + "::" + id);
    }
  };
  if (name.starts_with("::")) {
    append(name.substr(2));
    return result;
  }
  if (!name.contains("::"))
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
      if (auto found = it->using_functions.find(name);
          found != it->using_functions.end()) {
        for (auto &path : found->second)
          append(path);
        break;
      }
  string base = friend_class ? friend_class->name : scope_name();
  while (!base.empty()) {
    append(base + "::" + name);
    base = scope_of(base);
  }
  append(name);
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
    for (auto &s : it->using_ns)
      append(s + "::" + name);
  return result;
}
string Parser::operator_id() {
  need("operator");
  if (peek().kind == Kind::String) {
    auto token = pop();
    auto literal = decode(token, ctx.opt.dialect);
    if (!literal.prefix.empty() || !literal.units.empty())
      diagnostic(token.loc, "literal operator requires an empty string",
                 "E.literal.operator");
    auto suffix = literal.suffix.empty() ? identifier().text : literal.suffix;
    return "operator\"\"" + suffix;
  }
  if (take("[")) {
    need("]");
    return "operator[]";
  }
  if (take("(")) {
    need(")");
    return "operator()";
  }
  if (is("new") || is("delete")) {
    string name = "operator " + pop().text;
    if (take("[")) {
      need("]");
      name += "[]";
    }
    return name;
  }
  if (peek().kind == Kind::Punct)
    return "operator" + pop().text;
  if (type_start())
    return "operator " + type_id()->name;
  error("expected an operator");
}
bool Parser::follows_template_scope() const {
  int depth = 0, parens = 0;
  for (size_t i = 0; pos + i < tokens.size(); ++i) {
    if (is("(", i) || is("{", i) || is("[", i))
      ++parens;
    if (is(")", i) || is("}", i) || is("]", i))
      --parens;
    if (parens < 0)
      return false;
    if (parens > 0)
      continue;
    if (is("<", i))
      ++depth;
    else if (is(">", i))
      --depth;
    else if (is(">>", i))
      depth -= 2;
    if (depth <= 0)
      return depth == 0 && is("::", i + 1);
    if (is(";", i))
      return false;
  }
  return false;
}
string Parser::qualified_id(bool ops) {
  string name = take("::") ? "::" : "";
  for (;;) {
    if (ops && is("operator"))
      return name + operator_id();
    if (ops && take("~"))
      name += "~";
    auto part = identifier();
    name += part.text;
    if (pack(name) && is("...") && is("[", 1))
      name = pack_index(name, part.loc);
    if (is("<") && follows_template_scope()) {
      auto type = template_type(name, part.loc);
      name = type->plain->name;
    }
    if ((is("::") && is("*", 1)) || !take("::"))
      break;
    if (auto type = lookup_type(name))
      name = type->plain->name;
    if (ctx.namespace_alias.contains(name))
      name = ctx.namespace_alias.at(name);
    name += "::";
    take("template");
  }
  return name;
}
Ty Parser::lookup_type(const string &name) const {
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
    if (auto t = it->names.find(name); t != it->names.end())
      return t->second;
    if (it->vars.contains(name) || it->block_functions.contains(name) ||
        it->using_functions.contains(name))
      return nullptr;
  }
  if (owner && (unqualified(owner->name) == name ||
                unqualified(owner->name).starts_with(name + "<")))
    return owner->type;
  for (auto &p : paths(name))
    if (ctx.names.contains(p))
      return ctx.names.at(p);
  return nullptr;
}
Variable *Parser::lookup(const string &name) const {
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
    if (auto v = it->vars.find(name); v != it->vars.end())
      return v->second;
    if (it->block_functions.contains(name) ||
        it->using_functions.contains(name))
      return nullptr;
  }
  if (owner)
    if (auto *v = owner->field(name))
      return v;
  for (auto &p : paths(name))
    if (ctx.globals.contains(p))
      return ctx.globals.at(p);
  return nullptr;
}
Overloads Parser::candidates(const string &name) const {
  for (auto &p : paths(name))
    if (auto set = visible_functions(p); !set.empty())
      return set;
  return {};
}
void Parser::declare(Variable *v) {
  if (v->name.empty())
    return;
  auto &table =
      v->storage == Storage::Global ? ctx.globals : scopes.back().vars;
  if (auto it = table.find(v->name); it != table.end()) {
    if (v->storage == Storage::Global && it->second->type == v->type &&
        (it->second->external || v->external)) {
      if (v->external)
        return;
    } else
      diagnostic(v->loc, "redefinition of '" + v->name + "'",
                 "E.decl.redefinition");
  }
  table[v->name] = v;
}
void Parser::alias(string name, Ty t, Loc loc) {
  auto &table = fn ? scopes.back().names : ctx.names;
  if (!fn)
    name = qualify(name);
  if (table.contains(name) && table.at(name) != t)
    diagnostic(loc, "conflicting type alias '" + name + "'");
  table[name] = t;
  if (owner && !fn)
    ctx.type_access[name] = {owner, member_access};
}
bool Parser::type_start() const {
  if (is("__builtin_cfcpp_type"))
    return true;
  if (is("const") || is("volatile") || is("signed") || is("unsigned") ||
      is("decltype") || is("typename") || is("class") || is("struct") ||
      is("enum") || is("union"))
    return true;
  size_t i = 0;
  string name;
  if (is("::")) {
    name = "::";
    ++i;
  }
  if (!peek(i).id())
    return false;
  name += peek(i++).text;
  while (is("::", i) && peek(i + 1).id()) {
    if (ctx.namespace_alias.contains(name))
      name = ctx.namespace_alias.at(name);
    if (auto type = lookup_type(name))
      name = type->plain->name;
    name += "::" + peek(i + 1).text;
    i += 2;
  }
  if (lookup_type(name))
    return true;
  if (concept_name(name)) {
    if (is("<", i)) {
      int nesting = 0;
      do {
        if (is("<", i))
          ++nesting;
        if (is(">", i) || is(">>", i))
          nesting -= is(">>", i) ? 2 : 1;
        ++i;
      } while (nesting > 0 && pos + i < tokens.size());
    }
    return is("auto", i) || is("decltype", i);
  }
  // A variable or a constant template parameter can hide a class
  // template from an enclosing scope.
  if (lookup(name))
    return false;
  if (auto items = pack(name); items && is("...", i) && is("[", i + 1))
    return items->empty() || lookup_type(items->front());
  for (auto &path : paths(name))
    if (ctx.generic.contains(path))
      for (auto t : ctx.generic.at(path))
        if (t->record || (t->alias && is("<", i)))
          return true;
  return false;
}
bool Parser::decl_start() const {
  if (is("static") || is("extern") || is("constexpr") || is("constinit") ||
      is("inline") || is("typedef") || is("alignas") || is("thread_local"))
    return true;
  if (!type_start())
    return false;
  // A simple type specifier followed immediately by a braced initializer
  // is a functional conversion, even at the start of a statement.
  size_t i = is("::") ? 1 : 0;
  bool template_scope = false;
  while (peek(i).id()) {
    ++i;
    if (is("<", i)) {
      int nesting = 1, group = 0;
      while (++i + pos < tokens.size()) {
        if (is("(", i) || is("[", i) || is("{", i))
          ++group;
        else if (is(")", i) || is("]", i) || is("}", i))
          --group;
        else if (!group) {
          if (is("<", i))
            ++nesting;
          if (is(">", i))
            --nesting;
          if (is(">>", i))
            nesting -= 2;
          if (nesting <= 0) {
            ++i;
            break;
          }
        }
      }
    }
    if (!is("::", i))
      break;
    template_scope |= i && (is(">", i - 1) || is(">>", i - 1));
    ++i;
    if (is("template", i))
      ++i;
  }
  if (is("{", i) || (is("(", i) && is(")", i + 1)))
    return false;
  if (is("(", i) && !is("decltype") && !is("alignas")) {
    // [stmt.ambig] A parenthesized declarator takes precedence only if
    // the complete statement can be a declaration. For example, T(x);
    // declares x while T(x).swap(y); begins with a conversion.
    size_t close = i;
    int depth = 0;
    for (; close + pos < tokens.size(); ++close) {
      if (is("(", close))
        ++depth;
      else if (is(")", close) && --depth == 0)
        break;
    }
    if (is(".", close + 1) || is("->", close + 1))
      return false;
    if (!is("*", i + 1) && !is("&", i + 1) && !is("&&", i + 1) &&
        !starts_member_pointer(i + 1) && !(peek(i + 1).id() && close == i + 2))
      return false;
  }
  if (template_scope && is("(", i)) {
    // The leading class template is a type, but its final qualified name
    // can denote a static function. Resolve just the nested name.
    Parser probe(ctx, Tokens(tokens.begin() + pos, tokens.begin() + pos + i));
    probe.scopes = scopes;
    probe.owner = owner;
    probe.ns = ns;
    probe.template_depth = template_depth;
    auto member = probe.qualified_id(true);
    if (!probe.lookup_type(member) &&
        (!probe.candidates(member).empty() || ctx.generic.contains(member) ||
         probe.lookup(member)))
      return false;
  }
  return true;
}
} // namespace cf::front
