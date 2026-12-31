#include "front/lexical.hpp"
#include "front/match.hpp"
#include "front/parser.hpp"
#include "front/precedence.hpp"
#include <algorithm>

namespace cf::front {
namespace {
using View = std::span<const Token>;

// Bind names for definition-time checks only. A fixed type alias can
// occur in a template argument. An alias for the specialization itself
// can require the class to be complete at a subsequent use.
enum class Binding { Unknown, Hidden, Fixed, Specialization };
struct LocalName {
  string_view id;
  Binding kind;
  View spelling;
  bool via_alias = false;
};

// [class.mem.general] A complete-class context of a nested class also
// completes an enclosing class. Keep a default argument local to a
// single parameter so a later parameter type is checked normally.
struct Region {
  enum Kind { Members, Group, TemplateHead, Arguments, Other };
  Kind kind = Members;
  bool complete = false;
  bool initializer = false, is_static = false, type_decl = false;
  bool class_key = false, function = false, requirement = false;
  bool assigned = false, trailing = false, ctor_init = false;
  bool end_declaration = false, constraint = false;
  bool template_declaration = false;
  vector<LocalName> names;
  vector<string_view> parameters;
  std::optional<LocalName> pending_alias;

  bool complete_here() const { return complete || initializer || ctor_init; }

  void next_declaration() {
    Region next{kind, complete};
    next.end_declaration = end_declaration;
    // [basic.scope.pdecl] A typedef-name is not yet in scope in its
    // defining type-id. For example, in 'using S = struct S' the
    // elaborated name can introduce the namespace tag S.
    if (pending_alias) {
      pending_alias->via_alias = true;
      names.push_back(*pending_alias);
    }
    next.names = std::move(names);
    *this = std::move(next);
  }
};

struct ClassContext {
  vector<Region> stack;
  int year;

  ClassContext(const Template &def, int dialect) : year(dialect) {
    stack.emplace_back();
    for (auto &p : def.params)
      stack.back().names.push_back({p.name, Binding::Hidden});
  }

  Binding lookup(string_view id, View *spelling = nullptr,
                 bool *via_alias = nullptr) const {
    for (auto it = stack.rbegin(); it != stack.rend(); ++it) {
      if (std::ranges::find(it->parameters, id) != it->parameters.end())
        return Binding::Hidden;
      for (auto name = it->names.rbegin(); name != it->names.rend(); ++name)
        if (name->id == id) {
          if (spelling)
            *spelling = name->spelling;
          if (via_alias)
            *via_alias = name->via_alias;
          return name->kind;
        }
    }
    return Binding::Unknown;
  }

  // Consider only arguments known to be non-dependent here. In
  // particular, an unrecognized name may still denote a parameter of a
  // nested template, an inherited member or a dependent alias.
  bool fixed(const Token &t) const {
    if (t.is("...") || t.is("this") || t.is("auto") || t.is("{") || t.is(";") ||
        t.is("[:"))
      return false;
    if (!t.id() || keyword(t.text))
      return true;
    auto binding = lookup(t.text);
    return binding == Binding::Fixed || binding == Binding::Specialization;
  }

  size_t fixed_arguments(View body, size_t open, string_view name) const {
    TemplateNesting nesting{0, 1};
    for (size_t i = open + 1; i < body.size(); ++i) {
      auto &t = body[i];
      if (!fixed(t) &&
          !(t.is(name) && i + 1 < body.size() && body[i + 1].is("<")))
        return 0;
      if (t.is(">>") && !nesting.groups && nesting.angles == 1)
        return 0;
      nesting.advance(t, body.subspan(open + 1, i - open - 1));
      if (nesting.top_level())
        return i + 1;
    }
    return 0;
  }

  LocalName alias(string_view id, View rhs, string_view name) const {
    if (rhs.empty())
      return {id, Binding::Hidden};
    View target;
    if (rhs.size() == 1 &&
        lookup(rhs[0].text, &target) == Binding::Specialization)
      return {id, Binding::Specialization, target};
    if (rhs.size() >= 3 && rhs[0].is(name) && rhs[1].is("<") &&
        lookup(name) == Binding::Unknown &&
        fixed_arguments(rhs, 1, name) == rhs.size())
      return {id, Binding::Specialization, rhs};
    for (auto &t : rhs)
      if (!fixed(t))
        return {id, Binding::Hidden};
    return {id, Binding::Fixed, rhs};
  }

