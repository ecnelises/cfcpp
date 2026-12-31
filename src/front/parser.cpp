#include "front/parser.hpp"
#include "front/precedence.hpp"
#include "front/reflection.hpp"
#include "front/type_intrinsic.hpp"
#include <algorithm>

namespace cf::front {
Parser::Parser(Context &c, Tokens ts)
    : ctx(c), ty(c.types), tokens(std::move(ts)) {
  if (!tokens.empty()) {
    eof.loc = tokens.back().loc;
    auto column = eof.loc.column + tokens.back().text.size();
    if (!std::in_range<int>(column))
      diagnostic(eof.loc, "column number overflow");
    eof.loc.column = int(column);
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
  if (!peek().id() || keyword(peek().text) ||
      (ctx.opt.dialect.year >= 26 && is("contract_assert")))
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
size_t gnu_packed(std::span<const Token> ts) {
  auto start = ts.size();
  while (ts.size() >= 4 &&
         (ts[0].is("__attribute__") || ts[0].is("__attribute")) &&
         ts[1].is("(") && ts[2].is("(") &&
         (ts[3].is("packed") || ts[3].is("__packed__"))) {
    if (ts.size() < 6 || !ts[4].is(")") || !ts[5].is(")"))
      fail(ts[3].loc,
           "expected a standalone packed attribute with no arguments",
           "E.attribute.packed");
    ts = ts.subspan(6);
  }
  return start - ts.size();
}

void DeclarationAttributes::check_formats(const Function &fn) const {
  // The implicit object counts as parameter 1 in a GNU format attribute.
  // Static and explicit-object members use the written parameter list.
  uint64_t start = fn.implicit_object() ? 2 : 1;
  for (auto &format : formats) {
    if (format.index < start || format.index - start >= fn.params.size())
      fail(format.loc, "format index does not name a parameter",
           "E.attribute.format");
    auto t = fn.params[format.index - start]->type;
    if (!t->ptr() || t->elem->k != K::Char)
      fail(format.loc, "format parameter must be a pointer to char",
           "E.attribute.format");
    if (format.first &&
        (!fn.variadic || format.first != start + fn.params.size()))
      fail(format.loc, "format arguments must start at the ellipsis",
           "E.attribute.format");
  }
}

void DeclarationAttributes::check(DeclTarget target) const {
  if (!formats.empty() && target != DeclTarget::Function)
    fail(formats.front().loc, "format requires a function",
         "E.attribute.format");
  if (select_any && target != DeclTarget::Global)
    fail(select_any, "selectany requires a global data declaration",
         "E.windows.declspec");
  if (no_inline && target != DeclTarget::Function)
    fail(no_inline, "noinline requires a function", "E.windows.declspec");
  if (allocator && target != DeclTarget::Function)
    fail(allocator, "allocator requires a function", "E.windows.declspec");
  if (no_alias && target != DeclTarget::Function)
    fail(no_alias, "noalias requires a function", "E.windows.declspec");
  if (restrict_result && target != DeclTarget::Function)
    fail(restrict_result, "restrict requires a function", "E.windows.declspec");
  if (no_return && target != DeclTarget::Function)
    fail(no_return, "noreturn requires a function", "E.attribute.noreturn");
  if (packed && target != DeclTarget::Field && target != DeclTarget::Record)
    fail(packed, "packed requires a class definition or data member",
         "E.attribute.packed");
  if (no_unique_address && target != DeclTarget::Field)
    fail(no_unique_address,
         "no_unique_address requires a non-static data member other than a "
         "bit-field",
         "E.attribute.no_unique_address");
  if (indeterminate && target != DeclTarget::Automatic)
    fail(indeterminate,
         "indeterminate requires an automatic variable or a function parameter",
         "E.attribute.indeterminate");
}

// Process one attribute-list at a time, including in a saved template.
void DeclarationAttributes::add(const Token &name, const Token &after,
                                int year) {
  auto &at = name.is("noreturn")        ? no_return
             : name.is("indeterminate") ? indeterminate
                                        : no_unique_address;
  if (at && year == 20)
    fail(name.loc, "repeated " + name.text + " in an attribute list",
         "E.attribute." + name.text);
  if (after.is("(") || after.is("..."))
    fail(name.loc, name.text + " accepts no arguments or pack expansion",
         "E.attribute." + name.text);
  at = name.loc;
}

void Parser::attributes(DeclarationAttributes *declaration,
                        StatementAttributes *statement, Function *target) {
  // A GNU format attribute may follow a function signature. Keep that
  // syntax distinct from standard attributes on the function type.
  auto formats = declaration;
  if (target)
    declaration = nullptr;
  auto format = [&](const Token &attr) {
    need("(");
    auto family = identifier();
    string_view name = family.text;
    if (name.size() > 4 && name.starts_with("__") && name.ends_with("__"))
      name = name.substr(2, name.size() - 4);
    bool plain = name == "strfmon";
    if (name.starts_with("gnu_"))
      name.remove_prefix(4);
    else if (name.starts_with("ms_") && ctx.opt.target.windows_x64())
      name.remove_prefix(3);
    if (!plain && name != "printf" && name != "scanf" && name != "strftime")
      diagnostic(family.loc,
                 "unsupported format archetype '" + family.text + "'",
                 "E.attribute.format");
    auto number = [&] {
      need(",");
      auto arg = expression(2);
      if (!arg->type || !arg->type->integral())
        diagnostic(attr.loc, "format index requires an integer constant",
                   "E.attribute.format");
      return constant(ctx, arg);
    };
    auto index = number();
    auto first = number();
    need(")");
    if (name == "strftime" && first)
      diagnostic(attr.loc, "strftime format requires a zero argument index",
                 "E.attribute.format");
    formats->formats.push_back({attr.loc, index, first});
  };
  bool likely = false;
  for (;;) {
    if (formats && (is("__attribute__") || is("__attribute")) && is("(", 1) &&
        is("(", 2) && (is("noinline", 3) || is("__noinline__", 3)) &&
        is(")", 4) && is(")", 5)) {
      formats->no_inline = peek(3).loc;
      pos += 6;
      continue;
    }
    if (formats && (is("__attribute__") || is("__attribute")) && is("(", 1) &&
        is("(", 2) && (is("format", 3) || is("__format__", 3))) {
      pos += 3;
      format(pop());
      need(")");
      need(")");
      continue;
    }
    if (declaration && (is("__attribute__") || is("__attribute")))
      if (auto count = gnu_packed(std::span(tokens).subspan(pos))) {
        declaration->packed = peek().loc;
        pos += count;
        continue;
      }
    if (!is("[") || !is("[", 1))
      break;
    pos += 2;
    // N4861 limits repetitions within one list. Conflicting likelihood
    // hints are invalid across the entire sequence in every edition.
    bool seen_fallthrough = false, seen_likelihood = false;
    DeclarationAttributes list;
    string scope;
    if (take("using")) {
      scope = identifier().text;
      need(":");
    }
    for (bool first = true; !is("]"); first = false) {
      if (!first)
        need(",");
      if (is(",") || is("]"))
        continue;
      auto attr = pop();
      if (attr.is("=")) {
        since(26, attr.loc, "annotation");
        if (!scope.empty())
          diagnostic(attr.loc, "annotation in a scoped attribute list",
                     "E.annotation");
        read_annotation();
        if (!is(",") && !is("]"))
          error("expected ',' or ']' after annotation");
        continue;
      }
      auto prefix = scope;
      if (take("::")) {
        prefix = attr.text;
        attr = pop();
      }
      if (formats && (prefix == "gnu" || prefix == "clang") &&
          (attr.is("noinline") || attr.is("__noinline__")) && !is("(")) {
        formats->no_inline = attr.loc;
        continue;
      }
      if (formats && prefix == "gnu" &&
          (attr.is("format") || attr.is("__format__"))) {
        format(attr);
        continue;
      }
      if (declaration && prefix == "gnu" &&
          (attr.is("packed") || attr.is("__packed__"))) {
        if (is("("))
          diagnostic(attr.loc, "packed takes no arguments",
                     "E.attribute.packed");
        declaration->packed = attr.loc;
      } else if (prefix.empty() && attr.is("assume")) {
        since(23, attr.loc, "[[assume]]");
        if (!statement || !take("(") || is(")"))
          diagnostic(attr.loc,
                     "assume requires a condition on a null statement",
                     "E.attribute.assume");
        // [dcl.attr.assume] This is a conditional-expression. Name lookup,
        // odr-use and contextual conversion still apply, but no code runs.
        auto condition = expression(3);
        if (is("?"))
          condition = conditional_tail(condition, pop().loc);
        if (!take(")") || is("..."))
          diagnostic(attr.loc, "expected a conditional-expression in assume",
                     "E.attribute.assume");
        boolean(condition);
        statement->assume = attr.loc;
        continue;
      }
      if (prefix.empty() && attr.is("fallthrough")) {
        if (!statement || !switches || is("(") || is("..."))
          diagnostic(attr.loc,
                     "fallthrough requires a null statement in a switch and no "
                     "arguments",
                     "E.attribute.fallthrough");
        if (seen_fallthrough && ctx.opt.dialect.year == 20)
          diagnostic(attr.loc, "repeated fallthrough in an attribute list",
                     "E.attribute.fallthrough");
        seen_fallthrough = true;
        statement->fallthrough = attr.loc;
        continue;
      }
      if (prefix.empty() && (attr.is("likely") || attr.is("unlikely"))) {
        if (!statement || is("(") || is("..."))
          diagnostic(
              attr.loc,
              "likelihood requires a statement or label and no arguments",
              "E.attribute.likelihood");
        if (statement->likelihood && likely != attr.is("likely"))
          diagnostic(attr.loc, "conflicting likelihood attributes",
                     "E.attribute.likelihood");
        if (seen_likelihood && ctx.opt.dialect.year == 20)
          diagnostic(attr.loc, "repeated likelihood in an attribute list",
                     "E.attribute.likelihood");
        seen_likelihood = true;
        likely = attr.is("likely");
        statement->likelihood = attr.loc;
        continue;
      }
      if (prefix.empty() &&
          (attr.is("no_unique_address") || attr.is("noreturn"))) {
        list.add(attr, peek(), ctx.opt.dialect.year);
        if (!declaration)
          diagnostic(attr.loc, attr.text + " cannot apply here",
                     "E.attribute." + attr.text);
        auto &at = attr.is("noreturn") ? declaration->no_return
                                       : declaration->no_unique_address;
        if (!at)
          at = attr.loc;
        continue;
      }
      if (prefix.empty() && attr.is("indeterminate")) {
        since(26, attr.loc, "[[indeterminate]]");
        if (!declaration)
          diagnostic(attr.loc,
                     "indeterminate requires an automatic variable or a "
                     "function parameter",
                     "E.attribute.indeterminate");
        list.add(attr, peek(), ctx.opt.dialect.year);
        declaration->indeterminate = attr.loc;
      }
      if (prefix == "cfcpp" && attr.is("literal_max")) {
        if (!target || target->owner || target->variadic ||
            !unqualified(target->name).starts_with("operator\"\"") ||
            target->params.size() != 1 ||
            target->params.front()->type->k != K::ULLong)
          diagnostic(attr.loc,
                     "literal_max requires an integer literal operator",
                     "E.literal.limit");
        if (target->literal_max)
          diagnostic(attr.loc, "duplicate literal_max attribute",
                     "E.literal.limit");
        need("(");
        auto value = expression(2);
        need(")");
        if (!value->type || !value->type->integral())
          diagnostic(attr.loc, "literal_max requires an integral constant",
                     "E.literal.limit");
        auto limit = constant(ctx, value);
        if (ir::sign(value->type->ir_type()) && int64_t(limit) < 0)
          diagnostic(attr.loc, "literal_max cannot be negative",
                     "E.literal.limit");
        target->literal_max = limit;
      } else if (is("("))
        group("(", ")");
      take("...");
    }
    need("]");
    need("]");
  }
}
void Parser::skip_statement() {
  Depth guard(*this);
  // Labels and attributes belong to the following statement. In a
  // discarded arm, stopping at the first semicolon of a labelled if
  // would leave its else to be parsed by the enclosing if constexpr.
  for (;;) {
    if (is("[") && is("[", 1)) {
      group("[", "]");
      continue;
    }
    if (take("case")) {
      unsigned conditional = 0;
      while (conditional || !is(":")) {
        if (is("("))
          group("(", ")");
        else if (is("["))
          group("[", "]");
        else if (is("{"))
          group("{", "}");
        else if (take("?"))
          ++conditional;
        else if (take(":"))
          --conditional;
        else if (is(";") || is("}"))
          error("expected ':' after case");
        else
          pop();
      }
      need(":");
      continue;
    }
    if (peek().id() && is(":", 1)) {
      pos += 2;
      continue;
    }
    break;
  }
  if (is("{")) {
    group("{", "}");
    return;
  }
  if (take("try")) {
    skip_ctor_initializers();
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
  if (take("do")) {
    skip_statement();
    need("while");
    group("(", ")");
    need(";");
    return;
  }
  if (is("template") && is("for", 1))
    pop();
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
static string member_path(const Context &ctx, Record *r, const string &id,
                          bool as_template) {
  auto base = unqualified(r->name);
  if (base != id && !base.starts_with(id + "<"))
    return r->name + "::" + id;
  auto it = ctx.instances.find(r->type);
  return as_template && it != ctx.instances.end() ? it->second.name : r->name;
}
vector<string> Parser::paths(const string &name, bool as_template,
                             LookupKind kind, bool fixed_bases) const {
  vector<string> result;
  auto append = [&](string path) {
    if (hidden_header_name(path))
      return;
    // Class-qualified lookup can find static data, nested types and
    // member templates in a base even without an object expression.
    if (path.contains("::")) {
      auto it = ctx.names.find(scope_of(path));
      if (it != ctx.names.end() && it->second->object()) {
        auto r = it->second->record;
        // [class.qual] In a type-only context (a qualifier or an
        // elaborated type), the injected name can denote this class
        // itself. Ordinary terminal lookup must still name a constructor.
        if (kind == LookupKind::TypeOnly || !r->bases.empty()) {
          auto id = unqualified(path);
          if (auto found = member_owner(r, id, peek().loc, as_template,
                                        fixed_bases, kind);
              found && (found != r || kind == LookupKind::TypeOnly))
            path = member_path(ctx, found, id, as_template);
        }
      }
    }
    result.push_back(std::move(path));
    if (ctx.inline_namespaces.empty() && ctx.namespace_uses.empty())
      return;
    // [namespace.def], [namespace.udir] Keep namespace directives
    // visible across extensions. A directive can lead back to a
    // namespace already searched, so visit each path only once.
    size_t first = result.size() - 1;
    for (size_t i = first; i < result.size(); ++i) {
      auto scope = scope_of(result[i]);
      auto expand = [&](const auto &table, bool directive) {
        if (auto found = table.find(scope); found != table.end()) {
          auto id = unqualified(result[i]);
          for (auto &child : found->second) {
            if (directive && ctx.modules &&
                semantic_context().hidden_directive(scope, child))
              continue;
            auto next = child + "::" + id;
            if (!hidden_header_name(next) &&
                std::find(result.begin() + first, result.end(), next) ==
                    result.end())
              result.push_back(std::move(next));
          }
        }
      };
      expand(ctx.inline_namespaces, false);
      const auto &key = result[i];
      if (!ctx.names.contains(key) && !ctx.globals.contains(key) &&
          !ctx.overloads.contains(key) && !ctx.generic.contains(key) &&
          !ctx.namespaces.contains(key) && !ctx.namespace_alias.contains(key))
        expand(ctx.namespace_uses, true);
    }
  };
  auto append_at = [&](const string &scope, const string &id) {
    append(scope + "::" + id);
    if (auto global = header_namespace(scope))
      append(global->empty() ? id : *global + "::" + id);
  };
  if (name.starts_with("::")) {
    auto prefix = module_prefix();
    if (!prefix.empty() && !name.starts_with("::__cf_module_"))
      append(prefix + name);
    auto path = name.substr(2);
    if (ctx.modules && path.starts_with("__cf_module_") &&
        ctx.namespaces.contains(scope_of(path)))
      append_at(scope_of(path), unqualified(path));
    else
      append(std::move(path));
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
  // [basic.lookup.unqual] Within a qualified member friend's
  // parameter list or conversion type, search the nominated class
  // (including its bases) before the lexical scope of the grant.
  if (friend_class && owner && owner != friend_class && !name.contains("::"))
    append(owner->name + "::" + name);
  string base = friend_class ? friend_class->name : scope_name();
  while (!base.empty()) {
    if (ctx.modules && ctx.namespaces.contains(base))
      append_at(base, name);
    else
      append(base + "::" + name);
    base = scope_of(base);
  }
  append(name);
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
    for (auto &s : it->using_ns)
      append(s + "::" + name);
  return result;
}
string Parser::operator_id(Ty *conversion) {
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
  if (take("co_await"))
    return "operator co_await";
  if (is("new") || is("delete")) {
    string name = "operator " + pop().text;
    if (take("[")) {
      need("]");
      name += "[]";
    }
    return name;
  }
  if (peek().kind == Kind::Punct && !is("::") && !is("[:"))
    return "operator" + pop().text;
  if (type_start()) {
    // A conversion-declarator is a sequence of pointer operators.
    // The following parentheses call the function.
    Spec spec;
    auto result = pointer_ops(specifiers(spec));
    if (conversion)
      *conversion = result;
    return "operator " + result->name;
  }
  error("expected an operator");
}
// Recognize a template-id or decltype-specifier in a nested-name-specifier
// before deciding whether its final component names a type or a value.
size_t Parser::following_scope(size_t first) const {
  int depth = 0, parens = 0;
  for (size_t i = first + size_t(is("decltype", first));
       pos + i < tokens.size(); ++i) {
    if (is("(", i) || is("{", i) || is("[", i) || is("[:", i))
      ++parens;
    if (is(")", i) || is("}", i) || is("]", i) || is(":]", i))
      --parens;
    if (parens < 0)
      return 0;
    if (parens > 0)
      continue;
    if (is("<", i) && (i == first || template_opener(std::span(tokens).subspan(
                                         pos + first, i - first))))
      ++depth;
    else if (is(">", i))
      --depth;
    else if (is(">>", i))
      depth -= 2;
    if (depth <= 0)
      return depth == 0 && is("::", i + 1) ? i + 1 : 0;
    if (is(";", i))
      return 0;
  }
  return 0;
}
// [basic.lookup.qual] The initial qualifier after . or -> is looked
// up in the object's class before the enclosing scopes. An injected
// class name found here can bind a base declared after the template.
// Keep the bound type so definition-time lookup cannot hide it again.
Ty Parser::bind_member_qualifier(Record *object, string &name, const Loc &loc,
                                 bool as_template) const {
  auto found =
      member_owner(object, name, loc, as_template, false, LookupKind::TypeOnly);
  if (!found)
    return nullptr;
  name = "::" + member_path(ctx, found, name, as_template);
  require_type_access(name, loc);
  return name == "::" + found->name ? found->type : nullptr;
}
// [basic.lookup.qual] Resolve each nested-name-specifier before looking
// up its next component. A using-directive may have introduced the first
// namespace under a shorter spelling than its canonical path.
Ty Parser::resolve_qualifier(string &name, const Loc &loc) const {
  if (auto type = lookup_type(name, false, &loc, LookupKind::TypeOnly)) {
    complete_class(type, loc);
    name = (type->object() || type->k == K::Enum) &&
                   !type->plain->name.starts_with("::")
               ? "::" + type->plain->name
               : type->plain->name;
    return type;
  } else if (fn || !ctx.namespace_alias.empty() ||
             !ctx.namespace_uses.empty() || !ctx.inline_namespaces.empty()) {
    if (auto target = namespace_target(name, loc); target && *target != name)
      name = "::" + *target;
  }
  return nullptr;
}
// [basic.lookup.qual] The destructor name can be found in the receiver's
// class or at the point of use. In a nested qualifier such as N::A::~B,
// look for B in N, even if A names a type declared in another scope.
bool Parser::destructor_name(Ty target, Record *receiver, const Token &id,
                             const MemberId *qualified) {
  bool arguments = is("<");
  auto matches = [&](const string &name) {
    auto type = arguments
                    ? template_type(name, id.loc, true, LookupKind::TypeOnly)
                    : lookup_type(name, false, &id.loc, LookupKind::TypeOnly);
    if (!type || type->ref() || type->plain != target)
      return false;
    if (!arguments)
      require_type_access(name, id.loc);
    return true;
  };
  if (qualified && !qualified->prefix.empty())
    return matches(qualified->prefix + id.text);
  if (receiver) {
    Record *found = nullptr;
    try {
      found = member_owner(receiver, id.text, id.loc, arguments, false,
                           LookupKind::TypeOnly);
    } catch (const Error &e) {
      if (e.code != "E.class.ambiguous")
        throw;
    }
    if (found) {
      auto path = member_path(ctx, found, id.text, arguments);
      if (!arguments && path == found->name && found->type == target)
        return true;
      if (!arguments)
        return matches("::" + path) || matches(id.text);
      if (ctx.generic.contains(path)) {
        // A member template and a lexical template can give different
        // interpretations of the same template-id. Retry only if there
        // is another declaration to bind the arguments to.
        auto alternative = [&] {
          auto local =
              lookup_type(id.text, true, &id.loc, LookupKind::TypeOnly);
          if (local && local->k == K::Deduced)
            return true;
          for (auto &other :
               ordinary_paths(id.text, &id.loc, true, LookupKind::TypeOnly))
            if (other != path && ctx.generic.contains(other))
              return true;
          return false;
        };
        auto start = pos;
        try {
          if (matches("::" + path))
            return true;
        } catch (const Error &) {
          if (!alternative())
            throw;
          pos = start;
          return matches(id.text);
        }
        if (!alternative())
          return false;
        pos = start;
      }
    }
  }
  return matches(id.text);
}
// [temp.dep.type] Substitution can turn a dependent qualifier into the
// enclosing class itself. Keep track of how the qualifier was written.
bool Parser::dependent_qualifier(size_t first, size_t last, Ty type,
                                 bool unqualified_name) const {
  if (unqualified_name && !fixed_type_tokens(first, first + 1))
    return true;
  if (!type->object())
    return false;
  auto target = type->record;
  auto enclosing = [&](const Record *record) {
    for (auto r = owner; r; r = r->enclosing)
      if (r == record)
        return true;
    return false;
  };
  if (last > first + 1)
    return !enclosing(target) && !fixed_type_tokens(first, last);
  if (!unqualified_name || !owner)
    return false;
  auto &name = tokens[first].text;
  // A class alias can refer to a template parameter, including through
  // a preceding alias in this class or one of its enclosing classes.
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
    if (it->names.contains(name))
      return false;
  auto alias = name;
  for (auto r = owner; r; r = r->enclosing) {
    auto it = ctx.declarations.member_patterns.find(r);
    if (it == ctx.declarations.member_patterns.end())
      continue;
    for (auto p = it->second.rbegin(); p != it->second.rend(); ++p) {
      if (p->variable || p->name != alias)
        continue;
      if (std::ranges::any_of(p->type, &Token::template_parameter))
        return true;
      if (p->type.size() != 1)
        return false;
      alias = p->type.front().text;
    }
  }
  // A sibling class of a class template depends on its specialization
  // and is outside the chain of current instantiations.
  if (!enclosing(target) && target->enclosing && enclosing(target->enclosing) &&
      unqualified(target->name) == name)
    for (auto r = target->enclosing; r; r = r->enclosing)
      if (r->primary_template)
        return true;
  return false;
}

string Parser::qualified_id(bool ops, Record *object, MemberId *member,
                            Qualifier *qualifier, size_t stop, string prefix,
                            IdContext use) {
  auto anchor = [](const string &s) -> string {
    return s.empty() ? "::" : (s.starts_with("::") ? s : "::" + s);
  };
  // Qualified declarators acquire their access context from the entity
  // being declared. Expressions and type names must check each written
  // qualifier before replacing an alias by its canonical type.
  bool check_qualifier = friend_class || use != IdContext::Declarator;
  string name;
  Ty context = nullptr;
  bool checking_type = use == IdContext::Type || use == IdContext::Typename;
  bool dependent_scope = false;
  const size_t start = pos;
  // Each :: starts a new component. Only the final disambiguator
  // applies to the name consumed by member().
  auto template_prefix = [&] {
    bool present = take("template");
    if (member)
      member->template_keyword = present;
  };
  if (!prefix.empty()) {
    name = prefix == "::" ? "::" : anchor(prefix) + "::";
    template_prefix();
  } else {
    name = take("::") ? "::" : "";
    if (is("template") && is("[:", 1)) {
      auto first = pos;
      auto where = peek().loc;
      ++pos;
      auto id = splice();
      auto &r = reflections(ctx).get(id, where);
      if (r.kind != Entity::Template ||
          (!r.pattern->record && !r.pattern->alias))
        diagnostic(
            where,
            "template splice does not designate a class or alias template",
            "E.splice.template");
      auto type = template_type("::" + r.name, where);
      if (type->object())
        complete_class(type, where);
      if ((is("::") && is("*", 1)) || !take("::"))
        return anchor(type->plain->name);
      context = type;
      if (checking_type)
        dependent_scope = !fixed_type_tokens(first, pos - 1);
      if (qualifier)
        qualifier->type = type;
      name = anchor(type->plain->name) + "::";
      template_prefix();
    } else if (is("[:")) {
      auto first = pos;
      auto where = peek().loc;
      auto id = splice();
      auto &r = reflections(ctx).get(id, where);
      if (r.represents_type())
        complete_class(r.type, where);
      else if (r.kind != Entity::Namespace)
        diagnostic(where, "invalid splice qualifier", "E.splice.qualifier");
      if (is("::") && is("*", 1))
        return anchor(r.name);
      name = r.name.empty() ? "::" : anchor(r.name) + "::";
      need("::");
      // The reflection resolves to a concrete class on substitution.
      // Preserve dependence of the written splice for the terminal id.
      if (checking_type && r.represents_type())
        dependent_scope = !fixed_type_tokens(first, pos - 1);
      if (r.represents_type())
        context = r.type;
      if (qualifier && r.represents_type())
        qualifier->type = r.type;
      template_prefix();
    } else if (is("decltype")) {
      auto where = peek().loc;
      auto type =
          decltype_specifier(checking_type ? &dependent_scope : nullptr);
      complete_class(type, where);
      if (!type->object() && type->k != K::Enum)
        diagnostic(where, "decltype does not name a class or enumeration",
                   "E.type.decltype");
      if (is("::") && is("*", 1))
        return anchor(type->plain->name);
      need("::");
      template_prefix();
      if (member && is("~") && ctx.opt.dialect.year >= 23)
        diagnostic(where, "decltype cannot qualify a destructor name",
                   "E.dtor.type");
      name = anchor(type->plain->name) + "::";
      context = type;
      if (qualifier)
        qualifier->type = type;
    } else if (name == "::")
      template_prefix();
  }
  for (;;) {
    if (ops && is("operator"))
      return name + operator_id(member ? &member->conversion : nullptr);
    if (member && member->template_keyword && is("~"))
      diagnostic(peek().loc, "template cannot prefix a destructor",
                 "E.template");
    if (member && is("~")) {
      if (!context || context->ref())
        diagnostic(peek().loc, "invalid destructor qualifier", "E.dtor.type");
      ++pos;
      member->destructor = context;
      return name;
    }
    if (member && !name.empty())
      member->prefix = name;
    if (ops && take("~"))
      name += "~";
    auto component = pos;
    auto part = identifier();
    if (member && member->template_keyword && is("::"))
      diagnostic(part.loc, "expected a template-id before '::'", "E.template");
    Ty type = nullptr;
    if (object && name.empty() &&
        (is("::") || (is("<") && followed_by_scope()))) {
      name = part.text;
      type = bind_member_qualifier(object, name, part.loc, is("<"));
    } else
      name += part.text;
    if (is("...") && is("[", 1) && pack(name))
      name = pack_index(name, part.loc);
    bool scope_id = is("<") && followed_by_scope();
    if (scope_id) {
      // A nested-name-specifier does not have the type-only exemption
      // for terminal names in [temp.names].
      if (dependent_scope && !(member && member->template_keyword) &&
          !(ctx.opt.dialect.year == 20 && use == IdContext::Typename))
        diagnostic(part.loc,
                   "use 'template' before dependent template name '" +
                       part.text + "'",
                   "E.template.prefix");
      if (check_qualifier)
        require_type_access(name, part.loc, true);
      type = template_type(name, part.loc);
      complete_class(type, part.loc);
      name = (type->object() || type->k == K::Enum) ? anchor(type->plain->name)
                                                    : type->plain->name;
    }
    if (pos == stop || (is("::") && is("*", 1)) || !take("::")) {
      // A caller parsing a qualified declarator can leave the final
      // :: and the special member name for its own grammar.
      if (pos == stop && is("::") && !type && check_qualifier)
        require_type_access(name, part.loc);
      if (member)
        member->dependent_qualifier = dependent_scope;
      break;
    }
    // Preserve both the written name (for inherited constructors) and
    // the resolved class. Repeating namespace lookup for a substituted
    // type would hide classes declared after the template definition.
    if (!type) {
      // Check the written qualifier before resolving it to the underlying
      // class. A public alias can designate a private type and vice versa.
      if (check_qualifier)
        require_type_access(name, part.loc);
      type = resolve_qualifier(name, part.loc);
    }
    if (checking_type && !dependent_scope && type)
      dependent_scope =
          dependent_qualifier(component, pos - 1, type, component == start);
    context = type;
    if (qualifier)
      *qualifier = {part.text, type};
    name += "::";
    template_prefix();
  }
  return name;
}
// [temp.local] A class template's non-dependent bases precede its
// template parameter scope. Wait until lookup actually reaches that
// scope so that function parameters and block declarations still hide
// inherited names. In a member definition the leading return type
// can precede the class lookup context.
Record *Parser::hiding_member(const Scope &scope, const string &name,
                              const Loc *use, bool as_template,
                              LookupKind kind) const {
  if (!owner || (!scope.parameter_owner && !scope.class_scope) ||
      (!scope.names.contains(name) && !scope.vars.contains(name)))
    return nullptr;
  // [basic.lookup.unqual] The injected name held in an enclosing
  // class scope comes after declarations in the intervening classes.
  // Keep block and function parameter bindings ahead of this lookup.
  if (scope.class_scope && scope.class_scope != owner) {
    auto outer = owner->enclosing;
    while (outer && outer != scope.class_scope)
      outer = outer->enclosing;
    if (outer)
      for (auto r = owner; r != outer; r = r->enclosing) {
        if (static_initializer && static_initializer->owner == r) {
          auto declaration = r->declared_types.find(r->name + "::" + name);
          if (declaration != r->declared_types.end() &&
              declaration->second > static_initializer->declared_at)
            continue;
        }
        if (auto found = member_owner(r, name, use ? *use : peek().loc,
                                      as_template, true, kind))
          return found;
      }
  }
  if (!scope.parameter_owner)
    return nullptr;
  for (auto enclosing = owner; enclosing; enclosing = enclosing->enclosing)
    if (enclosing == scope.parameter_owner)
      return member_owner(enclosing, name, use ? *use : peek().loc, as_template,
                          true, kind);
  return nullptr;
}

// [basic.lookup.general] In an ordinary lookup the nearest object or
// function hides a type, even when the grammar already requires a type.
// A class-key or nested-name-specifier instead uses type-only lookup.
bool Parser::hides_type(const string &path,
                        const SemanticContext &context) const {
  if (auto it = ctx.globals.find(path);
      it != ctx.globals.end() && !later_member(it->second) &&
      context.visible(ctx.declarations.objects, path))
    return true;
  if (auto it = ctx.overloads.find(path); it != ctx.overloads.end())
    for (auto f : it->second)
      if (!f->ctor && !f->block_only && f->hidden_in.empty() &&
          !later_member(f) && !context.excluded(path, f, context.definition))
        return true;
  if (auto it = ctx.generic.find(path); it != ctx.generic.end())
    for (auto def : it->second)
      if (!def->record && !def->alias && !def->is_concept &&
          !def->hidden_friend() && !def->guide && !def->constructor &&
          !later_member(def) &&
          !context.excluded(path, def, context.definition))
        return true;
  if (path.contains("::")) {
    auto scope = ctx.names.find(scope_of(path));
    if (scope != ctx.names.end() && scope->second->object()) {
      auto field = scope->second->record->field(unqualified(path));
      if (field && !field->is_base && !later_member(field))
        return true;
    }
  }
  return false;
}

Ty Parser::lookup_type(const string &name, bool as_template, const Loc *use,
                       LookupKind kind, bool *via_alias) const {
  if (via_alias)
    *via_alias = false;
  auto global_type = [&](const string &path, Ty type) {
    if (via_alias)
      *via_alias = ctx.declarations.type_aliases.contains(path);
    return type;
  };
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
    if (auto base = hiding_member(*it, name, use, as_template, kind)) {
      auto found = ctx.names.find(member_path(ctx, base, name, as_template));
      return found == ctx.names.end()
                 ? nullptr
                 : global_type(found->first, found->second);
    }
    // A block-scope object or function hides a tag with the same name
    // for ordinary lookup. Type-only lookup can still reach the tag.
    if (kind == LookupKind::Ordinary && it->has_value(name))
      return nullptr;
    if (auto t = it->names.find(name); t != it->names.end()) {
      if (!as_template && t->second->deduction &&
          t->second->deduction->variable) {
        if (kind == LookupKind::TypeOnly)
          continue;
        return nullptr;
      }
      if (via_alias) {
        auto alias = it->type_aliases.find(name);
        *via_alias = alias != it->type_aliases.end() && alias->second;
      }
      return t->second;
    }
  }
  if (owner && (unqualified(owner->name) == name ||
                unqualified(owner->name).starts_with(name + "<")))
    return owner->type;
  auto context = semantic_context();
  const bool fixed = context.definition && !name.contains("::");
  for (auto &p : use || context.definition
                     ? ordinary_paths(name, use, as_template, kind, fixed)
                     : paths(name, as_template, kind)) {
    if (static_initializer) {
      auto &declared = static_initializer->owner->declared_types;
      if (auto it = declared.find(p);
          it != declared.end() && it->second > static_initializer->declared_at)
        continue;
    }
    if (kind == LookupKind::Ordinary && !as_template && hides_type(p, context))
      return nullptr;
    if (ctx.names.contains(p) && context.visible(ctx.declarations.types, p))
      return global_type(p, ctx.names.at(p));
  }
  return nullptr;
}
Variable *Parser::implicit_field(const string &name, bool as_template) const {
  if (!owner || name.contains("::"))
    return nullptr;
  auto record = owner;
  // A capture shadows a member of the enclosing object. For any other
  // name, [expr.prim.lambda] retains the member lookup of that object.
  if (owner->lambda && !owner->field(name)) {
    auto host = owner->field("__cf_host");
    if (!host)
      return nullptr;
    auto t = host->type;
    record = (t->ptr() ? t->elem : t)->record;
  }
  if (!record->bases.empty()) {
    record = member_owner(record, name, peek().loc, as_template);
    if (!record)
      return nullptr;
  }
  auto field = record->field(name);
  // A layout slot for a base subobject is not a data member.
  return field && !field->is_base && !later_member(field) ? field : nullptr;
}
Variable *Parser::lookup_field(Record *record, const string &name,
                               const Loc &loc) const {
  auto field = record->field(name);
  if (field && name == "_" && ctx.opt.dialect.year >= 26) {
    auto qualified = record->name + "::_";
    if (ctx.globals.contains(qualified) || ctx.overloads.contains(qualified) ||
        std::ranges::any_of(record->fields, [&](auto member) {
          return member != field && member->name == name;
        }))
      diagnostic(loc, "ambiguous member '_'", "E.class.ambiguous");
  }
  return field;
}
Variable *Parser::lookup(const string &name, const Loc *use,
                         Record *naming) const {
  auto check_enumerator = [&](const string &path, Variable *v) {
    if (use && v->storage == Storage::Enumerator)
      require_enumerator_access(path, *use, naming);
    return v;
  };
  auto member = [&]() -> Variable * {
    auto field = implicit_field(name);
    if (unevaluated && owner && owner->lambda && (!field || !self)) {
      auto it = owner->lambda_bindings.find(name);
      if (it != owner->lambda_bindings.end())
        return it->second;
    }
    if (field && use && name == "_" && field->owner)
      lookup_field(field->owner, name, *use);
    return field;
  };
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
    if (owner && owner->enclosing_function && it->class_scope == owner)
      if (auto field = member())
        return field;
    if (auto base = hiding_member(*it, name, use)) {
      if (auto field = base->field(name); field && !field->is_base)
        return field;
      auto found = ctx.globals.find(base->name + "::" + name);
      return found == ctx.globals.end()
                 ? nullptr
                 : check_enumerator(found->first, found->second);
    }
    if (auto v = it->vars.find(name); v != it->vars.end()) {
      if (use && v->second->binding &&
          v->second->binding->kind == N::Unresolved)
        diagnostic(*use, "use of '" + name + "' in its own binding initializer",
                   "E.binding.initializer");
      if (use && it->ambiguous_placeholder && name == "_")
        diagnostic(*use, "ambiguous reference to '_'", "E.lookup.ambiguous");
      return v->second;
    }
    if (it->block_functions.contains(name) ||
        it->using_functions.contains(name))
      return nullptr;
  }
  if (auto field = member())
    return field;
  auto context = semantic_context();
  for (auto &p :
       use || context.definition ? ordinary_paths(name, use) : paths(name)) {
    // [basic.lookup.unqual] Members of enclosing classes participate
    // at their lexical level, even without an implicit object. Respect
    // variables and functions from nearer scopes on this same path.
    if (owner && owner->enclosing && !name.contains("::") && p.contains("::")) {
      auto scope = ctx.names.find(scope_of(p));
      if (scope != ctx.names.end() && scope->second->object()) {
        auto r = scope->second->record;
        auto field = use ? lookup_field(r, name, *use) : r->field(name);
        if (field && !field->is_base && !later_member(field))
          return field;
      }
    }
    if (auto v = ctx.globals.find(p);
        v != ctx.globals.end() && !later_member(v->second) &&
        context.visible(ctx.declarations.objects, p)) {
      if (use && v->second->owner && p.ends_with("::_"))
        lookup_field(v->second->owner, "_", *use);
      return check_enumerator(p, v->second);
    }
    // [basic.lookup.unqual] A nearer function declaration stops the
    // search even if a variable in an enclosing scope is callable.
    if (visible_template(p, context.definition) ||
        (ctx.overloads.contains(p) &&
         !visible_functions(p, context.definition).empty()))
      return nullptr;
  }
  return nullptr;
}
Overloads Parser::candidates(const string &name) const {
  Overloads result;
  for (auto &path : function_paths(name))
    for (auto f : visible_functions(path, definition_epoch()))
      if (std::ranges::find(result, f) == result.end())
        result.push_back(f);
  return result;
}
void Parser::check_redeclaration(const string &name, const Loc &loc) const {
  auto conflicts = [&](const Scope &s) {
    return s.vars.contains(name) || s.packs.contains(name);
  };
  if (scopes.back().packs.contains(name) || scopes.back().has_alias(name) ||
      scopes.back().has_function(name) ||
      (scopes.back().substatement && conflicts(scopes[scopes.size() - 2])))
    diagnostic(loc, "redefinition of '" + name + "'", "E.decl.redefinition");
}
void Parser::declare(Variable *v, bool injected) {
  if (v->name.empty())
    return;
  if (v->storage == Storage::Global && !v->owner && !injected)
    if (auto declarations = ctx.generic.find(v->name);
        declarations != ctx.generic.end() &&
        std::ranges::any_of(declarations->second, [](auto t) {
          return !t->owner && t->kind() == TemplateKind::Variable;
        }))
      diagnostic(v->loc,
                 "object conflicts with variable template '" + v->name + "'",
                 "E.template.redecl");
  auto &table =
      v->storage == Storage::Global ? ctx.globals : scopes.back().vars.write();
  auto it = table.find(v->name);
  auto previous = it == table.end() ? nullptr : it->second;
  // [basic.scope.scope] Only the later declaration must be
  // name-independent. A function parameter inhabits the parent scope
  // even though we keep it in the outermost body table.
  if (v->storage == Storage::Local && !v->block_static && !v->thread_storage &&
      !injected && v->name == "_" && ctx.opt.dialect.year >= 26) {
    if ((previous && previous->storage != Storage::Parameter) ||
        scopes.back().block_functions.contains("_") ||
        scopes.back().using_functions.contains("_"))
      scopes.back().ambiguous_placeholder = true;
    table[v->name] = v;
    return;
  }
  if (v->storage == Storage::Local)
    check_redeclaration(v->name, v->loc);
  if (module_scope && v->storage == Storage::Global && !v->owner && !injected) {
    auto path = prior_header_name(v->name);
    if (!path.empty()) {
      auto prior = ctx.globals.find(path);
      if (prior != ctx.globals.end() && !prior->second->owner)
        same_module_entity(v->name, prior->second->name, true, v->loc);
    }
  }
  if (!previous && v->storage == Storage::Global &&
      ctx.block_externals.contains(v->name))
    previous = ctx.block_externals.at(v->name);
  if (previous) {
    if (v->thread_storage != previous->thread_storage)
      diagnostic(v->loc,
                 "inconsistent thread_local declaration of '" + v->name + "'",
                 "E.decl.thread");
    auto prior = previous->type;
    bool compatible_array = prior->array() && v->type->array() &&
                            (!prior->count || !v->type->count) &&
                            prior->elem == v->type->elem;
    bool same_name = previous->name == v->name;
    if (ctx.modules && v->storage == Storage::Global && !v->owner &&
        !previous->owner && !injected && !previous->binding)
      same_name = same_module_entity(v->name, previous->name,
                                     ctx.global_attachment(*previous), v->loc);
    // An injected anonymous union member denotes a subobject, even
    // when an extern declaration has the same name and type.
    if (v->storage == Storage::Global && !injected && !previous->binding &&
        same_name && (prior == v->type || compatible_array) &&
        (previous->external || v->external)) {
      if (linkage_spec && !v->owner && previous->c_link != v->c_link)
        diagnostic(v->loc, "conflicting language linkage for '" + v->name + "'",
                   "E.linkage.language");
      v->c_link = previous->c_link;
      previous->declared_alignment.merge(
          v->declared_alignment.requested,
          prior->incomplete() ? 0 : prior->align(), !previous->external,
          !v->external, v->loc);
      if (v->external) {
        if (it != table.end())
          return;
        v->declared_alignment = previous->declared_alignment;
      }
      if (!previous->owner && previous->external && !previous->is_static)
        v->is_static = false;
      v->declared_at = previous->declared_at;
      v->symbol = previous->symbol;
    } else
      diagnostic(v->loc, "redefinition of '" + v->name + "'",
                 "E.decl.redefinition");
  }
  table[v->name] = v;
}
void DeclaredAlignment::merge(int next, int natural, bool defined,
                              bool defining, const Loc &loc) {
  if ((defined && requested < 0 && next >= 0) ||
      (defining && requested >= 0 && next < 0))
    fail(loc, "definition must repeat a declared alignment",
         "E.align.redeclaration");
  // Resolve a zero operand using the type when it is complete.
  auto resolve = [natural](int n) { return n ? n : natural; };
  if (requested >= 0 && next >= 0 && resolve(requested) && resolve(next) &&
      resolve(requested) != resolve(next))
    fail(loc, "conflicting alignment requirements", "E.align.redeclaration");
  if (defining || (requested < 0 && next >= 0))
    requested = next;
}
void Parser::alias(string name, Ty t, Loc loc) {
  // The enclosing function stays active while parsing a local class.
  // Keep a member alias available through its class after block lookup
  // has left the class scope.
  bool local = block_scope();
  auto &table = local ? scopes.back().names.write() : ctx.names;
  if (!local)
    name = qualify(name);
  if (table.contains(name) && table.at(name) != t)
    diagnostic(loc, "conflicting type alias '" + name + "'");
  table[name] = t;
  if (fn && !local)
    scopes.back().names[unqualified(name)] = t;
  if (ctx.opt.dialect.year >= 26 && !local &&
      (name != t->name || t->k == K::Info))
    reflections(ctx).locations.try_emplace(name, loc);
  if (!local && !owner && exporting && t && t->unit_local)
    check_exposure(loc, t, true);
  publish(name, t);
  if (owner && !local) {
    ctx.type_access[name] = {owner, member_access};
    owner->declared_types.try_emplace(name, ++owner->declaration_count);
  }
}
bool Parser::type_start() const {
  if ((type_transform(peek()) && is("(", 1)) ||
      (is("__unaligned") && ctx.opt.target.windows_x64()))
    return true;
  if (is("const") || is("volatile") || is("signed") || is("unsigned") ||
      is("decltype") || is("typename") || is("class") || is("struct") ||
      is("enum") || is("union") || is("[:") || (is("template") && is("[:", 1)))
    return true;
  size_t i = 0;
  string name;
  if (is("::")) {
    name = "::";
    ++i;
    if (is("template", i) && peek(i + 1).id())
      ++i;
  }
  if (!peek(i).id())
    return false;
  name += peek(i++).text;
  // In int ::ns::C<T>::* the global qualifier starts a ptr-operator.
  // A built-in type cannot be the first component of a qualified name.
  if (is("::", i) && ty.builtins.contains(name))
    return true;
  while (is("::", i) && peek(i + 1).id()) {
    resolve_qualifier(name, peek().loc);
    // [temp.names] The optional disambiguator is not part of the
    // lookup key, even after a non-dependent class or namespace.
    ++i;
    if (is("template", i) && peek(i + 1).id())
      ++i;
    name += "::" + peek(i++).text;
  }
  auto introduces_type = [&](const Template &def) {
    if (!def.is_concept)
      return def.record || def.alias;
    // [dcl.spec.auto] A concept-id introduces a type only when
    // constraining a placeholder.
    if (is("<", i)) {
      int nesting = 0;
      do {
        if (is("<", i) && template_opener(std::span(tokens).first(pos + i)))
          ++nesting;
        if (is(">", i) || is(">>", i))
          nesting -= is(">>", i) ? 2 : 1;
        ++i;
      } while (nesting > 0 && pos + i < tokens.size());
    }
    return is("auto", i) || is("decltype", i);
  };
  // [basic.lookup.unqual] Classify the final name in one lookup. A
  // nearer function or object hides both an outer type and a class
  // template. Nested-name-specifiers above still use type-only lookup.
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
    if (owner && owner->enclosing_function && it->class_scope == owner &&
        implicit_field(name, is("<", i)))
      return false;
    if (auto base = hiding_member(*it, name, nullptr, is("<", i))) {
      auto path = member_path(ctx, base, name, is("<", i));
      auto field = base->field(name);
      if ((field && !field->is_base) || ctx.globals.contains(path) ||
          ctx.overloads.contains(path))
        return false;
      if (auto found = ctx.generic.find(path); found != ctx.generic.end())
        return std::ranges::any_of(
            found->second, [&](auto def) { return introduces_type(*def); });
      return ctx.names.contains(path);
    }
    if (it->has_value(name))
      return false;
    if (auto t = it->names.find(name); t != it->names.end())
      return !t->second->deduction || introduces_type(*t->second->deduction);
  }
  if (owner && !name.contains("::")) {
    if (unqualified(owner->name) == name ||
        unqualified(owner->name).starts_with(name + "<"))
      return true;
    if (implicit_field(name, is("<", i)))
      return false;
  }
  if (is("<", i) && builtin_type_template(name))
    return true;
  if (is("...", i) && is("[", i + 1))
    if (auto items = pack(name))
      return items->empty() || lookup_type(items->front());
  auto context = semantic_context();
  for (auto &path :
       ordinary_paths(name, nullptr, is("<", i), LookupKind::Ordinary,
                      context.definition && !name.contains("::"))) {
    if (hides_type(path, context))
      return false;
    if (ctx.names.contains(path) &&
        context.visible(ctx.declarations.types, path))
      return true;
    auto entries = ctx.generic.find(path);
    if (entries == ctx.generic.end())
      continue;
    for (auto def : entries->second) {
      if (def->hidden_friend() || def->guide || def->constructor ||
          context.excluded(path, def, context.definition))
        continue;
      return introduces_type(*def);
    }
  }
  return false;
}
bool Parser::decl_start(bool parameter) const {
  if (is("__declspec") && ctx.opt.target.windows_x64())
    return true;
  if (is("[") && is("[", 1))
    return true;
  // A class-key cannot start a functional conversion. The opening brace
  // of a local unnamed union belongs to its class definition.
  if (is("union") || is("struct") || is("class") || is("enum") ||
      is("static") || is("extern") || is("mutable") || is("constexpr") ||
      is("constinit") || is("inline") || is("typedef") || is("alignas") ||
      is("thread_local"))
    return true;
  if (!type_start())
    return false;
  // A simple type specifier followed immediately by a braced initializer
  // is a functional conversion, even at the start of a statement.
  size_t i = is("::") ? 1 : 0;
  if (i && is("template", i) && peek(i + 1).id())
    ++i;
  bool template_scope = false;
  bool saw_splice = false;
  if (is("decltype")) {
    auto sep = following_scope(0);
    if (!sep)
      return true;
    template_scope = true;
    i = sep + 1;
    if (is("template", i))
      ++i;
  } else if (is("template", i) && is("[:", i + 1)) {
    saw_splice = true;
    ++i;
    int depth = 1;
    ++i;
    while (pos + i < tokens.size() && depth > 0) {
      if (is("[:", i))
        ++depth;
      else if (is(":]", i))
        --depth;
      ++i;
    }
    if (is("<", i)) {
      int nesting = 1, group = 0;
      while (++i + pos < tokens.size()) {
        if (is("(", i) || is("[", i) || is("{", i) || is("[:", i))
          ++group;
        else if (is(")", i) || is("]", i) || is("}", i) || is(":]", i))
          --group;
        else if (!group) {
          if (is("<", i) && template_opener(std::span(tokens).first(pos + i)))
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
    if (is("::", i)) {
      template_scope = true;
      ++i;
      if (is("template", i))
        ++i;
    } else if (is(")", i) || is(";", i) || is(",", i) || is("?", i) ||
               is(":", i) || is("||", i) || is("==", i) || is("!=", i) ||
               (is("&&", i) && (!peek(i + 1).id() || is("true", i + 1) ||
                                is("false", i + 1)))) {
      return false;
    }
  } else if (is("[:", i)) {
    saw_splice = true;
    int depth = 1;
    ++i;
    while (pos + i < tokens.size() && depth > 0) {
      if (is("[:", i))
        ++depth;
      else if (is(":]", i))
        --depth;
      ++i;
    }
    if (!is("::", i))
      return false;
    template_scope = true;
    ++i;
    if (is("template", i))
      ++i;
  }
  if (!saw_splice || template_scope)
    while (peek(i).id()) {
      // [stmt.ambig] An operator-function-id or conversion-function-id
      // cannot name the type introducing a declaration. Let expression
      // parsing consume its entire spelling, including operator= and <.
      if (is("operator", i))
        return false;
      ++i;
      if (is("...", i) && is("[", i + 1)) {
        int depth = 1;
        i += 2;
        while (pos + i < tokens.size() && depth > 0) {
          if (is("[", i))
            ++depth;
          else if (is("]", i))
            --depth;
          ++i;
        }
      }
      if (is("<", i)) {
        int nesting = 1, group = 0;
        while (++i + pos < tokens.size()) {
          if (is("(", i) || is("[", i) || is("{", i) || is("[:", i))
            ++group;
          else if (is(")", i) || is("]", i) || is("}", i) || is(":]", i))
            --group;
          else if (!group) {
            if (is("<", i) && template_opener(std::span(tokens).first(pos + i)))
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
      // A ptr-operator is part of the declarator. Do not pass a prefix
      // such as 'int ::ns::Box<T>::' to qualified name lookup.
      if (is("*", i + 1))
        return true;
      template_scope |= i && (is(">", i - 1) || is(">>", i - 1) ||
                              is("]", i - 1) || is(":]", i - 1));
      ++i;
      if (is("template", i))
        ++i;
    }
  // [dcl.ambig.res] T() can declare a function parameter even though
  // T(); alone is an expression statement. For a qualified name the
  // terminal lookup below still has to find a type.
  if (!parameter && (is("{", i) || (is("(", i) && is(")", i + 1))))
    return false;
  if (!parameter && is("(", i) && !is("alignas")) {
    // [stmt.ambig] A parenthesized declarator takes precedence only if
    // the complete statement can be a declaration. For example, T(x);
    // declares x while T(x).swap(y); begins with a conversion.
    auto past_group = [&](size_t j) {
      auto end = is("(", j) ? ")" : "]";
      auto start = j;
      size_t depth = 1;
      while (++j + pos < tokens.size()) {
        if (is(peek(start).text, j))
          ++depth;
        else if (is(end, j) && !--depth)
          return j + 1;
      }
      return tokens.size() - pos;
    };
    // Check subsequent declarators as well. A call or subscript may
    // look like a declarator suffix until a later token rules it out.
    size_t next = i;
    for (;;) {
      size_t groups = 0;
      for (;;) {
        if (is("(", next)) {
          ++groups;
          ++next;
        } else if (is("*", next) || is("&", next) || is("&&", next)) {
          ++next;
          while (is("const", next) || is("volatile", next))
            ++next;
        } else if (starts_member_pointer(next)) {
          // A nested-name-specifier followed by '*' cannot be an
          // expression. Its function suffix may be cv/ref-qualified.
          return true;
        } else
          break;
      }
      if (!peek(next).id() ||
          (keyword(peek(next).text) && !is("operator", next)))
        return false;
      ++next;
      while (true) {
        while (is("(", next) || is("[", next)) {
          auto after = past_group(next);
          // Inside a grouped declarator a function suffix must be a
          // parameter clause. Once the group closes, T(x)(1) can instead
          // be a direct initializer of x.
          if (groups && is("(", next) && !is(")", next + 1) &&
              !is("...", next + 1) && after > next + 1) {
            Parser probe(ctx, Tokens(tokens.begin() + pos + next + 1,
                                     tokens.begin() + pos + after));
            probe.scopes = scopes;
            probe.owner = owner;
            probe.fn = fn;
            probe.ns = ns;
            probe.template_depth = template_depth;
            if (!probe.parameter_clause())
              return false;
          }
          next = after;
        }
        if (!groups)
          break;
        if (!is(")", next))
          return false;
        ++next;
        --groups;
      }
      if (!is(",", next))
        break;
      ++next;
    }
    if (is("->", next) && is("auto")) {
      Parser probe(ctx, Tokens(tokens.begin() + pos + next + 1, tokens.end()));
      probe.scopes = scopes;
      probe.owner = owner;
      probe.ns = ns;
      return probe.type_start();
    }
    if (!is(";", next) && !is("=", next) && !is("{", next) && !is(":", next) &&
        !is("noexcept", next) && !is("requires", next))
      return false;
  }
  if (template_scope && !peek(i).id()) {
    // A nested name can denote a static data member (including at the
    // start of an assignment) or a function. Resolve only the qualifier.
    Parser probe(ctx, Tokens(tokens.begin() + pos, tokens.begin() + pos + i));
    probe.scopes = scopes;
    probe.owner = owner;
    probe.fn = fn;
    probe.ns = ns;
    probe.template_depth = template_depth;
    probe.static_initializer = static_initializer;
    auto member = probe.qualified_id(true);
    // A class or alias template may itself start the parameter type.
    // Function lookup includes inherited members and function templates.
    if (!probe.lookup_type(member) &&
        probe.type_templates(member, peek().loc, LookupKind::Ordinary)
            .empty() &&
        (probe.lookup(member) || !probe.function_paths(member).empty()))
      return false;
  }
  return true;
}
} // namespace cf::front
