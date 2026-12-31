#include "front/match.hpp"
#include "front/parser.hpp"
#include "front/precedence.hpp"
#include "front/reflection.hpp"
#include "front/type_intrinsic.hpp"
#include "front/uuid.hpp"
#include <algorithm>
#include <bit>
#include <climits>

namespace cf::front {
// [dcl.type.decltype] Unparenthesized names and member accesses
// denote the declared type. Other operands use their value category.
Result<Ty> TypeSystem::decltype_of(Expr e, const Loc &loc) {
  if (!e->parenthesized && ((e->kind == N::Name && (e->lvalue || e->xvalue)) ||
                            e->kind == N::Field)) {
    auto v = e->var;
    // A simple capture still names the original entity. A reference
    // member of the closure does not make the variable a reference (and
    // copying a reference does not change its declared type either).
    while (v->owner && v->owner->lambda) {
      auto &bindings = v->owner->lambda_bindings;
      auto it = bindings.find(v->name);
      if (it == bindings.end() || it->second == v)
        break;
      v = it->second;
    }
    return v->type;
  }
  if (!e->type)
    return failure("decltype of unresolved overloaded function",
                   "E.type.decltype", loc);
  if ((!e->parenthesized && e->kind == N::Function) ||
      (!e->lvalue && !e->xvalue))
    return e->type;
  return ref(e->type, e->xvalue);
}

namespace {
// [temp.dep.type] Preserve the operand's type dependence before
// decltype replaces a dependent expression with its substituted type.
// In particular a cast can make the type independent of its operand.
bool dependent_operand(Expr value) {
  if (!value)
    return false;
  if (value->type_dependence != TypeDependence::Infer)
    return value->type_dependence == TypeDependence::Dependent;
  if (value->kind == N::Name && value->var) {
    auto &var = *value->var;
    return !var.nondependent_type &&
           (var.storage == Storage::Parameter || var.storage == Storage::Local);
  }
  return std::ranges::any_of(value->children, dependent_operand);
}
} // namespace

Ty Parser::decltype_specifier(bool *dependent) {
  need("decltype");
  Ty t = nullptr;
  need("(");
  if (is("auto") && is(")", 1)) {
    pop();
    t = ty.decltype_auto;
  } else {
    ++unevaluated;
    Expr e = undeduced_address(expression());
    --unevaluated;
    t = require_input(ty.decltype_of(e, e->loc));
    if (dependent)
      *dependent = definition_epoch() && dependent_operand(e);
  }
  need(")");
  return t;
}

int Parser::alignment_specifier(const Loc &loc) {
  // [dcl.align] A template-id at the start of the operand does not
  // distinguish a nested type from a static member or a function call.
  need("(");
  uint64_t alignment;
  if (auto type = enclosed_type()) {
    if (type->ref())
      type = type->elem;
    while (type->array())
      type = type->elem;
    complete_class(type, loc);
    if (type->incomplete())
      diagnostic(loc, "alignas requires a complete object type",
                 "E.align.operand");
    alignment = type->align();
  } else {
    auto operand = expression(3);
    if (operand->type && operand->type->object())
      if (auto method = conversion_function(operand, nullptr, false,
                                            IntegralContext::Alignment))
        operand = invoke(method, {}, operand, operand->loc);
    auto result = operand->type;
    if (!result ||
        (!result->integral() && !(result->k == K::Enum && !result->scoped)))
      diagnostic(loc, "alignas requires an integral constant expression",
                 "E.align.operand");
    alignment = constant(ctx, operand);
  }
  need(")");
  if (alignment && (!std::has_single_bit(alignment) || alignment > 4096))
    diagnostic(loc, "unsupported alignment");
  return int(alignment);
}

bool Parser::special_member_declspec() const {
  return is("__declspec") && ctx.opt.target.windows_x64() &&
         (is("dllimport", 2) || is("dllexport", 2) || is("deprecated", 2));
}
void Parser::windows_declspec(Spec &spec, bool class_head, bool dependent) {
  need("__declspec");
  need("(");
  for (;;) {
    auto attr = identifier();
    if (attr.is("align")) {
      spec.aligned = true;
      if (dependent)
        group("(", ")");
      else {
        int alignment = alignment_specifier(attr.loc);
        if (!alignment)
          diagnostic(attr.loc, "align requires a positive power of two",
                     "E.windows.declspec");
        spec.align = std::max(spec.align, alignment);
      }
    } else if (attr.is("uuid") && ctx.opt.ms_extensions) {
      need("(");
      string text;
      while (peek().kind == Kind::String) {
        auto part = decode(pop(), ctx.opt.dialect);
        if (!part.prefix.empty() || !part.suffix.empty())
          diagnostic(attr.loc, "expected an ordinary UUID string",
                     "E.windows.uuid");
        text += part.bytes;
      }
      need(")");
      auto uuid = windows_uuid(text);
      if (!uuid)
        diagnostic(attr.loc, "malformed UUID", "E.windows.uuid");
      // A decl-specifier on a variable or typedef is checked but does
      // not give the underlying type an identifier (e.g. OLE_HANDLE).
      if (class_head) {
        if (!spec.uuid.empty() && spec.uuid != *uuid)
          diagnostic(attr.loc, "conflicting UUIDs", "E.windows.uuid");
        spec.uuid = *uuid;
      }
    } else if (attr.is("dllimport") || attr.is("dllexport")) {
      auto dll = attr.is("dllimport") ? DllStorage::Import : DllStorage::Export;
      if (spec.dll != DllStorage::None && spec.dll != dll)
        diagnostic(attr.loc, "conflicting DLL linkage", "E.windows.dll");
      spec.dll = dll;
    } else if (attr.is("deprecated")) {
      // Like [[deprecated]], this attribute does not change the type or
      // calling convention. MSVC allows an optional string message.
      if (take("(")) {
        if (peek().kind != Kind::String)
          diagnostic(peek().loc, "expected a deprecation message",
                     "E.windows.declspec");
        string prefix;
        while (peek().kind == Kind::String) {
          auto literal = pop();
          auto part = decode(literal, ctx.opt.dialect);
          if (prefix.empty())
            prefix = part.prefix;
          if (!part.suffix.empty() ||
              (!part.prefix.empty() && prefix != part.prefix))
            diagnostic(literal.loc, "invalid deprecation message",
                       "E.windows.declspec");
        }
        if (!take(")"))
          diagnostic(peek().loc, "expected a single deprecation message",
                     "E.windows.declspec");
      }
    } else if (class_head && attr.is("intrin_type"))
      spec.intrin_type = true;
    else if (class_head && attr.is("novtable"))
      spec.novtable = true;
    else if (class_head)
      diagnostic(attr.loc, "unsupported class attribute '" + attr.text + "'",
                 "E.windows.declspec");
    else if (attr.is("thread")) {
      if (spec.thread_storage)
        diagnostic(attr.loc, "duplicate thread storage", "E.decl.thread");
      spec.thread_storage = true;
    } else if (attr.is("selectany"))
      spec.attrs.select_any = attr.loc;
    else if (attr.is("noreturn"))
      spec.attrs.no_return = attr.loc;
    else if (attr.is("noinline"))
      spec.attrs.no_inline = attr.loc;
    else if (attr.is("allocator") && ctx.opt.ms_extensions)
      // An ETW profiling annotation. It does not change the function type.
      spec.attrs.allocator = attr.loc;
    else if (attr.is("noalias") && ctx.opt.ms_extensions)
      // Describes memory effects of a call, not the function type or
      // the aliasing of the returned pointer. No optimizer assumption yet.
      spec.attrs.no_alias = attr.loc;
    else if (attr.is("restrict") && ctx.opt.ms_extensions)
      // A promise about aliases of the returned object. Keep checking
      // its target without using it to reorder loads or stores.
      spec.attrs.restrict_result = attr.loc;
    else
      diagnostic(attr.loc, "unsupported __declspec '" + attr.text + "'",
                 "E.windows.declspec");
    if (take(")"))
      return;
    take(",");
  }
}

Ty Parser::specifiers(Spec &spec, SpecifierUse use, bool name_only,
                      LookupKind kind) {
  Depth guard(*this);
  bool ambiguous =
      use == SpecifierUse::BlockDeclaration || use == SpecifierUse::Operand;
  if (use == SpecifierUse::BlockDeclaration)
    use = SpecifierUse::Declaration;
  bool c = false, v = false, u = false, sg = false, us = false;
  bool sized = false;
  int longs = 0, shorts = 0;
  Ty t = nullptr;
  auto loc = peek().loc;
  for (;;) {
    if (use == SpecifierUse::Declaration &&
        (is("__attribute__") || is("__attribute")) &&
        (is("format", 3) || is("__format__", 3) || is("noinline", 3) ||
         is("__noinline__", 3)))
      attributes(&spec.attrs);
    else
      attributes();
    if (is("__declspec") && ctx.opt.target.windows_x64()) {
      if (use != SpecifierUse::Declaration)
        diagnostic(peek().loc, "__declspec requires a declaration",
                   "E.windows.declspec");
      windows_declspec(spec);
      continue;
    }
    if (take("const")) {
      c = true;
      continue;
    }
    if (take("volatile")) {
      v = true;
      continue;
    }
    if (ctx.opt.target.windows_x64() && take("__unaligned")) {
      u = true;
      continue;
    }
    if (use == SpecifierUse::Alias &&
        (is("constexpr") || is("consteval") || is("constinit") ||
         is("extern") || is("inline") || is("virtual") || is("static") ||
         is("friend") || is("explicit")))
      diagnostic(peek().loc,
                 "expected a type specifier in an alias-declaration",
                 "E.alias.specifier");
    if (take("constexpr")) {
      spec.constant = true;
      continue;
    }
    if (take("consteval")) {
      spec.immediate = true;
      continue;
    }
    if (take("constinit")) {
      spec.init = true;
      continue;
    }
    if (is("thread_local")) {
      if (use != SpecifierUse::Declaration || spec.thread_storage)
        diagnostic(peek().loc, "invalid thread_local specifier",
                   "E.decl.thread");
      pop();
      spec.thread_storage = true;
      continue;
    }
    if (take("extern")) {
      spec.external = true;
      continue;
    }
    if (take("inline")) {
      spec.inline_decl = true;
      continue;
    }
    if (take("virtual")) {
      spec.is_virtual = true;
      continue;
    }
    if (take("static")) {
      spec.is_static = true;
      continue;
    }
    if (is("mutable")) {
      if (spec.mutable_field)
        diagnostic(peek().loc, "duplicate mutable specifier", "E.decl.mutable");
      pop();
      spec.mutable_field = true;
      continue;
    }
    if (take("friend")) {
      spec.friend_decl = true;
      continue;
    }
    if (take("explicit")) {
      spec.explicit_ctor = true;
      if (take("(")) {
        spec.explicit_ctor = constant_condition(expression());
        need(")");
      }
      continue;
    }
    if (spec.aligned && is("typedef"))
      diagnostic(loc, "alignas cannot apply to a typedef", "E.align.target");
    if (is("alignas")) {
      spec.aligned = true;
      auto at = pop().loc;
      spec.align = std::max(spec.align, alignment_specifier(at));
      continue;
    }
    if (take("signed")) {
      if (sg)
        error("duplicate signed specifier");
      sg = true;
      continue;
    }
    if (take("unsigned")) {
      if (us)
        error("duplicate unsigned specifier");
      us = true;
      continue;
    }
    if (take("long")) {
      ++longs;
      continue;
    }
    if (take("short")) {
      ++shorts;
      continue;
    }
    if (t)
      break;
    if (auto integer = ty.sized_integer(peek().text)) {
      t = integer;
      sized = true;
      ++pos;
      continue;
    }
    if (is("int") || is("char") || is("double")) {
      t = ty.builtins.at(pop().text);
      continue;
    }
    if (sg || us || longs || shorts)
      break;
    if (is("struct") || is("class") || is("union")) {
      t = record(use);
      continue;
    }
    if (is("enum")) {
      t = enumeration(use);
      continue;
    }
    if (type_transform(peek()) && is("(", 1)) {
      t = transform();
      continue;
    }
    if (is("decltype") && !followed_by_scope()) {
      t = decltype_specifier();
      continue;
    }
    if (auto it = ty.builtins.find(peek().text); it != ty.builtins.end()) {
      t = it->second;
      ++pos;
      continue;
    }
    bool explicit_type = take("typename");
    auto where = peek().loc;
    if (is("[:") && !followed_by_scope()) {
      t = splice_type();
      continue;
    }
    string name;
    MemberId component;
    size_t first = pos;
    if (is("template") && is("[:", 1)) {
      ++pos;
      auto base = splice_type();
      if (!is("::")) {
        t = base;
        continue;
      }
      if (base->object())
        complete_class(base, where);
      need("::");
      take("template");
      name = qualified_id(false, nullptr, nullptr, nullptr, 0,
                          "::" + base->plain->name);
    } else {
      if (!peek().id() && !is("::") && !is("[:"))
        error("expected a type");
      auto context = explicit_type ? IdContext::Typename : IdContext::Type;
      name = qualified_id(false, nullptr, &component, nullptr, 0, {}, context);
      if (component.template_keyword && !is("<") &&
          type_templates(name, where, kind).empty())
        diagnostic(where, "'template' requires a class or alias template",
                   "E.template");
    }
    if (concept_name(name)) {
      if (is("<"))
        template_args();
      if (!is("auto") && !(is("decltype") && is("(", 1) && is("auto", 2)))
        diagnostic(where, "expected placeholder after type-constraint",
                   "E.constraint.placeholder");
      spec.type_constraint =
          Tokens(tokens.begin() + first, tokens.begin() + pos);
      continue;
    }
    // Access checking must repeat lookup in the same context. Distinct
    // injected base names can denote one primary template [temp.local].
    bool as_template = is("<");
    t = as_template ? template_type(name, where, name_only, kind)
                    : lookup_type(name, false, &where, kind);
    if (t)
      require_type_access(name, where, as_template);
    if (!t)
      if (auto candidates = type_templates(name, where, kind);
          !candidates.empty())
        t = candidates.front()->placeholder(ty);
    if (!t)
      diagnostic(where, "unknown type '" + name + "'", "E.lookup.type");
    // An expression can start with the same qualified-id as a cast.
    // Resolve its terminal name before diagnosing missing disambiguators
    // so failed lookup can still participate in substitution failure.
    if (component.dependent_qualifier && !explicit_type) {
      if (as_template && !component.template_keyword &&
          (ambiguous || ctx.opt.dialect.year == 20))
        diagnostic(where,
                   "use 'template' before dependent template name '" +
                       unqualified(name) + "'",
                   "E.template.prefix");
      if (ambiguous)
        diagnostic(where, "use 'typename' before dependent type name",
                   "E.template.typename");
    }
  }
  if (!t)
    t = ty[K::Int];
  if (use == SpecifierUse::Alias && t->k == K::Deduced)
    diagnostic(loc, "an alias needs a template argument list",
               "E.alias.placeholder");
  if ((us && sg) || longs > 2 || shorts > 1 || (longs && shorts) ||
      (sized && (longs || shorts)))
    diagnostic(loc, "conflicting type specifiers");
  if (sg || us || longs || shorts) {
    if (t->k == K::Double && longs == 1 && !us && !sg && !shorts)
      t = ty[K::LongDouble];
    else if (t->k == K::Char && !longs && !shorts)
      t = ty[us ? K::UChar : K::SChar];
    else if (sized)
      t = us ? ty.unsigned_of(t) : t;
    else if (t->k == K::Int) {
      t = ty[longs == 2 ? K::LLong
             : longs    ? K::Long
             : shorts   ? K::Short
                        : K::Int];
      if (us)
        t = ty.unsigned_of(t);
    } else
      diagnostic(loc, "invalid specifiers for '" + t->name + "'");
  }
  if (spec.immediate && spec.constant)
    diagnostic(loc, "consteval and constexpr cannot be combined");
  if (spec.is_static && spec.external)
    diagnostic(loc, "static and extern cannot be combined");
  if (!name_only)
    complete_class(t, loc);
  return ty.qualify(t, c, v, u);
}
Ty Parser::pointer_ops(Ty t) {
  while (is("*") || is("&") || is("&&") || starts_member_pointer()) {
    Record *member_of = nullptr;
    if (!is("*") && !is("&") && !is("&&")) {
      auto loc = peek().loc;
      auto name = qualified_id();
      auto type = lookup_type(name, false, nullptr, LookupKind::TypeOnly);
      if (!type || !type->object() || t->k == K::Void || t->ref())
        diagnostic(loc, "invalid pointer-to-member type", "E.member.type");
      member_of = type->record;
      need("::");
    }
    auto op = pop();
    auto kind = op.is("*") ? K::Ptr : op.is("&") ? K::Ref : K::RRef;
    t = member_of ? ty.member(member_of, t)
                  : require_input(ty.indirect(t, kind, op.loc));
    if (kind == K::Ptr) {
      attributes();
      while (is("const") || is("volatile") ||
             (ctx.opt.target.windows_x64() &&
              (is("__restrict") || is("__unaligned")))) {
        auto q = pop();
        if (!q.is("__restrict"))
          t = ty.qualify(t, q.is("const"), q.is("volatile"),
                         q.is("__unaligned"));
      }
    }
  }
  return t;
}
Ty Parser::type_id(bool name_only, SpecifierUse use) {
  Spec spec;
  auto loc = peek().loc;
  auto type = declarator(specifiers(spec, use, true), false, true).type;
  if (spec.aligned)
    diagnostic(loc, "alignas cannot apply to a type-id", "E.align.target");
  if (spec.mutable_field)
    diagnostic(loc, "mutable in a type-id", "E.decl.mutable");
  // A trailing return type may have resolved the leading auto.
  if (use == SpecifierUse::Alias && type->placeholder())
    diagnostic(loc, "an alias cannot have a deduced type",
               "E.alias.placeholder");
  if (!name_only)
    complete_class(type, loc);
  return type;
}
Vars Parser::parameters(bool &variadic, bool type_only) {
  Vars params;
  if (take(")"))
    return params;
  // [basic.scope.param] Names are visible in subsequent declarators
  // and unevaluated default-argument operands. This scope is local to
  // the parameter-clause, including nested function declarators.
  auto outer = std::exchange(annotations, {});
  push();
  auto opening = pos - 1;
  for (;;) {
    if (take("...")) {
      variadic = true;
      need(")");
      break;
    }
    auto start = peek().loc;
    Spec spec;
    attributes(&spec.attrs);
    spec.attrs.check(DeclTarget::Automatic);
    auto first = pos;
    bool object = take("this");
    if (object) {
      since(23, start, "explicit object parameter");
      if (!params.empty())
        diagnostic(start, "an explicit object parameter must be first",
                   "E.object.position");
    }
    Ty base = specifiers(
        spec, type_only ? SpecifierUse::Type : SpecifierUse::Operand, true);
    if (base->plain == ty.decltype_auto)
      diagnostic(start, "decltype(auto) cannot declare a function parameter",
                 "E.template.placeholder");
    auto d = declarator(base, true);
    if (spec.aligned)
      diagnostic(start, "alignas cannot apply to a function parameter",
                 "E.align.target");
    if (spec.mutable_field)
      diagnostic(start, "mutable parameter", "E.decl.mutable");
    if (object && (is("=") || is("...")))
      diagnostic(start,
                 "an explicit object parameter cannot have a default argument "
                 "or be a pack",
                 "E.object.parameter");
    // [dcl.fct] A single unnamed non-dependent void parameter is an
    // empty list, including when its type is spelled with a typedef.
    if (d.type->k == K::Void) {
      if (d.type == ty[K::Void] && !object && params.empty() &&
          d.name.empty() && is(")") &&
          !TemplateMatch::substituted_void(
              *this, std::span(tokens).subspan(first, pos - first))) {
        ++pos;
        break;
      }
      diagnostic(d.loc, "parameter cannot have type void");
    }
    if (d.type->qualified_function())
      diagnostic(d.loc, "parameter cannot be a qualified function type",
                 "E.type.function");
    if (d.type->array() || d.type->k == K::Fn)
      d.type = ty.decay(d.type);
    auto v = ctx.variable(d.name, d.type, d.loc, Storage::Parameter);
    v->indeterminate = spec.attrs.indeterminate || d.attrs.indeterminate;
    if (!annotations.empty())
      reflections(ctx).parameter_annotations[v] =
          std::exchange(annotations, {});
    v->object_parameter = object;
    if (definition_epoch() && !owner && !friend_class)
      v->nondependent_type = fixed_type_tokens(first, pos);
    declare(v);
    params.push_back(v);
    if (v->type->placeholder()) {
      // Parse the rest with the invented parameters in scope. Both
      // later declarators and defaults can depend on this parameter.
      pos = opening;
      group("(", ")");
      break;
    }
    if (take("=")) {
      // [class.mem.general] A default argument is a complete-class
      // context. [temp.inst] An unused default is not instantiated
      // with the signature of a function specialization.
      auto record = owner ? owner : friend_class;
      if (!specialization.empty() || (record && !record->complete))
        save_default(v, true);
      else
        parameter_default(v, v->loc);
    }
    if (take(")"))
      break;
    if (!is("..."))
      need(",");
  }
  leave();
  annotations = std::move(outer);
  return params;
}
bool Declarator::matches_parameters(const Function &candidate) const {
  return candidate.variadic == variadic &&
         std::ranges::equal(candidate.params, params, [](auto a, auto b) {
           return a->type->plain == b->type->plain;
         });
}

// [dcl.meaning] A qualified declarator must correspond to a declaration
// nominable in the designated namespace. Using-declarations do not make
// their referents members. Inline namespaces can supply the actual owner.
void Parser::match_namespace_declarator(Declarator &d) const {
  auto id = unqualified(d.name);
  std::optional<string> found;
  for (auto &space : inline_namespace_set(*d.target_namespace)) {
    auto path = space.empty() ? id : space + "::" + id;
    if (hidden_header_name(path))
      continue;
    if (d.function) {
      auto it = ctx.overloads.find(path);
      if (it == ctx.overloads.end() ||
          std::ranges::none_of(it->second, [&](auto prior) {
            return prior->name == path && !prior->owner &&
                   !prior->instantiated && !prior->block_only &&
                   d.matches_parameters(*prior);
          }))
        continue;
    } else {
      auto it = ctx.globals.find(path);
      if (it == ctx.globals.end() || it->second->name != path ||
          it->second->owner)
        continue;
    }
    if (found && *found != space)
      diagnostic(d.loc, "multiple target namespaces for '" + d.name + "'",
                 "E.namespace.definition");
    found = space;
  }
  if (!found)
    diagnostic(d.loc, "no matching namespace declaration for '" + d.name + "'",
               "E.namespace.definition");
  d.name = "::" + (found->empty() ? id : *found + "::" + id);
  d.target_namespace = std::move(found);
}

bool Parser::parameter_clause(const Template *head) {
  bool windows = ctx.opt.target.windows_x64();
  auto starts_type = [&] {
    if (!head)
      return decl_start(true);
    // [dcl.ambig.res] During signature capture a dependent name may
    // still introduce a parameter type. Only rule out declarations
    // for known values and unambiguous expression starters.
    if (is("true") || is("false") || is("nullptr") || is("sizeof") ||
        is("alignof") || is("static_cast") || is("dynamic_cast") ||
        is("reinterpret_cast") || is("const_cast") || is("noexcept") ||
        is("requires") || is("new") || is("delete"))
      return false;
    if (!peek().id())
      return is("::") || is("[:") || (is("[") && is("[", 1));
    for (auto &param : head->params)
      if (is(param.name))
        return param.type;
    return keyword(peek().text) || is("::", 1) || is("<", 1) ||
           !lookup(peek().text);
  };
  if (is("mutable") || is("thread_local") || is("alignas") ||
      (is("[") && is("[", 1)))
    return true;
  if (is("this")) {
    ++pos;
    bool type = head ? starts_type() : type_start();
    --pos;
    return type;
  }
  if (!starts_type())
    return false;
  // A type-specifier at the start of a direct initializer can begin
  // a functional conversion. Look through qualified and template names
  // for tokens that rule out a parameter declaration ([dcl.ambig.res]).
  auto parameter_start = [&](size_t offset) {
    auto saved = pos;
    pos += offset;
    bool possible = starts_type() || is("...") || is("this") || is("alignas") ||
                    (is("[") && is("[", 1));
    pos = saved;
    return possible;
  };
  // A binary or postfix operation on a functional conversion
  // excludes a declaration. A single '=' can instead introduce a
  // default argument, and '&' or '&&' can end a function declarator.
  auto operation = [&](size_t at) {
    const auto &op = peek(at);
    if (op.is("&") || op.is("&&")) {
      const auto &next = peek(at + 1);
      if (next.is(",") || next.is(")") || next.is("noexcept") || next.is("[") ||
          next.is("=") || next.is("->"))
        return false;
    }
    return (!op.is("=") && precedence(op.text) >= 2) || op.is(".") ||
           op.is("++") || op.is("--");
  };
  // A nested functional conversion can rule out a declaration just
  // as the outer one can. Scan declarator groups without recursing,
  // but keep non-declarator operands (e.g. decltype) opaque.
  vector<char> placeholders;
  bool placeholder = false;
  int angles = 0, brackets = 0;
  for (size_t i = 0; pos + i < tokens.size(); ++i) {
    const auto &t = peek(i);
    if (!angles && !brackets && t.is("auto"))
      placeholder = true;
    if (t.is("(")) {
      if (angles || brackets || !i || peek(i - 1).is("decltype") ||
          peek(i - 1).is("alignas") || peek(i - 1).is("noexcept") ||
          type_transform(peek(i - 1))) {
        size_t depth = 1;
        while (depth && pos + ++i < tokens.size()) {
          if (peek(i).is("("))
            ++depth;
          else if (peek(i).is(")"))
            --depth;
        }
        continue;
      }
        const auto &next = peek(i + 1);
        // T(a,b) can declare a parameter of function type only
        // when a itself starts a parameter declaration. T(a)
        // remains ambiguous and must keep its declaration reading.
        size_t name = i + 1;
        if (windows && peek(name).is("__vectorcall"))
          ++name;
        while (peek(name).is("*") || peek(name).is("&"))
          ++name;
        // In R (Box<T>::*p)() the '<' belongs to the class name of
        // the ptr-operator. Probing Box<T>:: as a type loses the '*'.
        // U(f(x)) can declare a function parameter f only when (x)
        // can be its parameter clause. If f denotes a type instead,
        // (x) may be a parenthesized declarator of that type.
        size_t after = name + size_t(peek(name).is("::"));
        while (peek(after).id() && peek(after + 1).is("::"))
          after += 2;
        if (peek(after).id() &&
            (peek(after + 1).is(",") || operation(after + 1) ||
             peek(after + 1).is("->") ||
             (peek(after + 1).is("(") && !peek(after + 2).is(")") &&
              !parameter_start(after + 2))) &&
            !starts_member_pointer(name) && !parameter_start(name))
          return false;
        if (next.kind == Kind::Number || next.kind == Kind::String ||
            next.kind == Kind::Character || next.is("true") ||
            next.is("false") || next.is("nullptr") || next.is("{") ||
            next.is("-") || next.is("+") || next.is("!") || next.is("~") ||
            next.is("sizeof") || next.is("alignof") || next.is("noexcept") ||
            next.is("this") || next.is("static_cast") ||
            next.is("reinterpret_cast") || next.is("const_cast") ||
            next.is("dynamic_cast"))
          return false;
        placeholders.push_back(placeholder);
        placeholder = false;
    } else if (t.is(")")) {
      if (placeholders.empty())
        break;
      placeholder = placeholders.back();
      placeholders.pop_back();
      const auto &next = peek(i + 1);
      if (operation(i + 1) || (!placeholder && next.is("->")) ||
          (next.is("(") && !peek(i + 2).is(")") && !parameter_start(i + 2)) ||
          next.kind == Kind::Number || next.kind == Kind::Character ||
          next.kind == Kind::String)
        return false;
    } else {
      if (t.is("["))
        ++brackets;
      if (t.is("]"))
        --brackets;
      if (!brackets) {
        if (t.is("<"))
          ++angles;
        else if (t.is(">") || t.is(">>"))
          angles -= t.is(">") ? 1 : 2;
        else if (!angles && t.is("{"))
          return false;
        // The entire clause must be a possible declaration. In
        // T x(U(a), n) a value n disambiguates U(a) as a conversion.
        else if (!angles && t.is(",")) {
          if (!parameter_start(i + 1))
            return false;
          placeholder = false;
        } else if (!angles && (t.is("=") || t.is(";")))
          break;
      }
    }
  }
  return true;
}

Declarator Parser::declarator(Ty base, bool parameter, bool abstract,
                              DeclaratorUse use) {
  const bool typedef_decl = use == DeclaratorUse::Typedef;
  Depth guard(*this);
  Declarator d;
  d.loc = peek().loc;
  d.type = pointer_ops(base);
  bool windows = ctx.opt.target.windows_x64();
  bool vector_call = false;
  while (windows && take("__vectorcall"))
    vector_call = true;
  if (parameter && d.type->placeholder())
    take("...");
  // Parentheses around just the identifier do not change how a
  // following initializer, parameter list or array bound is parsed.
  // Parse T(x)(42) just like T x(42), not as a pointer to a function.
  size_t wrappers = 0;
  if (!abstract) {
    while (is("(", wrappers))
      ++wrappers;
    if (wrappers) {
      size_t next = wrappers;
      if (is("::", next))
        ++next;
      while (peek(next).id() && is("::", next + 1))
        next += 2;
      if (!peek(next).id() || (windows && is("__vectorcall", next)))
        wrappers = 0;
      for (size_t i = 0; i < wrappers; ++i)
        if (!is(")", next + 1 + i))
          wrappers = 0;
      // Only a non-type name can be a parenthesized parameter name.
      // Preserve the function-type interpretation of R (T) for a type T.
      if (parameter && wrappers) {
        pos += wrappers;
        bool type = type_start();
        pos -= wrappers;
        if (type)
          wrappers = 0;
      }
    }
  }
  // An inner identifier may carry a function or array suffix even
  // inside a parameter declaration. Preserve the function type if the
  // identifier can supply the type of its first parameter.
  bool grouped_id =
      !abstract && is("(") && peek(1).id() && (is("(", 2) || is("[", 2));
  if (grouped_id && parameter) {
    ++pos;
    grouped_id = !type_start();
    --pos;
  }
  bool paren =
      !wrappers && is("(") &&
      (is("*", 1) || is("&", 1) || is("&&", 1) || starts_member_pointer(1) ||
       (windows && is("__vectorcall", 1)) || is("(", 1) || grouped_id);
  size_t open = pos;
  pos += wrappers;
  if (paren) {
    // In R (__vectorcall *p)(T) the convention qualifies the function
    // formed here, before the inner pointer declarator is replayed.
    if (windows && is("__vectorcall", 1)) {
      vector_call = true;
      ++open;
    }
    group("(", ")");
  } else if (!abstract && (peek().id() || is("::"))) {
    d.loc = peek().loc;
    Qualifier qualifier;
    d.name = qualified_id(true, nullptr, nullptr, &qualifier, 0, {},
                          IdContext::Declarator);
    if (qualifier.type && !qualifier.type->object())
      diagnostic(d.loc,
                 "a declarator qualifier must denote a class or namespace",
                 "E.member.definition");
    if (friend_class && !parameter && is("<"))
      d.friend_args = template_args();
    if (!parameter && !owner && !friend_class && !fn && !typedef_decl &&
        specialization.empty() && !written_specialization &&
        (!qualifier.spelling.empty() || d.name.starts_with("::"))) {
      if (qualifier.type) {
        if (!encloses_namespace(qualifier.type->plain->name))
          diagnostic(d.loc, "definition outside an enclosing namespace",
                     "E.member.definition");
      } else {
        // A leading :: alone still designates a namespace. Keep
        // its empty name engaged through declaration matching.
        auto space = qualifier.spelling.empty()
                         ? std::optional<string>(module_prefix())
                         : namespace_target(scope_of(d.name), d.loc);
        if (!space || !encloses_namespace(*space))
          diagnostic(d.loc,
                     "expected an enclosed namespace for '" + d.name + "'",
                     "E.namespace.definition");
        d.target_namespace = std::move(space);
      }
    }
  } else if (!abstract && !parameter)
    error("expected a declarator");
  pos += wrappers;

  DeclaratorScope suffix(ns, d);
  auto previous = owner;
  if (!owner && !d.target_namespace && d.name.contains("::"))
    if (auto scope =
            lookup_type(scope_of(d.name), false, nullptr, LookupKind::TypeOnly);
        scope && scope->object())
      owner = scope->record;
  attributes(d.name.empty() ? nullptr : &d.attrs);
  if (parameter)
    d.attrs.check(DeclTarget::Automatic);
  vector<int> bounds;
  while (take("[")) {
    if (take("]"))
      bounds.push_back(0);
    else {
      auto n = constant(ctx, expression());
      // Microsoft headers also spell the outermost trailing bound [0].
      // Keep ordinary zero-sized objects and inner bounds ill-formed.
      bool tail = ctx.opt.ms_extensions && use == DeclaratorUse::Field &&
                  bounds.empty() && !paren;
      if ((!n && !tail) || n > INT_MAX)
        diagnostic(d.loc, "array bound must be positive and representable");
      bounds.push_back(int(n));
      need("]");
    }
    attributes(use == DeclaratorUse::Field ? &d.attrs : nullptr);
  }
  for (auto it = bounds.rbegin(); it != bounds.rend(); ++it)
    d.type = ty.array(d.type, *it, d.loc);
  if (is("(")) {
    ++pos;
    if (abstract || (is(")") && !tokens[pos - 1].pack_initializer) ||
        is("...") || parameter_clause()) {
      d.function = true;
      d.params = parameters(d.variadic,
                            owner || friend_class || d.name.contains("::"));
      d.vector_call = std::exchange(vector_call, false);
      if (d.vector_call && d.variadic)
        diagnostic(d.loc, "__vectorcall requires a fixed parameter list",
                   "E.windows.vectorcall");
      // A typedef declares the function type, not the function. Form its
      // signature as for a type-id, including noexcept and cv/ref qualifiers.
      if (abstract || parameter || paren || typedef_decl) {
        if (!d.params.empty() && d.params.front()->object_parameter)
          diagnostic(d.loc,
                     "explicit object parameter requires a member function",
                     "E.object.context");
        Types params;
        for (auto v : d.params) {
          if (v->type->placeholder())
            diagnostic(v->loc, "placeholder parameter in a function type",
                       "E.template.placeholder");
          if (v->has_initializer())
            diagnostic(v->loc,
                       "a function type cannot specify default arguments",
                       "E.param.default");
          params.push_back(v->type->plain);
        }
        bool c = false, v = false;
        while (is("const") || is("volatile")) {
          auto qualifier = pop();
          auto &cv = qualifier.is("const") ? c : v;
          if (cv)
            diagnostic(qualifier.loc, "duplicate function cv-qualifier",
                       "E.class.cv");
          cv = true;
        }
        auto ref = take("&") ? K::Ref : take("&&") ? K::RRef : K::Void;
        // Parameter names in a function type are visible through the
        // exception specification and trailing return type.
        bool scoped = is("noexcept") || is("->");
        if (scoped) {
          push();
          for (auto v : d.params)
            declare(v);
        }
        bool no_throw = take("noexcept");
        if (no_throw && take("(")) {
          no_throw = constant_condition(expression());
          need(")");
        }
        if (take("->")) {
          if (d.type != ty[K::Auto])
            diagnostic(d.loc, "trailing return type requires auto");
          d.type = type_id(true);
        }
        if (scoped)
          leave();
        if (d.type->k == K::Fn || d.type->array())
          diagnostic(d.loc, "invalid function return type", "E.type.function");
        if (typedef_decl && d.type->placeholder())
          diagnostic(d.loc, "a function type cannot have a deduced return type",
                     "E.template.placeholder");
        d.type =
            ty.signature(ty.function(d.type, params, d.variadic, d.vector_call),
                         c, v, ref, no_throw);
        d.function = false;
        d.vector_call = false;
      }
    } else
      --pos;
  }
  if (vector_call) {
    if (d.type->k != K::Fn || d.type->variadic)
      diagnostic(d.loc, "__vectorcall requires a function declarator",
                 "E.windows.vectorcall");
    auto fn_type = d.type;
    d.type =
        ty.signature(ty.function(fn_type->elem, fn_type->params, false, true),
                     fn_type->function_const, fn_type->function_volatile,
                     fn_type->function_ref, fn_type->no_throw);
  }
  owner = previous;
  if (paren) {
    size_t resume = pos;
    pos = open + 1;
    d = declarator(d.type, parameter, abstract, use);
    need(")");
    pos = resume;
  }
  return d;
}
Ty Parser::deduce_variable(Ty pattern, Expr &init, bool direct, Ty &replacement,
                           const Loc &loc) {
  if (!pattern->placeholder())
    return pattern;
  // Direct-list deduction uses the single initializer-clause. Copy-list
  // deduction keeps the list so deduce() can match initializer_list<U>.
  if (init && init->kind == N::Init && !init->type &&
      (direct || pattern == ty.decltype_auto)) {
    if (pattern == ty.decltype_auto || init->children.size() != 1 ||
        !init->arg()->type)
      diagnostic(loc, "cannot deduce auto from this braced list");
    init = init->arg();
  }
  auto type = deduce(pattern, init, loc);
  check_placeholder(replacement, pattern, type, loc);
  return type;
}

Ty Parser::deduce(Ty pattern, Expr init, const Loc &loc) {
  if (pattern->k == K::Deduced)
    return deduce_class(pattern, init, loc);
  if (!pattern->placeholder())
    return pattern;
  auto base = pattern;
  while (base->k != K::Auto)
    base = base->elem;
  if (pattern != ty.decltype_auto && base->plain == ty.decltype_auto)
    diagnostic(loc, "decltype(auto) must be the entire declared type",
               "E.deduction.decltype");
  init = undeduced_address(init);
  if (pattern == ty.decltype_auto) {
    if (!init || !init->type)
      diagnostic(loc, "decltype(auto) requires an expression",
                 "E.deduction.decltype");
    return require_input(ty.decltype_of(init, loc));
  }
  if (init && init->kind == N::Init && !init->type) {
    // [dcl.type.auto.deduct, temp.deduct.call] Deduce initializer_list<U>
    // from the typed clauses. Nested lists and unresolved overload sets
    // are non-deduced contexts for U. Initialization checks them once the
    // other clauses have supplied a common element type.
    if ((pattern->ref() ? pattern->elem : pattern) != base ||
        init->children.empty())
      diagnostic(loc, "cannot deduce auto from this braced list",
                 "E.deduction.list");
    Ty element = nullptr;
    for (auto item : init->children) {
      item = undeduced_address(item);
      if (!item->type &&
          (item->kind == N::Init || item->kind == N::Function ||
           item->kind == N::Address || item->kind == N::MemberAddress))
        continue;
      if (!item->type || item->type->k == K::Void)
        diagnostic(item->loc, "cannot deduce an initializer list element type",
                   "E.deduction.list");
      auto next = ty.decay(item->type);
      if (element && element != next)
        diagnostic(item->loc, "conflicting initializer list element types",
                   "E.deduction.list");
      element = next;
    }
    if (!element)
      diagnostic(loc, "cannot deduce an initializer list element type",
                 "E.deduction.list");
    if (!ctx.generic.contains("std::initializer_list"))
      diagnostic(loc, "list deduction requires <initializer_list>",
                 "E.deduction.list");
    Tokens args{{Kind::Punct, "<", loc},
                {Kind::Id, "__cf_list_element", loc},
                {Kind::Punct, ">", loc}};
    Parser inst(ctx, std::move(args));
    inst.template_depth = template_depth;
    inst.scopes.back().names["__cf_list_element"] = element;
    auto list = inst.template_type("::std::initializer_list", loc);
    list =
        ty.qualify(list, base->is_const, base->is_volatile, base->is_unaligned);
    return pattern->ref() ? ty.ref(list, pattern->k == K::RRef) : list;
  }
  if (!init || !init->type || init->type->k == K::Void)
    diagnostic(loc, "cannot deduce auto without a typed initializer");

  // [dcl.type.auto.deduct] Apply decay only at the outermost level.
  // Rebuild the declarator around the matched type, retaining explicit
  // qualifiers and rejecting incompatible intermediate pointer levels.
  auto match = [&](auto &&self, Ty p, Ty a) -> Ty {
    if (p->k == K::Auto)
      return ty.qualify(a, p->is_const, p->is_volatile, p->is_unaligned);
    if (p->k != a->k || (p->member() && p->record != a->record) ||
        (p->array() && p->count != a->count) ||
        (!p->array() && ((a->is_const && !p->is_const) ||
                         (a->is_volatile && !p->is_volatile) ||
                         (a->is_unaligned && !p->is_unaligned))))
      diagnostic(loc, "incompatible initializer for '" + pattern->name + "'",
                 "E.deduction.pattern");
    auto element = self(self, p->elem, a->elem);
    if (p->array())
      return ty.array(element, p->count, loc);
    if (p->k == K::Fn) {
      if (p->params != a->params || p->variadic != a->variadic ||
          p->vector_call != a->vector_call ||
          p->function_const != a->function_const ||
          p->function_volatile != a->function_volatile ||
          p->function_ref != a->function_ref || (p->no_throw && !a->no_throw))
        diagnostic(loc,
                   "incompatible function type for '" + pattern->name + "'",
                   "E.deduction.pattern");
      return ty.signature(
          ty.function(element, p->params, p->variadic, p->vector_call),
          p->function_const, p->function_volatile, p->function_ref,
          p->no_throw);
    }
    if (p->ref())
      return ty.ref(element, p->k == K::RRef);
    Ty t = p->member() ? ty.member(p->record, element) : ty.ptr(element);
    return ty.qualify(t, p->is_const, p->is_volatile, p->is_unaligned);
  };
  if (pattern->ref()) {
    bool forwarding = pattern->elem == ty[K::Auto] && init->lvalue;
    return ty.ref(match(match, pattern->elem, init->type),
                  pattern->k == K::RRef && !forwarding);
  }
  return match(match, pattern, ty.decay(init->type));
}
} // namespace cf::front