  void introduce(View body, size_t i, string_view name) {
    auto &here = stack.back();
    auto &id = body[i];
    auto &next = body[i + 1];
    if (!i || next.is("::") || next.is("<"))
      return;
    auto &prev = body[i - 1];
    if (here.kind == Region::TemplateHead) {
      if (prev.is("class") || prev.is("typename"))
        here.parameters.push_back(id.text);
    } else if (prev.is("using") && next.is("=")) {
      auto rhs = body.subspan(i + 2);
      auto end = std::ranges::find(rhs, ";", &Token::text);
      if (!here.parameters.empty())
        here.pending_alias = LocalName{id.text, Binding::Hidden};
      else
        here.pending_alias = alias(id.text, View(rhs.begin(), end), name);
    } else if (prev.is("class") || prev.is("struct") || prev.is("union") ||
               prev.is("enum"))
      here.names.push_back({id.text, Binding::Hidden});
  }

  static bool closes(View body, size_t open) {
    TemplateNesting nesting{0, 1};
    for (size_t i = open + 1; i < body.size(); ++i) {
      if (!nesting.groups &&
          (body[i].is(";") || body[i].is(")") || body[i].is("}")))
        return false;
      nesting.advance(body[i], body.subspan(open + 1, i - open - 1));
      if (nesting.top_level())
        return true;
    }
    return false;
  }

