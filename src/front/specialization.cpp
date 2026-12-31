#include "front/match.hpp"
#include "front/modules.hpp"
#include <algorithm>
#include <utility>

namespace cf::front {
namespace {
// Keep argument lookup in the written scope. In particular, binding the
// first argument must not hide a name in a later argument.
struct SpecializationDeclarator {
  bool &active;
  bool previous = std::exchange(active, true);
  ~SpecializationDeclarator() { active = previous; }
};

void bind_specialization(Context &ctx, TemplateInstance &instance,
                         Template &def) {
  def.explicit_specialization = true;
  instance.explicit_class = &def;
  instance.explicit_specialization = true;
  instance.from_primary = false;
  ctx.generic[def.name].push_back(&def);
}

} // namespace

string_view class_template_key(const Template &def) {
  if (def.class_pattern)
    return def.class_pattern->is_union   ? "union"
           : def.class_pattern->is_class ? "class"
                                         : "struct";
  for (auto &token : def.body)
    if (token.is("class") || token.is("struct") || token.is("union"))
      return token.text;
  return {};
}

bool Parser::encloses_namespace(string_view target_scope) const {
  auto bare = [&](string_view path) {
    return ctx.modules ? ModuleVisibility::relative(path) : path;
  };
  auto outer = bare(ns);
  auto inner = bare(target_scope);
  return outer.empty() || inner == outer ||
         (inner.size() > outer.size() && inner.starts_with(outer) &&
          inner.substr(outer.size(), 2) == "::");
}

unsigned Parser::enclosing_template_heads(const Record *record) const {
  unsigned count = 0;
  for (auto r = record; r; r = r->enclosing) {
    if (r->explicit_specialization)
      break;
    if (auto it = ctx.instances.find(r->type); it != ctx.instances.end()) {
      if (it->second.explicit_specialization)
        break;
      ++count;
    }
  }
  return count;
}

// The template arguments of a restored or injected class have already
// been bound. Attach its declaration to the same canonical instance used
// by a written full specialization, without reparsing an argument list.
Template &declare_specialization(Context &ctx, Ty type, const Loc &loc,
                                 bool forward) {
  auto &info = ctx.instances.at(type);
  if (auto previous = info.explicit_class) {
    if (!forward)
      previous->forward = false;
    return *previous;
  }
  auto &primary = *type->record->primary_template;
  auto &def = ctx.templates.emplace_back();
  def.name = primary.name;
  def.scope = primary.scope;
  def.owner = primary.owner;
  def.unit_local = primary.unit_local;
  def.loc = loc;
  def.first_declaration = ++ctx.declarations.epoch;
  def.record = true;
  def.partial = true;
  def.forward = forward;
  bind_specialization(ctx, info, def);
  type->record->explicit_specialization = true;
  return def;
}

// [temp.expl.spec] Resolve the primary and convert arguments, including
// defaults, at the declaration. A full specialization has one identity
// and does not take part in deduction against later argument lists.
void Parser::register_explicit_specialization(Template &def, unsigned heads) {
  const Template *primary = nullptr;
  auto kind = def.variable ? "variable" : "class";
  if (def.owner) {
    if (auto found = ctx.generic.find(def.name); found != ctx.generic.end()) {
      for (auto candidate : found->second) {
        if (candidate->kind() != def.kind() || candidate->partial ||
            candidate->owner != def.owner)
          continue;
        if (primary)
          diagnostic(def.loc,
                     string("ambiguous ") + kind + " template '" + def.name +
                         "'",
                     "E.template.specialization");
        primary = candidate;
      }
    }
  } else {
    for (auto candidate : nominable_templates(def.name)) {
      if (candidate->kind() != def.kind() || candidate->partial ||
          candidate->owner)
        continue;
      if (primary)
        diagnostic(def.loc,
                   string("ambiguous ") + kind + " template '" + def.name + "'",
                   "E.template.specialization");
      primary = candidate;
    }
  }
  if (!primary)
    diagnostic(def.loc,
               string("no primary ") + kind + " template for '" + def.name +
                   "'",
               "E.template.specialization");
  if (!encloses_namespace(primary->scope))
    diagnostic(def.loc, "specialization outside an enclosing namespace",
               "E.template.scope");
  if (heads != enclosing_template_heads(primary->owner) + 1)
    diagnostic(def.loc,
               "wrong number of template<> heads for '" + def.name + "'",
               "E.template.specialization");
  def.name = primary->name;
  def.scope = primary->scope;
  def.owner = primary->owner;
  def.access = primary->access;
  Parser binding(ctx, {});
  binding.ns = scope_name();
  binding.scopes = scopes;
  binding.push();
  binding.template_depth = template_depth + 1;
  string key;
  {
    SpecializationDeclarator access{specialization_declarator};
    key = binding.bind(*primary, def.pattern, {}, def.loc, *this);
  }
  if (key.empty())
    diagnostic(def.loc,
               "invalid arguments for specialization of '" + def.name + "'",
               "E.template.specialization");
  if (def.variable) {
    auto &declarations = ctx.generic.at(def.name);
    for (auto *prior : declarations)
      if (prior->explicit_variable && prior->explicit_variable->key == key)
        diagnostic(def.loc,
                   "redefinition of variable specialization '" + key + "'",
                   "E.template.redecl");
    if (ctx.globals.contains(key))
      diagnostic(def.loc,
                 "explicit specialization of '" + key + "' after instantiation",
                 "E.template.specialization");
    auto args = template_instance(*primary, binding.scopes.back());
    def.explicit_specialization = true;
    def.explicit_variable = std::make_shared<Template::VariableSpecialization>(
        Template::VariableSpecialization{std::move(key), std::move(args.args)});
    declarations.push_back(&def);
    publish(def.name, nullptr, nullptr, nullptr, &def);
    // A specialization is an ordinary definition in its own translation
    // unit. It may have no users here and still supply another object's
    // reference to this specialization.
    apply_variable(*primary, def.loc,
                   TemplateArguments(def.explicit_variable->arguments), *this,
                   0);
    return;
  }
  auto type = binding.name_class(*primary, key, def.loc);
  auto found = ctx.instances.find(type);
  if (found == ctx.instances.end() || !type->record ||
      type->record->primary_template != primary)
    diagnostic(def.loc,
               "specialization does not name a class template instance",
               "E.template.specialization");
  if (type->record->is_union != (class_template_key(def) == "union"))
    diagnostic(def.loc, "class key does not match primary template",
               "E.template.specialization");
  auto &info = found->second;
  auto &exact = info.explicit_class;
  if (exact) {
    if (def.forward)
      return;
    if (!exact->forward)
      diagnostic(def.loc, "redefinition of class specialization '" + key + "'",
                 "E.template.redecl");
    def.first_declaration = exact->first_declaration;
    def.explicit_specialization = true;
    *exact = def;
  } else {
    if (type->record->complete || !ctx.pending_classes.contains(type))
      diagnostic(def.loc,
                 "explicit specialization of '" + key + "' after instantiation",
                 "E.template.specialization");
    bind_specialization(ctx, info, def);
  }
  type->record->explicit_specialization = true;
  publish(def.name, nullptr, nullptr, nullptr, exact);
  // Check ordinary members, default arguments and assertions immediately.
  // A declaration alone continues to suppress implicit instantiation.
  if (!def.forward)
    complete_class(type, def.loc);
}

void Parser::register_explicit_member_class(Template &def, const string &name,
                                            unsigned heads, size_t qualifier,
                                            size_t qualifier_size) {
  Ty target = nullptr;
  {
    SpecializationDeclarator access{specialization_declarator};
    target = lookup_type(name);
  }
  if (!target || !target->object() || !target->record->enclosing)
    diagnostic(def.loc,
               "explicit specialization does not name a member class of a "
               "class template",
               "E.template.specialization");
  unsigned enclosing = enclosing_template_heads(target->record->enclosing);
  if (!enclosing)
    diagnostic(def.loc,
               "explicit specialization requires an enclosing class template "
               "specialization",
               "E.template.specialization");
  if (!encloses_namespace(target->record->name))
    diagnostic(def.loc, "specialization outside an enclosing namespace",
               "E.template.scope");
  if (heads != enclosing)
    diagnostic(def.loc,
               "wrong number of template<> heads for '" + target->name + "'",
               "E.template.specialization");
  if (target->record->is_union != (class_template_key(def) == "union"))
    diagnostic(def.loc, "class key does not match member class declaration",
               "E.template.specialization");
  if (target->record->complete)
    diagnostic(def.loc,
               target->record->explicit_specialization
                   ? "redefinition of class specialization '" + target->name +
                         "'"
                   : "explicit specialization of '" + target->name +
                         "' after instantiation",
               target->record->explicit_specialization
                   ? "E.template.redecl"
                   : "E.template.specialization");
  ctx.pending_member_classes.erase(target);
  target->record->explicit_specialization = true;
  if (def.forward)
    return;
  if (qualifier_size)
    def.body.erase(def.body.begin() + qualifier,
                   def.body.begin() + qualifier + qualifier_size);
  Parser body(ctx, def.body);
  body.scopes = scopes;
  body.owner = target->record->enclosing;
  body.ns = scope_of(body.owner->name);
  for (auto r = body.owner->enclosing; r; r = r->enclosing)
    body.ns = scope_of(r->name);
  if (auto it = ctx.type_access.find(target->record->name);
      it != ctx.type_access.end())
    body.member_access = it->second.second;
  body.specialization.clear();
  body.specialization_declarator = false;
  body.template_depth = template_depth + 1;
  body.translation_unit();
  if (!target->record->complete)
    diagnostic(def.loc,
               "failed to define member class specialization '" + target->name +
                   "'",
               "E.template.specialization");
}

// [temp.deduct.decl] Deduce against the entire declared function type.
// The winning specialization has the primary's cache entry and linkage
// name. It must not become a separate non-template overload.
namespace {
// Model the target function type when deducing a specialization from
// a declaration. Reference parameters supply their own value category.
Args signature_operands(Context &ctx, Ty signature, const Loc &loc) {
  Args args;
  for (auto t : signature->params) {
    auto value = ctx.make(N::Empty, loc, t->ref() ? t->elem : t);
    value->lvalue = t->k == K::Ref;
    value->xvalue = t->k == K::RRef;
    args.push_back(value);
  }
  return args;
}

bool same_parameters(const Function &a, const Function &b) {
  return a.variadic == b.variadic &&
         std::ranges::equal(a.params, b.params, [](auto x, auto y) {
           return x->type->plain == y->type->plain;
         });
}
bool same_signature(const Function &a, const Function &b) {
  return a.vector_call == b.vector_call && a.result == b.result &&
         a.is_const == b.is_const && a.is_volatile == b.is_volatile &&
         a.ref_qualifier == b.ref_qualifier &&
         a.explicit_object() == b.explicit_object() && same_parameters(a, b);
}
} // namespace

// [dcl.meaning] A qualified friend grants access to a declaration
// found by lookup. It cannot add an overload to the named namespace.
Function *Parser::friend_target(const Function &current, const Declarator &d) {
  vector<string> paths;
  if (!d.name.contains("::"))
    paths = function_paths(d.name, true);
  else if (current.owner)
    paths.push_back(current.name);
  else {
    auto scope = scope_of(d.name);
    if (!scope.empty()) {
      auto target = namespace_target(scope, d.loc);
      if (!target)
        diagnostic(d.loc,
                   "unknown namespace '" + scope + "' in friend declaration",
                   "E.friend.function");
      scope = *target;
    }
    const auto id = unqualified(d.name);
    for (auto &ns : inline_namespace_set(scope))
      paths.push_back(ns.empty() ? id : ns + "::" + id);
  }
  Function *found = nullptr;
  if (!d.friend_args) {
    for (auto &path : paths)
      for (auto f : visible_functions(path, definition_epoch()))
        if (f->name == path && !f->function_template &&
            f->owner == current.owner && same_parameters(*f, current)) {
          if (found && found != f)
            diagnostic(d.loc,
                       "ambiguous friend declaration of '" + d.name + "'",
                       "E.friend.function");
          found = f;
        }
    if (found)
      return found;
  }

  // With a template-id, or when no ordinary function corresponds,
  // select just one specialization by deduction, without defining it.
  Overloads matches;
  auto signature = current.type(ty);
  auto args = signature_operands(ctx, signature, d.loc);
  for (auto &path : paths) {
    if (!ctx.generic.contains(path))
      continue;
    auto candidates =
        specialize(path, d.friend_args ? &*d.friend_args : nullptr, args, d.loc,
                   nullptr, nullptr, signature, false, definition_epoch(),
                   nullptr, TemplateLookup::Reference);
    for (auto f : candidates)
      if (f->owner == current.owner && same_signature(*f, current) &&
          std::ranges::find(matches, f) == matches.end())
        matches.push_back(f);
  }
  if (auto f = select_signature(matches))
    return f;
  diagnostic(d.loc,
             (matches.empty() ? "no matching declaration for friend '"
                              : "ambiguous specialization for friend '") +
                 d.name + "'",
             "E.friend.function");
}

void Parser::specialize_static(const string &name, const Loc &loc) {
  auto found = ctx.globals.find(name);
  auto prior = found == ctx.globals.end() ? nullptr : found->second;
  if (!prior || !prior->owner || prior->storage != Storage::Global ||
      prior->name != name ||
      specialization_heads != enclosing_template_heads(prior->owner))
    diagnostic(loc,
               "no matching static member specialization for '" + name + "'",
               "E.template.specialization");
  if (!encloses_namespace(prior->owner->name))
    diagnostic(loc, "specialization outside an enclosing namespace",
               "E.template.scope");
  if (!prior->specialized_static &&
      (prior->definition_requested || !prior->external))
    diagnostic(loc,
               "explicit specialization of '" + name + "' after instantiation",
               "E.template.specialization");
  // Replace the pending definition without instantiating it. An
  // uninitialized declaration keeps the original variable binding.
  ctx.static_definitions.erase(prior);
  prior->specialized_static = true;
  written_specialization = nullptr;
  specialization_declarator = false;
}

Function *Parser::specialization_target(const Function &current,
                                        const Template &declaration) {
  auto &loc = current.loc;
  auto &name = current.name;
  for (auto param : current.params)
    if (param->has_initializer())
      diagnostic(param->loc,
                 "an explicit specialization cannot supply a default argument",
                 "E.template.specialization");
  auto signature = current.type(ty);
  auto args = signature_operands(ctx, signature, loc);
  Overloads matches;
  auto compatible = [&](Function *candidate) {
    return same_signature(*candidate, current);
  };
  // [temp.expl.spec] A member of an explicitly specialized class is
  // declared like the member of an ordinary class. Each enclosing
  // implicit specialization needs its own template<> instead.
  unsigned enclosing = enclosing_template_heads(current.owner);
  if (current.owner && !encloses_namespace(current.owner->name))
    diagnostic(loc, "specialization outside an enclosing namespace",
               "E.template.scope");
  if (enclosing && !declaration.partial && specialization_heads <= enclosing) {
    auto methods = current.owner->methods;
    for (auto method : methods)
      if (method->name == name && !method->function_template &&
          compatible(method) && eligible(method))
        matches.push_back(method);
  }
  if (matches.empty() && (!current.owner || ctx.generic.contains(name))) {
    auto lookup =
        current.owner ? TemplateLookup::Reference : TemplateLookup::Declarator;
    auto candidates = specialize(name, declaration.pattern, args, loc, nullptr,
                                 nullptr, signature, false, 0, nullptr, lookup);
    for (auto f : candidates)
      if (f->owner == current.owner && compatible(f))
        matches.push_back(f);
  }
  auto target = select_signature(matches);
  if (!target && !matches.empty())
    diagnostic(loc, "ambiguous explicit specialization of '" + name + "'",
               "E.template.specialization");
  if (!target)
    diagnostic(loc,
               "no function template matches the specialization of '" + name +
                   "'",
               "E.template.specialization");
  if (written_instantiation == Instantiation::Implicit &&
      specialization_heads != enclosing + unsigned(target->function_template))
    diagnostic(loc, "wrong number of template<> heads for '" + name + "'",
               "E.template.specialization");
  // N4861 [temp.explicit] limits the placement of an unqualified
  // instantiation after lookup and deduction. N4950 [dcl.meaning]
  // limits the set of function templates considered during deduction.
  if (!current.owner && unqualified_instantiation_lookup() && target->pattern) {
    auto local = nominable_templates(name);
    if (std::ranges::find(local, target->pattern) == local.end())
      diagnostic(loc,
                 "explicit instantiation outside the namespace of '" +
                     target->pattern->name + "'",
                 "E.template.specialization");
  }
  if (written_instantiation == Instantiation::Implicit &&
      !target->explicit_specialization &&
      (target->body || target->body_use == Function::BodyUse::Direct ||
       (!target->owner && target->body_requested()) ||
       target->instantiation != Instantiation::Implicit))
    diagnostic(loc,
               "explicit specialization of '" + name + "' after instantiation",
               "E.template.specialization");
  if ((written_instantiation == Instantiation::Implicit ||
       current.explicit_noexcept) &&
      is_noexcept(target) != current.no_throw)
    diagnostic(loc, "incompatible exception specification for '" + name + "'",
               "E.except.spec");
  return target;
}
void check_instantiation(Instantiation previous, Instantiation next, Loc loc) {
  if (previous == Instantiation::Definition)
    fail(loc,
         next == Instantiation::Definition
             ? "duplicate explicit instantiation definition"
             : "extern template follows an explicit instantiation definition",
         "E.template.instantiation");
}

void Parser::instantiate_variable(const Template &written, Instantiation kind) {
  auto loc = written.loc;
  auto invalid = [&](const string &why) {
    diagnostic(loc, why + " '" + written.name + "'",
               "E.template.instantiation");
  };
  if (!written.partial)
    invalid("explicit instantiation requires a variable template-id for");
  const Template *primary = nullptr;
  for (auto candidate : nominable_templates(written.name)) {
    if (candidate->kind() != TemplateKind::Variable || candidate->partial ||
        candidate->owner != written.owner)
      continue;
    if (primary)
      invalid("ambiguous variable template");
    primary = candidate;
  }
  if (!primary)
    invalid("no matching variable template");
  if (!encloses_namespace(primary->scope))
    invalid("explicit instantiation outside the enclosing namespace of");
  if (kind == Instantiation::Declaration && primary->unit_local)
    invalid("extern template names an internal linkage variable");

  // Parse the written type at the point of instantiation. Substitution
  // below instead uses the primary's lookup context and the selected
  // specialization's declaration.
  SpecializationDeclarator access{specialization_declarator};
  Parser form(ctx, written.body);
  form.ns = scope_name();
  form.scopes = scopes;
  form.specialization_declarator = true;
  Spec spec;
  auto type = form.specifiers(spec, SpecifierUse::Declaration, true);
  auto d = form.declarator(type);
  if (spec.external || spec.is_static || spec.inline_decl || spec.constant ||
      spec.immediate || spec.friend_decl || spec.mutable_field || d.function ||
      !form.take(";") || !form.done())
    invalid("invalid explicit instantiation of");
  auto v = apply_variable(*primary, loc, written.pattern, *this, 0, nullptr,
                          false, kind)
               ->var;
  bool incomplete_array = d.type->array() && !d.type->count &&
                          v->type->array() && d.type->elem == v->type->elem;
  if (d.type != v->type && !incomplete_array)
    invalid("type does not match variable template");
  if (spec.thread_storage != v->thread_storage)
    invalid("thread_local does not match variable template");
}

void Parser::instantiate_definition(Function &target, Instantiation kind,
                                    Loc loc) {
  // [temp.explicit] The named specialization keeps the primary's defaults,
  // body and linkage. A previous explicit specialization takes precedence.
  if (target.explicit_specialization)
    return;
  check_instantiation(target.instantiation, kind, loc);
  target.instantiation = kind;
  if (kind == Instantiation::Definition && !target.is_deleted) {
    if (!target.defined && !target.defaulted)
      diagnostic(loc, "explicit instantiation requires a template definition",
                 "E.template.instantiation");
    require_body(&target, loc);
  }
}

void Parser::instantiate_record(Instantiation kind, Loc loc) {
  bool is_union = pop().is("union");
  Ty type = nullptr;
  {
    SpecializationDeclarator access{specialization_declarator};
    auto name = qualified_id();
    if (is("<")) {
      type = template_type(name, loc, false, LookupKind::TypeOnly);
    } else {
      type = lookup_type(name, false, &loc, LookupKind::TypeOnly);
      if (!type || !type->object() || !type->record->enclosing ||
          !enclosing_template_heads(type->record->enclosing))
        diagnostic(loc, "expected a class template-id",
                   "E.template.instantiation");
    }
  }
  need(";");
  if (!type->object() || type->record->is_union != is_union)
    diagnostic(loc, "explicit instantiation requires a defined class template",
               "E.template.instantiation");
  if (!encloses_namespace(type->record->name))
    diagnostic(loc, "explicit instantiation outside an enclosing namespace",
               "E.template.scope");
  auto &record = *type->record;
  Instantiation *previous = &record.instantiation;
  if (auto instance = ctx.instances.find(type);
      instance != ctx.instances.end()) {
    if (instance->second.explicit_specialization)
      return;
    previous = &instance->second.instantiation;
  } else {
    complete_class(type, loc);
    if (record.explicit_specialization)
      return;
  }
  if (!record.complete)
    diagnostic(loc, "explicit instantiation requires a defined class template",
               "E.template.instantiation");
  check_instantiation(*previous, kind, loc);
  *previous = kind;

  // [temp.explicit] A class definition instantiates members defined so
  // far, including user-provided definitions defaulted after the first
  // declaration. Without a definition root the only out-of-line copy
  // can disappear even when another unit relies on an extern template.
  // First-declaration defaults still get implicit definitions on demand.
  auto methods = record.methods;
  for (auto f : methods)
    if (!f->function_template && !f->is_deleted && !f->defaulted_first() &&
        !f->pure && (kind == Instantiation::Declaration || f->defined) &&
        eligible(f))
      instantiate_definition(*f, kind, loc);
}
} // namespace cf::front