  void advance(View body, size_t at, string_view name) {
    auto &here = stack.back();
    auto &t = body[at];
    auto prev = [&](string_view s) { return at && body[at - 1].is(s); };
    auto enter = [&](Region::Kind kind, bool complete = false) {
      stack.push_back({kind, here.complete_here() || complete});
    };
    if (t.is("(")) {
      bool specifier =
          here.function && ((!here.trailing && prev("noexcept")) ||
                            (year >= 26 && (prev("pre") || prev("post"))));
      if (here.kind == Region::Members && !here.assigned && at &&
          ((body[at - 1].id() && !keyword(body[at - 1].text)) ||
           prev("operator") || prev(")") || prev("]")))
        here.function = true;
      bool requirement = prev("requires") && here.requirement;
      enter(Region::Group, specifier);
      stack.back().requirement = requirement;
    } else if (t.is("[") || t.is("[:")) {
      enter(Region::Other);
    } else if (t.is("<") && prev("template")) {
      if (here.kind == Region::Members && at + 1 < body.size() &&
          !body[at + 1].is(">"))
        here.template_declaration = true;
      enter(Region::TemplateHead);
    } else if (t.is("<") && template_opener(body.first(at)) &&
               (here.initializer || here.kind == Region::TemplateHead ||
                here.kind == Region::Arguments) &&
               closes(body, at)) {
      // Commas inside an argument list do not end a default argument.
      enter(Region::Arguments);
    } else if (t.is("{")) {
      bool requirement = (prev("requires") || prev(")")) && here.requirement;
      bool function_body = here.function && !here.assigned && !requirement &&
                           (!here.ctor_init || prev(")") || prev("}"));
      bool complete = here.kind == Region::Members && !requirement &&
                      !here.type_decl && (!here.is_static || here.function);
      if (here.class_key)
        enter(Region::Members);
      else
        enter(Region::Other, complete);
      stack.back().end_declaration = function_body;
    } else if (t.is(")") || t.is("]") || t.is(":]") || t.is("}")) {
      bool requirement = here.requirement, finish = here.end_declaration;
      if (stack.size() > 1)
        stack.pop_back();
      auto &parent = stack.back();
      if (t.is(")"))
        parent.requirement = requirement;
      if (t.is("}") && finish && parent.kind == Region::Members)
        parent.next_declaration();
    } else if (t.is(">") || t.is(">>")) {
      auto n = t.is(">") ? 1 : 2;
      while (n-- && (stack.back().kind == Region::TemplateHead ||
                     stack.back().kind == Region::Arguments)) {
        auto params = std::move(stack.back().parameters);
        stack.pop_back();
        if (!params.empty() && stack.back().kind != Region::TemplateHead)
          stack.back().parameters = std::move(params);
      }
    } else if (t.is(";")) {
      here.next_declaration();
    } else if (t.is(",")) {
      here.initializer = false;
    } else if (t.is("=") && !prev("operator")) {
      if (here.kind == Region::Members) {
        here.assigned = true;
        here.initializer = !here.type_decl && !here.is_static;
      }
      if (here.kind == Region::Group ||
          (here.kind == Region::TemplateHead && year >= 23))
        here.initializer = true;
    } else if (t.is("requires")) {
      // A parenthesized trailing requires-clause can be followed by
      // the function body. Only a requires-expression opens a sequence
      // of requirements, which is outside that complete-class context.
      bool clause = here.function && !here.assigned && !here.constraint;
      here.requirement = !clause;
      if (clause)
        here.constraint = here.trailing = true;
    } else if (here.kind == Region::Members) {
      if (t.is("static"))
        here.is_static = true;
      if (t.is("using") || t.is("typedef") || t.is("enum"))
        here.type_decl = true;
      if (t.is("typedef")) {
        size_t end = at + 1;
        while (end < body.size() && !body[end].is(";"))
          ++end;
        if (end > at + 2 && end < body.size() && body[end - 1].id())
          here.pending_alias = alias(body[end - 1].text,
                                     body.subspan(at + 1, end - at - 2), name);
      }
      if (t.is("class") || t.is("struct") || t.is("union"))
        here.class_key = true;
      if (t.is(":") && here.function && !here.class_key)
        here.ctor_init = true;
      if (here.function && t.is("->"))
        here.trailing = true;
    }
  }
};

bool size_query(View body, size_t first, size_t last) {
  while (first && body[first - 1].object_qualifier())
    --first;
  if (first < 2 || !body[first - 1].is("(") ||
      (!body[first - 2].is("sizeof") && !body[first - 2].is("alignof")))
    return false;
  while (last < body.size() && (body[last].object_qualifier() ||
                                body[last].is("&") || body[last].is("&&")))
    ++last;
  return last < body.size() && (body[last].is(")") || body[last].is("["));
}

bool needs_arguments(const Region &here, View body, size_t first, size_t last) {
  // [temp.friend] A friend class template declaration names the
  // primary itself, including when its head has no parameter names.
  // An elaborated return type in a friend function still needs arguments.
  if (here.template_declaration && first >= 2 && body[first - 2].is("friend") &&
      (body[first - 1].is("class") || body[first - 1].is("struct") ||
       body[first - 1].is("union")) &&
      body[last].is(";"))
    return false;
  if (body[last].is("::"))
    return true;
  if (first &&
      (body[first - 1].is("typename") || body[first - 1].is("struct") ||
       body[first - 1].is("class") || body[first - 1].is("union")))
    return true;
  bool pointer = false;
  while (last < body.size() &&
         (body[last].is("*") || body[last].is("&") || body[last].is("&&") ||
          body[last].object_qualifier())) {
    if (body[last].is("*") || body[last].is("&") || body[last].is("&&"))
      pointer = true;
    ++last;
  }
  if (last == body.size())
    return false;
  if (size_query(body, first, last))
    return true;
  // A template template argument or a placeholder for deduction can
  // name the template itself. Only diagnose definite type uses.
  if (first && body[first - 1].is("<") && first > 1 &&
      (body[first - 2].is("static_cast") ||
       body[first - 2].is("dynamic_cast") ||
       body[first - 2].is("reinterpret_cast") ||
       body[first - 2].is("const_cast")))
    return true;
  if (here.kind == Region::Group && !here.complete_here() && first &&
      (body[first - 1].is("(") || body[first - 1].is(",")) &&
      (body[last].is(")") || body[last].is(",")))
    return true;
  if (here.kind != Region::Members || here.complete_here())
    return false;
  if (here.type_decl && here.assigned && body[last].is(";"))
    return true;
  return last + 1 < body.size() && body[last].id() &&
         !keyword(body[last].text) &&
         (body[last + 1].is(";") || body[last + 1].is("[") ||
          body[last + 1].is("(") || pointer);
}

bool needs_definition(const Region &here, View body, size_t start,
                      size_t last) {
  if (last >= body.size())
    return false;
  if (body[last].is("::"))
    return last + 1 < body.size() && !body[last + 1].is("*");
  if (size_query(body, start, last))
    return true;
  if (here.class_key && start &&
      (body[start - 1].is(":") || body[start - 1].is(",") ||
       body[start - 1].is("public") || body[start - 1].is("private") ||
       body[start - 1].is("protected") || body[start - 1].is("virtual")) &&
      (body[last].is("{") || body[last].is(",")))
    return true;
  if (body[last].is("{") && here.kind == Region::Group)
    return true;
  if (here.kind != Region::Members || here.is_static || here.type_decl ||
      here.function || here.assigned)
    return false;
  // A pointer, reference or function declaration alone does not
  // instantiate the specialization. Check each simple declarator.
  while (last < body.size()) {
    bool indirect = false;
    while (last < body.size() &&
           (body[last].object_qualifier() || body[last].is("*") ||
            body[last].is("&") || body[last].is("&&"))) {
      indirect |= !body[last].object_qualifier();
      ++last;
    }
    if (last + 1 >= body.size() || !body[last].id() || keyword(body[last].text))
      return false;
    auto &after = body[++last];
    if (!indirect && (after.is(";") || after.is(",") || after.is("[") ||
                      after.is("{") || after.is("=")))
      return true;
    if (!after.is(","))
      return false;
    ++last;
  }
  return false;
}
} // namespace

// [dcl.type.elab] An elaborated class name can be the first declaration
// of a namespace class. Collect it at definition time, even for a template
// that is never instantiated. Keep declarations in member functions local
// to their own blocks. The parse at instantiation checks the actual type.
void Parser::introduce_template_tags(Template &def, size_t body) {
  if (def.params.empty() || fn || (def.record && !body))
    return;
  size_t base = def.record ? body + 1 : 0;
  View text = def.body;
  if (def.record)
    text = text.subspan(base);
  else if (body)
    text = text.first(body);
  auto class_key = [](const Token &t) {
    return t.is("class") || t.is("struct") || t.is("union");
  };
  if (std::ranges::none_of(text, class_key))
    return;
  auto name = unqualified(def.name);
  ClassContext context(def, ctx.opt.dialect.year);
  // A non-dependent base can supply a tag before namespace lookup.
  // Resolve bases only for patterns with an elaborated type use.
  bool bases_seen = false;
  vector<Record *> bases;
  auto inherited = [&](const Token &id) {
    if (!bases_seen && def.record) {
      bases_seen = true;
      auto head = View(def.body).first(body);
      size_t first = 0;
      TemplateNesting nesting{};
      for (size_t k = 0; k <= head.size(); ++k) {
        if (k < head.size() &&
            (!nesting.top_level() || (!head[k].is(":") && !head[k].is(",")))) {
          nesting.advance(head[k], head.first(k));
          continue;
        }
        if (first && first < k) {
          auto part = head.subspan(first, k - first);
          while (!part.empty() &&
                 (part.front().is("private") || part.front().is("public") ||
                  part.front().is("protected") || part.front().is("virtual")))
            part = part.subspan(1);
          if (!part.empty() && std::ranges::none_of(part, [&](const Token &t) {
                return t.is("...") || t.is("decltype") || t.is(name) ||
                       (t.id() && context.lookup(t.text) != Binding::Unknown);
              })) {
            Parser base(ctx, Tokens(part.begin(), part.end()));
            base.ns = ns;
            base.owner = owner;
            base.scopes = scopes;
            base.template_depth = template_depth;
            auto type = base.type_id();
            if (type && type->object() && base.done()) {
              complete_class(type, id.loc);
              bases.push_back(type->record);
            }
          }
        }
        first = k + 1;
      }
    }
    return std::ranges::any_of(bases, [&](Record *r) {
      auto base =
          member_owner(r, id.text, id.loc, false, true, LookupKind::TypeOnly);
      if (base &&
          ctx.declarations.type_aliases.contains(base->name + "::" + id.text))
        diagnostic(id.loc, "elaborated type cannot name an inherited alias",
                   "E.type.elaborated");
      return base != nullptr;
    });
  };
  size_t stamped = 0;
  for (size_t i = 0; i + 1 < text.size(); ++i) {
    auto &id = text[i];
    context.advance(text, i, name);
    if (!id.id() || keyword(id.text))
      continue;
    auto &here = context.stack.back();
    if (i && class_key(text[i - 1]) && !(i >= 2 && text[i - 2].is("enum")) &&
        here.kind != Region::TemplateHead &&
        std::ranges::none_of(context.stack, [](const Region &r) {
          return r.kind == Region::Other;
        })) {
      auto &next = text[i + 1];
      bool head = next.is("{") || next.is(":") || next.is("final") ||
                  (next.is(";") && !here.assigned);
      if (head && i >= 2 && text[i - 2].is("friend"))
        continue;
      if (!head)
        here.class_key = false;
      if (!head && !next.is("::") && !next.is("<") &&
          !(def.record && id.is(name))) {
        if (std::ranges::any_of(def.params,
                                [&](const TemplateParam &p) {
                                  return p.type && id.is(p.name);
                                }) ||
            std::ranges::any_of(context.stack, [&](const Region &r) {
              return std::ranges::find(r.parameters, id.text) !=
                     r.parameters.end();
            }))
          diagnostic(id.loc, "elaborated type cannot name a template parameter",
                     "E.type.elaborated");
        bool via_alias = false;
        auto binding = context.lookup(id.text, nullptr, &via_alias);
        if (via_alias)
          diagnostic(id.loc, "elaborated type cannot name an alias",
                     "E.type.elaborated");
        if (binding == Binding::Unknown && !inherited(id)) {
          bool introduced =
              !lookup_type(id.text, false, &id.loc, LookupKind::TypeOnly);
          // Only the portion following the tag sees its new binding.
          if (introduced) {
            while (stamped < base + i - 1) {
              auto &token = def.body[stamped++];
              if (!token.lookup_epoch)
                token.lookup_epoch = ctx.declarations.epoch;
            }
          }
          Parser declaration(ctx, Tokens{text[i - 1], id});
          declaration.ns = ns;
          declaration.owner = owner;
          declaration.scopes = scopes;
          declaration.module_scope = module_scope;
          declaration.linkage_spec = linkage_spec;
          auto type = declaration.record(SpecifierUse::Type);
          if (def.record && here.kind == Region::Members && !here.assigned &&
              !type->record->complete && next.id() && i + 2 < text.size() &&
              text[i + 2].is("(")) {
            TemplateNesting nesting;
            for (size_t end = i + 2; end < text.size(); ++end) {
              if (nesting.top_level()) {
                if (text[end].is(";") || text[end].is("="))
                  break;
                if (text[end].is("{"))
                  diagnostic(id.loc,
                             "incomplete class type '" + id.text +
                                 "' in member definition",
                             "E.type.incomplete");
              }
              nesting.advance(text[end], text.subspan(i + 2, end - i - 2));
            }
          }
        }
        continue;
      }
    }
    context.introduce(text, i, name);
  }
}

// [temp.dep] A fixed base participates in unqualified lookup at the
// definition. A dependent base does not. Do not form a specialization
// solely to check the body of a member that might never be instantiated.
void Parser::definition_bases(const Template &def, View head,
                              DefinitionClass &scope) const {
  TemplateNesting nesting;
  size_t i = 0;
  for (; i < head.size(); ++i) {
    if (head[i].is(":") && nesting.top_level())
      break;
    nesting.advance(head[i], head.first(i));
  }
  if (i == head.size())
    return;
  for (auto part : split_argument_views(head.subspan(i + 1))) {
    while (!part.empty() &&
           (part.front().is("virtual") || part.front().is("public") ||
            part.front().is("private") || part.front().is("protected")))
      part = part.subspan(1);
    bool dependent = std::ranges::any_of(part, [&](const Token &t) {
      return t.id() && (scope.names.contains(t.text) ||
                        std::ranges::any_of(def.params, [&](const auto &p) {
                          return p.name == t.text;
                        }));
    });
    string path;
    size_t n = 0;
    while (n < part.size() &&
           (part[n].is("::") || (part[n].id() && !keyword(part[n].text))))
      path += part[n++].text;
    if (dependent) {
      // A template alias may discard its argument and denote a fixed
      // base. Postpone lookup until the alias can be substituted.
      if (!path.empty() && n < part.size() && part[n].is("<") &&
          std::ranges::any_of(
              type_templates(path, part[0].loc, LookupKind::TypeOnly),
              [](const Template *t) { return t->alias; }))
        scope.unresolved_base = true;
      continue;
    }
    auto type = !path.empty() && n == part.size()
                    ? lookup_type(path, false, nullptr, LookupKind::TypeOnly)
                    : nullptr;
    if (!type || !type->object() || !type->record->complete)
      scope.unresolved_base = true;
    else
      scope.bases.push_back(type->record);
  }
}

// [temp.res] An in-class definition sees later members, but a name local
// to another function or nested class is not part of its lookup set.
// Record declarations before checking any calls. This pass does not form
// the class specialization or instantiate an unused member signature.
Parser::DefinitionMembers
Parser::definition_members(const Template &def, View head, View members) const {
  DefinitionMembers found;
  auto &scope = found.scope;
  if (!head.empty() && head.front().is("template")) {
    Template inner;
    size_t used = 0;
    if (parse_template_head(ctx, def, head, inner, used)) {
      for (auto &p : inner.params)
        scope.names[p.name] =
            p.type ? DefinitionClass::TypeName : DefinitionClass::Other;
      head = head.subspan(used);
    }
  }
  definition_bases(def, head, scope);
  auto name = unqualified(def.name);
  // The injected-class-name is in scope before the enclosing template
  // has been published to namespace lookup. Constructors leave it visible.
  if (head.data() != def.body.data()) {
    for (size_t k = 0; k + 1 < head.size() && !head[k].is(":"); ++k)
      if ((head[k].is("class") || head[k].is("struct") ||
           head[k].is("union")) &&
          head[k + 1].id() && !keyword(head[k + 1].text)) {
        name = head[k + 1].text;
        break;
      }
  }
  scope.names[name] = DefinitionClass::TypeName;
  auto fixed_type = [&](View type) {
    bool fixed = false;
    for (auto &t : type) {
      if (DefinitionClass::fundamental(t.text) ||
          scope.kind(t.text) == DefinitionClass::ScalarType)
        fixed = true;
      else if (!t.is("static") && !t.is("constexpr") && !t.is("mutable") &&
               !t.is("inline") && !t.is("constinit") && !t.is("thread_local") &&
               !t.object_qualifier() && !t.is("*") && !t.is("&") && !t.is("&&"))
        return false;
    }
    return fixed;
  };
  auto remember = [&](View decl, bool method) {
    if (decl.empty())
      return;
    // A friend declared inside a nested class does not make the
    // enclosing declaration a friend.
    for (auto &t : decl) {
      if (t.is("{"))
        break;
      if (t.is("friend"))
        return;
    }
    // A callable can also be a field, a nested type, or an injected name
    // from a using-declaration. Exclude initializers and function bodies.
    if (decl.size() > 3 && decl[0].is("using") && decl[1].id() &&
        decl[2].is("=")) {
      scope.names[decl[1].text] = fixed_type(decl.subspan(3))
                                      ? DefinitionClass::ScalarType
                                      : DefinitionClass::TypeName;
      return;
    }
    if (method && decl.back().id() && !keyword(decl.back().text)) {
      scope.names.try_emplace(decl.back().text, DefinitionClass::Other);
      return;
    }
    if (decl.size() >= 3 && decl.front().is("typedef") && decl.back().id()) {
      scope.names[decl.back().text] =
          fixed_type(decl.subspan(1, decl.size() - 2))
              ? DefinitionClass::ScalarType
              : DefinitionClass::TypeName;
      return;
    }
    if (decl.size() >= 4 && decl.front().is("using") &&
        decl[1].is("typename") && decl.back().id()) {
      scope.names[decl.back().text] = DefinitionClass::TypeName;
      return;
    }
    if (decl.size() >= 2 && decl[1].id() && !keyword(decl[1].text) &&
        (decl.front().is("struct") || decl.front().is("class") ||
         decl.front().is("union") || decl.front().is("enum"))) {
      scope.names[decl[1].text] = DefinitionClass::TypeName;
    }
    bool first = true, scalar = false;
    for (auto part : split_argument_views(decl)) {
      size_t last = 0;
      while (last < part.size() && !part[last].is("=") && !part[last].is("{") &&
             !part[last].is(":")) {
        auto &id = part[last++];
        if (id.id() && !keyword(id.text))
          scope.names.try_emplace(id.text, DefinitionClass::Other);
      }
      while (last >= 3 && part[last - 1].is("]") &&
             part[last - 2].kind == Kind::Number && part[last - 3].is("["))
        last -= 3;
      if (!method && last >= 4 && part[last - 1].is(")") &&
          part[last - 3].is("(") && part[last - 2].id() &&
          fixed_type(part.first(last - 3))) {
        scope.names[part[last - 2].text] = DefinitionClass::ScalarValue;
        continue;
      }
      if (method || !last || !part[last - 1].id() ||
          keyword(part[last - 1].text))
        continue;
      // The declaration specifiers also apply after the first comma.
      auto prefix = part.first(last - 1);
      if (first)
        scalar = fixed_type(prefix);
      if (scalar && (first || std::ranges::all_of(prefix, [](const Token &t) {
                       return t.object_qualifier() || t.is("*") || t.is("&") ||
                              t.is("&&");
                     })))
        scope.names[part[last - 1].text] = DefinitionClass::ScalarValue;
      first = false;
    }
  };
  auto ends = StatementRange::matching(members);
  ClassContext context(def, ctx.opt.dialect.year);
  size_t start = 0, first = 0, open = 0, close = 0;
  bool conversion = false;
  for (size_t i = 0; i < members.size(); ++i) {
    auto &t = members[i];
    bool top = context.stack.size() == 1;
    if (top && t.is("operator"))
      conversion = true;
    if (top && t.is("(") &&
        (!context.stack.back().function ||
         (i >= 3 && members[i - 3].is("operator") && members[i - 2].is("(") &&
          members[i - 1].is(")")))) {
      open = i;
      if (conversion)
        context.stack.back().function = true;
    }
    bool template_head = context.stack.back().kind == Region::TemplateHead;
    context.advance(members, i, name);
    bool finish = false;
    if (template_head && context.stack.size() == 1)
      first = i + 1;
    if (top && t.is("{") && ends[i] < members.size()) {
      auto &entered = context.stack.back();
      auto inside = members.subspan(i + 1, ends[i] - i - 1);
      finish = entered.end_declaration;
      if (entered.end_declaration && open > first && close > open) {
        remember(members.subspan(first, open - first), true);
        found.functions.push_back({members.subspan(open + 1, close - open - 1),
                                   members.subspan(i, ends[i] - i + 1),
                                   members.subspan(start, first - start)});
      } else if (first < i && members[first].is("enum") &&
                 !members[first + 1].is("class") &&
                 !members[first + 1].is("struct")) {
        for (auto e : split_argument_views(inside))
          if (!e.empty() && e.front().id())
            scope.names[e.front().text] = DefinitionClass::Other;
      } else if (entered.kind == Region::Members) {
        if (i && members[i - 1].is("union")) {
          // An anonymous union contributes its fields directly to
          // the enclosing scope. A named nested class has its own.
          for (auto &field : inside)
            if (field.id() && !keyword(field.text))
              scope.names.try_emplace(field.text, DefinitionClass::Other);
        } else
          found.nested.push_back({members.subspan(start, i - start), inside});
      }
      i = ends[i];
      context.advance(members, i, name);
    }
    if (context.stack.size() != 1)
      continue;
    auto &here = context.stack.back();
    auto &last = members[i];
    if (last.is(")") && here.function && open >= first && close < open)
      close = i;
    bool access =
        last.is(":") && i &&
        (members[i - 1].is("public") || members[i - 1].is("private") ||
         members[i - 1].is("protected"));
    if (last.is(";")) {
      auto end = open > first && close > open ? open : i;
      remember(members.subspan(first, end - first), end == open);
    } else if (!access && !finish)
      continue;
    start = first = i + 1;
    open = close = 0;
    conversion = false;
  }
  return found;
}

void Parser::check_member_body(const Template &def,
                               const DefinitionClass &scope,
                               const DefinitionBody &body) const {
  vector<Tokens> forms;
  for (auto part : split_argument_views(body.parameters))
    forms.emplace_back(part.begin(), part.end());
  auto start = size_t(body.body.data() - def.body.data());
  if (body.template_head.empty()) {
    check_definition_names(def, forms, start, false, &scope);
    return;
  }
  // Template parameters belong to this member only. They can hide a
  // class alias or field and can themselves be the callee.
  auto local = scope;
  Template inner;
  size_t used = 0;
  if (parse_template_head(ctx, def, body.template_head, inner, used))
    for (auto &p : inner.params)
      local.names[p.name] =
          p.type ? DefinitionClass::TypeName : DefinitionClass::Other;
  check_definition_names(def, forms, start, false, &local);
}

void Parser::check_member_calls(const Template &def, View members) const {
  if (def.owner || def.friend_class || fn || owner || def.params.empty() ||
      std::ranges::none_of(members, [](auto &t) { return t.is("("); }))
    return;
  auto head =
      View(def.body).first(size_t(members.data() - def.body.data()) - 1);
  vector<DefinitionMembers> pending;
  pending.push_back(definition_members(def, head, members));
  while (!pending.empty()) {
    auto current = std::move(pending.back());
    pending.pop_back();
    for (auto &body : current.functions)
      check_member_body(def, current.scope, body);
    for (auto nested : current.nested) {
      auto child = definition_members(def, nested.head, nested.members);
      child.scope.bases.insert(child.scope.bases.end(),
                               current.scope.bases.begin(),
                               current.scope.bases.end());
      child.scope.unresolved_base |= current.scope.unresolved_base;
      for (auto &[id, kind] : current.scope.names)
        child.scope.names.try_emplace(id, kind);
      pending.push_back(std::move(child));
    }
  }
}

void Parser::check_external_member_calls(const Template &primary,
                                         const Template &head, size_t member,
                                         size_t body) const {
  View decl = primary.body, tokens = head.body;
  if (primary.forward || primary.owner || !body || body >= tokens.size() ||
      !tokens[body].is("{") || member >= body)
    return;
  auto params =
      member + 1 + size_t(tokens[member].is("~")) + head.conversion_type.size();
  if (params >= body || !tokens[params].is("("))
    return;
  // The outer class body ends at the last closing brace. Its head can
  // contain requires-expressions with their own brace groups.
  size_t end = decl.size();
  while (end && !decl[end - 1].is("}"))
    --end;
  if (!end)
    return;
  auto ends = StatementRange::matching(decl.first(end));
  auto first = std::ranges::find(ends, end - 1);
  if (first == ends.end())
    return;
  size_t open = size_t(first - ends.begin());
  auto close = StatementRange::matching(tokens.first(body))[params];
  if (close >= body)
    return;
  Parser lexical(ctx, {});
  lexical.ns = primary.scope;
  lexical.scopes = scopes;
  lexical.module_scope = module_scope;
  lexical.template_depth = template_depth;
  auto members = lexical.definition_members(
      primary, decl.first(open), decl.subspan(open + 1, end - open - 2));
  lexical.check_member_body(head, members.scope,
                            {tokens.subspan(params + 1, close - params - 1),
                             tokens.subspan(body),
                             {}});
}

// [temp.local] Only the injected-class-name denotes the current
// instantiation without arguments. A namespace-qualified name keeps
// its namespace binding, including in an unused member or constraint.
void Parser::check_class_template_names(const Template &def,
                                        View members) const {
  check_member_calls(def, members);
  auto name = unqualified(def.name);
  if (std::ranges::none_of(members,
                           [&](auto &t) { return t.is("::") || t.is(name); }))
    return;
  bool pending = !def.partial && !def.owner;
  bool alternatives = false;
  if (auto primary = ctx.generic.find(def.name); primary != ctx.generic.end())
    for (auto candidate : primary->second)
      if (candidate->partial || candidate->explicit_specialization)
        alternatives = true;

  ClassContext context(def, ctx.opt.dialect.year);
  // [temp.inst] An earlier specialization can supply the required
  // definition even though the primary is still incomplete. Select it
  // with the ordinary binder, including constraints and partial ordering.
  // A forward declaration alone cannot make the class complete.
  auto specialized = [&](View args, const Loc &loc) {
    Parser probe(ctx, Tokens(args.begin(), args.end()));
    probe.ns = def.scope;
    probe.scopes = def.environment;
    probe.template_depth = template_depth + 1;
    for (auto &region : context.stack) {
      probe.push();
      for (auto &local : region.names) {
        if (local.kind != Binding::Fixed)
          continue;
        auto rhs = local.spelling;
        Parser alias(ctx, Tokens(rhs.begin(), rhs.end()));
        alias.ns = probe.ns;
        alias.scopes = probe.scopes;
        alias.template_depth = probe.template_depth;
        auto type = alias.type_id(true);
        if (alias.done())
          probe.scopes.back().names[string(local.id)] = type;
      }
    }
    auto type = probe.template_type("::" + def.name, loc);
    return type->object() && type->record->complete;
  };
  for (size_t i = 0; i + 1 < members.size(); ++i) {
    auto &id = members[i];
    auto &next = members[i + 1];
    context.advance(members, i, name);
    if (!id.id() || keyword(id.text))
      continue;
    context.introduce(members, i, name);
    auto &here = context.stack.back();
    size_t start = i;
    if (start && members[start - 1].is("template"))
      --start;
    bool qualified = start && members[start - 1].is("::");
    bool explicit_id = next.is("<");
    if (qualified) {
      if (explicit_id && (!pending || !id.is(name) || here.complete_here()))
        continue;
      size_t end = start - 1;
      bool global = false;
      while (start && members[start - 1].is("::")) {
        --start;
        if (!start || !members[start - 1].id() ||
            keyword(members[start - 1].text)) {
          global = true;
          break;
        }
        --start;
      }
      if (start &&
          ((global &&
            (members[start - 1].is(">") || members[start - 1].is(">>") ||
             members[start - 1].is(")") || members[start - 1].is("]"))) ||
           members[start - 1].is(".") || members[start - 1].is("->")))
        continue;
      if (!global && context.lookup(members[start].text) != Binding::Unknown)
        continue;
      string scope;
      if (start == end)
        scope = module_prefix();
      else {
        string path;
        for (size_t k = start; k < end; ++k)
          path += members[k].text;
        auto resolved = namespace_target(path);
        if (!resolved)
          continue;
        scope = *resolved;
      }
      auto full = scope.empty() ? id.text : scope + "::" + id.text;
      if (full != def.name) {
        if (explicit_id)
          continue;
        // Use the full qualified lookup set. A namespace alias can
        // designate a namespace whose template lives in an inline
        // namespace or in a namespace nominated by a using-directive.
        auto type_template = [&](const string &path) {
          auto other = ctx.generic.find(path);
          return other != ctx.generic.end() &&
                 std::ranges::any_of(other->second, [](auto p) {
                   return p->record || p->alias;
                 });
        };
        if (!type_template(full) &&
            ((ctx.inline_namespaces.empty() && ctx.namespace_uses.empty()) ||
             namespace_paths(scope, id.text, true, type_template,
                             definition_epoch(), LookupKind::TypeOnly)
                 .empty()))
          continue;
      }
      if (!explicit_id) {
        if (needs_arguments(here, members, start, i + 1))
          diagnostic(id.loc,
                     "class template '" + id.text +
                         "' requires template arguments",
                     "E.template.argument");
        continue;
      }
    } else {
      if (!pending || here.complete_here() ||
          (start &&
           (members[start - 1].is(".") || members[start - 1].is("->"))))
        continue;
      auto binding = context.lookup(id.text);
      if (explicit_id ? (!id.is(name) || binding != Binding::Unknown)
                      : binding != Binding::Specialization)
        continue;
    }

    auto last =
        explicit_id ? context.fixed_arguments(members, i + 1, name) : i + 1;
    if (!last || !needs_definition(here, members, start, last))
      continue;
    if (alternatives) {
      View spelling;
      if (explicit_id)
        spelling = members.subspan(i, last - i);
      else
        context.lookup(id.text, &spelling);
      if (!spelling.empty() && specialized(spelling.subspan(1), id.loc))
        continue;
    }
    diagnostic(id.loc,
               "incomplete specialization of '" + def.name +
                   "' in the definition of the class template",
               "E.template.incomplete");
  }
}
} // namespace cf::front
