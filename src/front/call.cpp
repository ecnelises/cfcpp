#include "front/assignment.hpp"
#include "front/c_linkage.hpp"
#include "front/constraints.hpp"
#include "front/parser.hpp"
#include "front/partial.hpp"
#include "front/reflection.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// [over.ics.rank] The second standard conversion of a conversion
// function has a fixed destination and potentially different sources.
// Prefer the nearer source class. For member pointers this is the
// more derived class, in the opposite direction to object pointers.
bool better_result_conversion(Ty dest, Ty first, Ty second) {
  if (better_real_conversion(dest, first, second))
    return true;
  if (dest->ref())
    dest = dest->elem;
  if (first->ref())
    first = first->elem;
  if (second->ref())
    second = second->elem;
  if (dest->member() && first->member() && second->member())
    return first->record != second->record &&
           first->record->offset_to(second->record, false) != -1;
  if (dest->ptr() && (dest->elem->object() || dest->elem->k == K::Void) &&
      (first->ptr() || first->array()) && (second->ptr() || second->array())) {
    first = first->elem;
    second = second->elem;
  } else if (!dest->object())
    return false;
  return first->object() && second->object() &&
         first->record != second->record &&
         second->record->offset_to(first->record, false) != -1;
}

// [expr.call, expr.type] Rank conversions from the same expression
// type and value category that the selected call will produce.
void call_result(Node &value, Ty result) {
  value.lvalue =
      result->k == K::Ref || (result->k == K::RRef && result->elem->k == K::Fn);
  value.xvalue = result->k == K::RRef && !value.lvalue;
  value.type = result->ref()                         ? result->elem
               : result->object() || result->array() ? result
                                                     : result->plain;
}

// [expr.ref] A static member still evaluates the object expression as
// a discarded value. A plain name without a binding has no side effects.
bool evaluate_object(Expr object, const Variable *self) {
  // Lookup may attach an implicit object before overload resolution
  // determines the selected function is static. That path must not
  // introduce a dependence on the runtime value of this.
  while (object && object->kind == N::Cast && object->text == "base")
    object = object->arg();
  auto implicit = [&](Expr e) {
    return self && e && e->kind == N::Deref && e->arg()->kind == N::Name &&
           e->arg()->var == self;
  };
  if (implicit(object))
    return false;
  // [expr.prim.lambda.capture] The receiver for a member found in a
  // closure can be the captured object or a dereference of the captured
  // pointer. Lookup alone does not read that capture for a static member.
  // Only peel the closure's own host field, never an arbitrary expression.
  auto host = object && object->kind == N::Deref ? object->arg() : object;
  if (host && host->kind == N::Field && implicit(host->arg())) {
    auto closure = host->arg()->type->record;
    if (closure && closure->lambda && host->var == closure->field("__cf_host"))
      return false;
  }
  return object && (object->kind != N::Name || object->var->binding ||
                    object->var->type->ref());
}
} // namespace
Record *Parser::member_owner(Record *r, const string &name, Loc loc,
                             bool as_template, bool fixed_bases,
                             LookupKind kind) const {
  // [class.copy.assign] Every class declares an assignment operator,
  // including classes without an explicit operator in the lookup table.
  if (name == "operator=" && !as_template && kind != LookupKind::TypeOnly)
    return r;
  // [temp.local] The injected name of a base specialization is
  // available through the derived class even without a nested alias.
  if (r->name == name || r->name.ends_with("::" + name) ||
      (r->name.ends_with('>') && unqualified(r->name).starts_with(name + "<")))
    return r;
  // [basic.lookup.qual] A field or function with the same spelling
  // cannot be the type in a nested-name-specifier. Continue into bases
  // in a type-only lookup before considering an enclosing binding.
  auto type_name = [&](const string &path) {
    if (ctx.names.contains(path))
      return true;
    if (auto group = ctx.generic.find(path); group != ctx.generic.end())
      return std::ranges::any_of(
          group->second, [](auto def) { return def->record || def->alias; });
    return false;
  };
  auto q = r->name + "::" + name;
  // A layout field for a base is not a data member.
  auto field = r->field(name);
  if (kind == LookupKind::TypeOnly
          ? type_name(q)
          : ((field && !field->is_base) || ctx.names.contains(q) ||
             ctx.globals.contains(q) || ctx.overloads.contains(q) ||
             ctx.generic.contains(q)))
    return r;
  // A using-declaration can select one of several inherited members.
  if (auto it = r->imports.find(name);
      it != r->imports.end() && it->second.size() == 1) {
    auto *decl = it->second.front().declaring;
    auto iq = decl->name + "::" + name;
    if (kind == LookupKind::TypeOnly
            ? type_name(iq)
            : (decl->field(name) || ctx.globals.contains(iq) ||
               ctx.names.contains(iq) ||
               (as_template && ctx.generic.contains(iq))))
      return decl;
  }
  Record *result = nullptr;
  for (auto base : r->bases) {
    if (fixed_bases && base->dependent_base)
      continue;
    auto found =
        member_owner(base->type->record, name, loc, as_template, false, kind);
    if (!found)
      continue;
    if (result && result != found) {
      // [temp.local] Injected names from distinct specializations may
      // denote the same primary when looked up as a template-name.
      if (as_template) {
        auto x = ctx.instances.find(result->type);
        auto y = ctx.instances.find(found->type);
        if (x != ctx.instances.end() && y != ctx.instances.end() &&
            x->second.name == y->second.name &&
            unqualified(x->second.name) == name)
          continue;
      }
      // [class.member.lookup] A declaration in a derived subobject hides
      // a declaration found through a shared virtual base on another path.
      if (auto delta = result->offset_to(found, false);
          delta >= 0 && result->virtual_at(delta) &&
          r->offset_to(found, false) >= 0)
        continue;
      auto delta = found->offset_to(result, false);
      if (delta < 0 || !found->virtual_at(delta) ||
          r->offset_to(result, false) < 0)
        fail(loc, "ambiguous inherited member '" + name + "'",
             "E.class.ambiguous");
    }
    result = found;
  }
  return result;
}
Expr Parser::named(string name, Loc loc, Record *naming) {
  // Lookup can replace a qualified-id by a path to the original base
  // declaration. Retain the naming class for access after selection,
  // even when there is no object expression (e.g. a static member).
  auto naming_class = [&](Record *declaring) -> Record * {
    if (naming || !declaring || name.contains("::"))
      return naming;
    for (auto r = owner; r; r = r->enclosing)
      if (r->offset_to(declaring, false) != -1)
        return r;
    return nullptr;
  };
  if (is("<") && ctx.opt.dialect.year >= 26 && !name.contains("::")) {
    if (auto t = lookup_type(name, true);
        t && t->deduction && t->deduction->variable)
      return template_variable(*t->deduction, loc, name);
  }
  if (auto v = lookup(name, &loc, naming)) {
    if (v->storage == Storage::Field) {
      // [expr.prim.id.general] Finding a data member of an enclosing
      // class does not make this an object of that class. An unevaluated
      // operand can name the declaration without accessing its value.
      if (owner && owner->enclosing && v != implicit_field(name)) {
        require_access(*v, loc);
        if (!unevaluated)
          diagnostic(loc, "non-static field '" + name + "' requires an object",
                     "E.sema");
        return id_expression(v, loc);
      }
      if (owner && owner->lambda && !owner->field(name) &&
          owner->field("__cf_host")) {
        auto host = named("__cf_host", loc);
        return member(host, name, loc, host->type->ptr());
      }
      if (fn && fn->explicit_object() && owner && owner->lambda)
        return member(id_expression(fn->params.front(), loc), name, loc, false);
      if (!self && unevaluated)
        return id_expression(v, loc);
      if (!self)
        diagnostic(loc, "non-static field '" + name + "' requires an object",
                   fn && fn->explicit_object() ? "E.object.field" : "E.sema");
      return member(id_expression(self, loc), name, loc, true);
    }
    require_access(*v, loc, nullptr, naming_class(v->owner));
    v = require_static(v, loc);
    if (v->binding && v->binding->kind == N::Field &&
        v->binding->arg()->kind == N::Name &&
        v->binding->arg()->var->anonymous_union) {
      auto object = id_expression(v->binding->arg()->var, loc);
      return member(object, v->binding->var->name, loc, false);
    }
    if (v->storage == Storage::Enumerator) {
      // Enum literals are diagnosed at the use of the enumerator.
      if (v->type->k == K::Enum && v->folded->kind == N::Literal) {
        auto result = ctx.literal(loc, v->type, v->folded->bits);
        result->type_dependence = v->folded->type_dependence;
        return result;
      }
      // Keep the template argument's location for diagnostics. Isolate
      // no-op casts from later uses of the same folded expression.
      if (v->folded->type_dependence != TypeDependence::Infer)
        return &ctx.nodes.emplace_back(*v->folded);
      return v->folded;
    }
    auto result = id_expression(v, loc);
    // [expr.prim.id.unqual] An unevaluated use in the body sees the
    // const view a non-mutable by-copy lambda would have provided.
    if (unevaluated && self && owner && owner->lambda_copy_default &&
        result->type->k != K::Fn) {
      auto it = owner->lambda_bindings.find(name);
      if (it != owner->lambda_bindings.end() && it->second == v)
        result->type =
            ty.qualify(result->type, true, result->type->is_volatile);
    }
    return result;
  }
  // [expr.prim.id] An unevaluated operand may name a non-static
  // member without an object. Preserve the declared type for decltype.
  if (name.contains("::") && (unevaluated || self)) {
    auto id = unqualified(name);
    // A substituted qualifier may name a class declared after the
    // template definition. Reuse the class resolved by qualified_id.
    auto scope = naming ? naming->type
                        : lookup_type(scope_of(name), false, nullptr,
                                      LookupKind::TypeOnly);
    if (scope && scope->object())
      if (auto base = member_owner(scope->record, id, loc))
        if (auto field = lookup_field(base, id, loc)) {
          if (self && owner && owner->offset_to(scope->record, false) >= 0) {
            auto object = id_expression(self, loc);
            return member(object, name, loc, true, true, nullptr, scope);
          }
          if (base != scope->record &&
              member_offset(scope->record, base, id) < 0)
            diagnostic(loc, "ambiguous or inaccessible base member",
                       "E.class.conversion");
          require_access(*field, loc, scope->record);
          if (unevaluated)
            return id_expression(field, loc);
        }
  }
  const vector<string> *imports = nullptr;
  if (!name.contains("::")) {
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
      if (auto found = it->block_functions.find(name);
          found != it->block_functions.end()) {
        auto e = ctx.make(N::Function, loc, nullptr, {}, name);
        block_calls[e] = found->second;
        if (found->second.functions.size() == 1) {
          e->fn = found->second.functions.front();
          e->type = e->fn->type(ty);
          e->lvalue = true;
        }
        return e;
      }
      if (auto found = it->using_functions.find(name);
          found != it->using_functions.end()) {
        imports = &found->second;
        break;
      }
    }
  }
  if (!imports && self && owner && !owner->bases.empty() &&
      !name.contains("::") && member_owner(owner, name, loc))
    return member(id_expression(self, loc), name, loc, true);
  // [basic.lookup.unqual] A block using-declaration hides members of
  // the enclosing class even in a closure that captures this.
  if (!imports && owner && owner->lambda && owner->field("__cf_host")) {
    auto host = named("__cf_host", loc);
    Ty type = host->type->ptr() ? host->type->elem : host->type;
    // The enclosing object remains the receiver even when the declaration
    // is inherited. A qualified call also suppresses virtual dispatch.
    auto record = type->record;
    auto id = name;
    if (name.contains("::")) {
      auto qualifier =
          lookup_type(scope_of(name), false, nullptr, LookupKind::TypeOnly);
      if (qualifier && qualifier->object() &&
          record->offset_to(qualifier->record, false) >= 0) {
        record = qualifier->record;
        id = unqualified(name);
      } else
        record = nullptr;
    }
    if (record) {
      if (auto source = member_owner(record, id, loc)) {
        auto key = source->name + "::" + id;
        auto function_template = [&](auto def) {
          return !def->record && !def->alias && !def->variable &&
                 !def->is_concept && !def->hidden_friend();
        };
        if (source->field(id) || id == "operator=" ||
            ctx.overloads.contains(key) ||
            (ctx.generic.contains(key) &&
             std::ranges::any_of(ctx.generic.at(key), function_template)))
          return member(host, name, loc, host->type->ptr(), true, nullptr,
                        record->type);
      }
    }
  }
  if (name == "__func__" && fn) {
    Quoted q;
    q.bytes = unqualified(fn->name);
    return ctx.string_node({Kind::String, "", loc}, q);
  }
  bool unqualified_id = !name.contains("::");
  auto limit = definition_epoch();
  Overloads set;
  bool generic = false;
  std::optional<LookupBuffer> observed;
  if (auto log = ctx.opt.overloads; limit && log && log->remaining() &&
                                    (log->name.empty() || log->name == name ||
                                     log->name == unqualified(name)))
    observed.emplace(LookupBuffer{log->remaining()});
  auto paths_found =
      function_paths(name, false, observed ? &*observed : nullptr);
  for (auto &path : paths_found) {
    generic = visible_template(path, limit);
    set = visible_functions(path, limit);
    if (generic && is("<"))
      for (auto def : ctx.generic.at(path))
        if (def->variable && !later_member(def)) {
          require_access(def->owner, def->access, def->name, loc, nullptr,
                         naming_class(def->owner));
          return template_variable(*def, loc);
        }
    if (generic || !set.empty()) {
      naming = naming_class(!set.empty() ? set.front()->owner
                                         : ctx.generic.at(path).front()->owner);
      name = path;
      break;
    }
  }
  if (self && set.empty() && !generic && unqualified(name) == "operator=" &&
      is("("))
    return member(deref(id_expression(self, loc), loc), name, loc, false);
  // An unqualified call can be resolved only after its arguments
  // have been parsed, even when it names a template-id ([temp.names]).
  if (generic || !set.empty() || (unqualified_id && (is("(") || is("<")))) {
    auto e = ctx.make(N::Function, loc, nullptr, {}, name);
    e->access_through = naming;
    if (observed && !observed->excluded.empty())
      lookup_exclusions.emplace(e, std::move(observed->excluded));
    // A failed ordinary lookup only permits ADL. Do not reopen the
    // global overload set after parsing the arguments.
    if (!generic && set.empty())
      block_calls[e] = {};
    if (paths_found.size() > 1) {
      additional_sets[e].assign(paths_found.begin() + 1, paths_found.end());
      generic |= std::ranges::any_of(additional_sets[e], [&](const auto &p) {
        return visible_template(p, limit);
      });
    }
    if ((generic || unqualified_id) && is("<")) {
      if (peek().expanded_pack)
        e->type_dependence = TypeDependence::Dependent;
      explicit_template_args[e] = template_args();
    }
    bool c_address = !generic && !set.empty() && set.front()->c_link &&
                     (paths_found.size() > 1 || set.size() > 1);
    if (!is("(") && (c_address || (generic && explicit_address(e)))) {
      // With a complete explicit argument list even an undeduced target
      // can denote a single specialization (e.g. auto p = &f<int>).
      if (auto chosen = select_address(e)) {
        e->fn = chosen;
        e->type = chosen->type(ty);
        e->lvalue = true;
      }
    } else if (paths_found.size() <= 1 && set.size() == 1 &&
               (!generic || is("("))) {
      e->fn = set.front();
      if (!is("("))
        is_noexcept(e->fn);
      e->type = e->fn->type(ty);
      e->lvalue = true;
    }
    // A direct call may still gain a better candidate through ADL.
    // A non-call use of a single function already designates that function.
    if (e->fn && e->fn->is_deleted && !is("("))
      diagnostic(loc, e->fn->deleted_diagnostic(name), "E.overload.deleted");
    // Before the first specialization there is no entry in the ordinary
    // overload table. Its class template still supplies an implicit object.
    auto base = !set.empty() ? set.front()->owner
                : generic    ? ctx.generic.at(name).front()->owner
                             : nullptr;
    if (unqualified_id && !base)
      unqualified_calls.insert(e);
    if (self && base && (!e->fn || !e->fn->is_static || is("("))) {
      auto obj = deref(id_expression(self, loc), loc);
      // The qualified call suppresses virtual dispatch. Deducing an
      // explicit object parameter still needs the original object type.
      if (base != owner && owner && owner->offset_to(base, false) >= 0)
        e->bits = 1;
      e->children = {obj};
    }
    return e;
  }
  diagnostic(loc, "use of undeclared identifier '" + name + "'",
             "E.lookup.name");
}
Expr Parser::arrow_pointer(Expr object, Loc loc) {
  // [over.ref] A proxy can return another proxy. Re-select on its
  // result category, allowing different ref-qualified overloads on
  // the same class, and diagnose a cycle before unbounded expansion.
  std::unordered_set<Function *> selected;
  for (int depth = 0; object->type && object->type->object(); ++depth) {
    auto op = member(object, "operator->", loc, false, false);
    object = call(op, {}, loc);
    if (object->fn && !selected.insert(object->fn).second)
      diagnostic(loc, "circular operator-> delegation",
                 "E.operator.arrow.cycle");
    if (depth >= 512)
      diagnostic(loc, "operator-> chain exceeds implementation limit",
                 "E.operator.arrow.depth");
  }
  return object;
}
// A structured binding selects a subobject by position, even if no
// id-expression could unambiguously designate that member.
Expr Parser::project(Expr object, Variable *field, Loc loc, Record *through,
                     Record *lookup) {
  auto record = object->type->record;
  auto holder =
      field->owner != record ? record->anonymous_holder(field->name) : nullptr;
  if (!holder && field->owner && record != field->owner) {
    auto delta = member_offset(record, field->owner, field->name, lookup);
    if (delta < 0)
      diagnostic(loc, "ambiguous or inaccessible base member",
                 "E.class.conversion");
    record = field->owner;
    object = base_cast(object,
                       ty.qualify(record->type, object->type->is_const,
                                  object->type->is_volatile,
                                  object->type->is_unaligned),
                       delta);
    object->access_through = through;
  }
  require_access(*field, loc, through, lookup);
  // Keep lookup and access on the original object. The intermediate
  // anonymous objects below are layout projections, not new lookups.
  auto select = [&](Expr base, Variable *part) {
    auto type = part->type;
    if (type->ref())
      type = type->elem;
    else
      type = ty.qualify(type, base->type->is_const && !part->mutable_field,
                        base->type->is_volatile, base->type->is_unaligned);
    if (in_contract && base->type->record->lambda &&
        owner == base->type->record) {
      if (part->name == "__cf_host" && type->ptr())
        type = ty.ptr(ty.qualify(type->elem, true, false));
      else
        type = ty.qualify(type, true, false);
    }
    auto result = ctx.make(N::Field, loc, type, {base}, part->name);
    result->var = part;
    result->lvalue = base->lvalue || part->type->ref();
    result->xvalue = !result->lvalue;
    return result;
  };
  while (holder) {
    object = select(object, holder);
    holder = holder->type->record->anonymous_holder(field->name);
  }
  return select(object, field);
}
// Only the selected address can require access, deletion checks or a
// function body. Trying a conversion for a losing overload is harmless.
Expr Parser::resolved_address(Expr expression, Function *function) {
  auto loc = expression->loc;
  if (function->implicit_object()) {
    require_access(*function, loc, expression->access_through);
    if (function->is_deleted)
      diagnostic(loc, function->deleted_diagnostic(expression->text),
                 "E.member.address");
    if (!unevaluated)
      require_body(function, loc);
    auto result =
        ctx.make(N::MemberAddress, loc, member_address_type(*function), {},
                 expression->text);
    result->fn = function;
    return result;
  }
  if (function->is_deleted)
    diagnostic(loc, function->deleted_diagnostic(function->name),
               "E.overload.deleted");
  auto result =
      ctx.make(N::Function, loc, function->type(ty), {}, function->name);
  result->fn = function;
  auto source = expression->kind == N::Address ? expression->arg() : expression;
  result->access_through = source->access_through;
  if (function->is_static && source->kind == N::Function &&
      !source->children.empty() && evaluate_object(source->arg(), self))
    result->children.push_back(source->arg());
  result->lvalue = true;
  return expression->kind == N::Function ? result : address(result, loc);
}

Expr Parser::member(Expr object, string name, Loc loc, bool arrow,
                    bool read_arguments, Ty conversion, Ty qualifier) {
  if (arrow)
    object = deref(arrow_pointer(object, loc), loc);
  if (!object->type || !object->type->object())
    diagnostic(loc, "member access requires a class object");
  complete_class(object->type, loc);
  auto record = object->type->record;
  auto through = record;
  auto naming = record;
  bool qualified_call = !scope_of(name).empty();
  // [class.copy.assign] The implicitly declared assignment hides base
  // assignments even when no member has been entered in the method table.
  bool assignment = unqualified(name) == "operator=";
  Record *owner_type = nullptr;
  auto adjust = [&](Record *base) {
    auto delta = member_offset(record, base, name, naming);
    if (delta < 0)
      diagnostic(loc, "ambiguous or inaccessible base member",
                 "E.class.conversion");
    return delta;
  };
  auto select_base = [&](Record *base, int delta) {
    object = base_cast(object,
                       ty.qualify(base->type, object->type->is_const,
                                  object->type->is_volatile,
                                  object->type->is_unaligned),
                       delta);
    object->access_through = through;
  };
  auto static_expression = [&](Variable *data) {
    auto use = id_expression(require_static(data, loc), loc);
    if (evaluate_object(object, self))
      use->children.push_back(object);
    return use;
  };
  if (qualified_call) {
    // qualified_id may already have resolved a dependent qualifier. Do
    // not look up its substituted spelling again at the definition point.
    auto selected = qualifier ? qualifier
                              : lookup_type(scope_of(name), false, nullptr,
                                            LookupKind::TypeOnly);
    if (selected && selected->k == K::Enum) {
      // [dcl.enum, expr.ref] An unscoped enumerator also inhabits
      // the enclosing class. Resolve the terminal name in the enum
      // itself, even if a derived declaration hides the class binding.
      auto type = selected->plain;
      auto id = unqualified(name);
      auto entry = ctx.globals.find(type->name + "::" + id);
      if (entry == ctx.globals.end() ||
          entry->second->storage != Storage::Enumerator)
        diagnostic(loc,
                   "no enumerator named '" + id + "' in '" + type->name + "'",
                   "E.lookup.member");
      auto key = scope_of(type->name) + "::" + id;
      auto &members = ctx.declarations.member_enumerators;
      auto binding = members.find(key);
      if (type->scoped || binding == members.end() ||
          !ctx.globals.contains(key) || ctx.globals.at(key) != entry->second ||
          record->offset_to(binding->second.first, false) == -1)
        diagnostic(loc,
                   "enumerator '" + id + "' is not a member of '" +
                       record->name + "'",
                   "E.lookup.member");
      // The written qualifier (possibly a public alias) has already
      // passed access checking. Check the base path without converting
      // the object or requiring a unique base subobject.
      require_access(binding->second.first, Access::Public, key, loc, nullptr,
                     record);
      return static_expression(entry->second);
    }
    if (!selected || !selected->object())
      diagnostic(loc, "invalid member qualifier");
    naming = owner_type = selected->record;
    name = unqualified(name);
    if (!assignment && !owner_type->bases.empty()) {
      auto declaring = member_owner(owner_type, name, loc);
      if (declaring && declaring != owner_type) {
        // An explicit qualifier can pick a unique path to a repeated
        // base. Preserve that path for the implicit receiver adjustment.
        if (owner_type != record) {
          int delta = adjust(owner_type);
          if (declaring->field(name) ||
              member_offset(record, declaring, name, naming) < 0)
            select_base(owner_type, delta);
          record = owner_type;
        }
        owner_type = declaring;
      }
    }
  } else if (!assignment && !record->bases.empty())
    owner_type = member_owner(record, name, loc);
  if (owner_type && owner_type != record) {
    int delta = adjust(owner_type);
    // Lookup can find a declaration in a base. Preserve the object's
    // original type for deduction of an explicit object parameter.
    // invoke() adjusts an implicit receiver after overload resolution.
    if (assignment || owner_type->field(name))
      select_base(owner_type, delta);
    record = owner_type;
  }
  if (auto field = lookup_field(record, name, loc))
    return project(object, field, loc, through, naming);
  string qualified = record->name + "::" + name;
  if (read_arguments && is("<") && ctx.generic.contains(qualified)) {
    for (auto *def : ctx.generic.at(qualified)) {
      if (!def->variable || def->partial || later_member(def))
        continue;
      require_access(def->owner, def->access, def->name, loc, through, naming);
      auto use = template_variable(*def, loc);
      if (evaluate_object(object, self))
        use->children.push_back(object);
      return use;
    }
  }
  if (ctx.globals.contains(qualified)) {
    auto data = ctx.globals.at(qualified);
    if (data->storage == Storage::Enumerator)
      require_enumerator_access(qualified, loc, naming);
    require_access(*data, loc, through, naming);
    return static_expression(data);
  }
  if (conversion && ctx.generic.contains(record->name + "::operator")) {
    // In an explicitly named conversion the conversion-type-id is the
    // deduction target. It is not a function argument at the call site.
    auto target = ctx.make(N::Unresolved, loc, conversion);
    auto set = visible_functions(qualified);
    std::erase_if(set, [](auto f) { return f->function_template; });
    for (auto f : specialize(record->name + "::operator", {}, {target}, loc,
                             nullptr, object))
      if (f->result == conversion)
        set.push_back(f);
    if (!set.empty()) {
      auto result = ctx.make(N::Function, loc, nullptr, {object}, qualified);
      result->bits = qualified_call;
      result->access_through = naming;
      block_calls[result].functions = std::move(set);
      return result;
    }
  }
  if (!assignment && !ctx.overloads.contains(qualified) &&
      !ctx.generic.contains(qualified))
    diagnostic(loc, "'" + record->name + "' has no member named '" + name + "'",
               "E.lookup.member");
  auto result = ctx.make(N::Function, loc, nullptr, {object}, qualified);
  result->bits = qualified_call;
  result->access_through = naming;
  if (read_arguments && ctx.generic.contains(qualified) && is("<"))
    explicit_template_args[result] = template_args();
  // A single static function is already a function lvalue. Retaining
  // an artificial overload set here would make auto and forwarding
  // references depend on a target type that does not exist yet.
  if (!assignment && !is("(")) {
    auto limit = definition_epoch();
    Function *selected = nullptr;
    if (!visible_template(qualified, limit)) {
      auto set = visible_functions(qualified, limit);
      if (set.size() == 1 && set.front()->is_static && eligible(set.front()))
        selected = set.front();
    } else if (explicit_address(result))
      selected = select_address(result);
    if (selected && selected->is_static) {
      require_access(*selected, loc, naming);
      if (selected->is_deleted)
        diagnostic(loc, selected->deleted_diagnostic(qualified),
                   "E.overload.deleted");
      if (selected->result->placeholder())
        require_body(selected, loc);
      is_noexcept(selected);
      result->fn = selected;
      result->type = selected->type(ty);
      result->lvalue = true;
      if (!evaluate_object(object, self))
        result->children.clear();
    }
  }
  return result;
}
void OverloadProbe::exclude(const vector<LookupExclusion> &items, bool adl) {
  for (auto &item : items) {
    if (log.full())
      break;
    log.record(item.event(attempt, adl));
  }
}

void OverloadProbe::reject(const Template &def, string_view reason,
                           const Error *error) {
  if (log.full() || !rejected.insert(&def).second)
    return;
  Json row{{"kind", "overload.candidate"},
           {"attempt", attempt},
           {"name", def.name},
           {"entity_id", def.first_declaration},
           {"location", def.loc.json()},
           {"template", true},
           {"outcome", "rejected"},
           {"reason", reason}};
  row["start"] = def.loc.json();
  if (!def.body.empty())
    row["end"] = def.body.back().loc.json();
  if (error)
    row["diagnostic"] = Json{{"code", error->code},
                             {"location", error->loc.json()},
                             {"message", error->what()}};
  log.record(std::move(row));
}

unsigned OverloadProbe::candidate(const Function &fn, string_view outcome,
                                  string_view reason, int argument,
                                  const vector<int> *ranks) {
  if (log.full())
    return 0;
  Json::Array params;
  for (auto param : fn.params)
    params.emplace_back(param->type ? param->type->name : "?");
  Json row{{"kind", "overload.candidate"},
           {"attempt", attempt},
           {"name", fn.name},
           {"location", fn.loc.json()},
           {"defined", fn.defined},
           {"template", fn.function_template},
           {"parameters", std::move(params)},
           {"variadic", fn.variadic},
           {"deleted", fn.is_deleted},
           {"outcome", outcome}};
  if (fn.first_declaration)
    row["entity_id"] = fn.first_declaration;
  if (fn.result)
    row["result"] = fn.result->name;
  if (fn.source_begin && fn.source_end) {
    row["start"] = Json{{"site_id", fn.source_begin}};
    row["end"] = Json{{"site_id", fn.source_end}};
  }
  if (fn.pattern) {
    row["start"] = fn.pattern->loc.json();
    if (!fn.pattern->body.empty())
      row["end"] = fn.pattern->body.back().loc.json();
  }
  if (!reason.empty())
    row["reason"] = reason;
  if (argument >= 0)
    row["argument"] = argument;
  if (ranks)
    row["ranks"] = Json::Array(ranks->begin(), ranks->end());
  row["added_by_adl"] = added_by_adl.contains(&fn);
  auto id = log.record(std::move(row));
  if (id && !fn.defined)
    ctx.observed_declarations[&fn].push_back(id);
  return id;
}

void OverloadProbe::finish(string_view outcome, unsigned selected) {
  Json event{
      {"kind", "overload.end"}, {"attempt", attempt}, {"outcome", outcome}};
  if (selected)
    event["selected"] = selected;
  log.record(std::move(event));
}

// [over.match.best] and [over.over] share the ordering of corresponding
// functions. An address compares the entire function type. A call uses
// only the parameter types supplied by its arguments.
std::optional<bool> Parser::prefer_function(Function *a, Function *b,
                                            size_t count, FunctionOrder use,
                                            string_view &loss) {
  bool reverse = use == FunctionOrder::Reversed;
  loss = "constraint-order";
  if (!a->function_template) {
    // [over.match.best] Constraints only order corresponding ordinary
    // declarations. Reversal does not change their declared signatures.
    if ((a->constrained || b->constrained) && a->variadic == b->variadic &&
        std::ranges::equal(a->params, b->params, [](auto x, auto y) {
          return x->type->plain == y->type->plain;
        })) {
      if (a->constrained != b->constrained)
        return a->constrained;
      auto pattern = [&](Function *f) {
        return member_constraint_pattern(f->loc, ctx.member_constraints.at(f));
      };
      if (ctx.member_constraints.contains(a) &&
          ctx.member_constraints.contains(b)) {
        if (more_constrained(pattern(a), pattern(b)))
          return true;
        if (more_constrained(pattern(b), pattern(a)))
          return false;
      }
    }
  } else {
    loss = "template-order";
    bool comparable = true;
    if (a->pattern && b->pattern) {
      auto order = order_call_templates(*this, *a->pattern, *b->pattern, count,
                                        reverse, use == FunctionOrder::Address);
      if (order) {
        if (*order > 0 || *order < 0)
          return *order > 0;
        comparable = *order == 0;
      } else if (a->template_order != b->template_order)
        return a->template_order > b->template_order;
    }
    loss = "constraint-order";
    vector<size_t> reorder;
    if (comparable && (a->constrained || b->constrained) && a->pattern &&
        b->pattern)
      comparable = constraint_parameters(*this, *a->pattern, *b->pattern,
                                         reverse ? &reorder : nullptr);
    if (comparable && a->constrained != b->constrained)
      return a->constrained;
    if (comparable && a->constrained && a->pattern && b->pattern) {
      const Template *other = b->pattern;
      std::optional<Template> adjusted;
      if (!reorder.empty()) {
        adjusted = *other;
        for (size_t i = 0; i < reorder.size(); ++i)
          adjusted->params[i] = other->params[reorder[i]];
        other = &*adjusted;
      }
      if (more_constrained(*a->pattern, *other))
        return true;
      if (more_constrained(*other, *a->pattern))
        return false;
    }
  }
  return {};
}

// [over.ics.rank] A positive result favors the first sequence. This
// comparison is shared by real overloads and fictional deduction guides.
std::partial_ordering Parser::compare_conversions(Expr operand, Ty first, int a,
                                                  Ty second, int b,
                                                  bool compare_category,
                                                  bool user_conversion) {
  using Order = std::partial_ordering;
  if (!operand->type && operand->kind == N::Init && first && second) {
    auto left = first->ref() ? first->elem : first;
    auto right = second->ref() ? second->elem : second;
    auto x = initializer_list_element(left);
    auto y = initializer_list_element(right);
    if (bool(x) != bool(y))
      return x ? Order::greater : Order::less;

    // Compare initialized counts before the worst element conversion.
    // An array of unknown bound initializes exactly the supplied elements.
    if (left->array() && right->array() && left->elem == right->elem &&
        left->count != right->count) {
      auto length = [&](Ty t) {
        return t->count ? size_t(t->count) : operand->children.size();
      };
      bool better = length(left) != length(right) ? length(left) < length(right)
                                                  : bool(left->count);
      return better ? Order::greater : Order::less;
    }
    if (left->array())
      x = left->elem;
    if (right->array())
      y = right->elem;
    if (a == b && x && y) {
      if (x != y) {
        // [over.ics.list] Keep the sources of the worst conversions.
        // Equal ranks can hide different conversion functions or base
        // adjustments. Never let the first such element decide the call.
        // CWG 2492 is open. Compare at corresponding positions and keep
        // the tie if two elements would prefer opposite candidates.
        bool favor_first = false, favor_second = false, shared = false;
        for (auto item : operand->children) {
          int i = rank(item, x, user_conversion, RankUse::Candidate);
          int j = rank(item, y, user_conversion, RankUse::Candidate);
          if (i != a && j != b)
            continue;
          shared |= i == a && j == b;
          auto order =
              compare_conversions(item, x, i, y, j, true, user_conversion);
          favor_first |= order > 0;
          favor_second |= order < 0;
          if (favor_first && favor_second)
            break;
        }
        // The worst sequence can come entirely from an omitted array
        // element. No explicit element represents both sequences then.
        if (shared && favor_first != favor_second)
          return favor_first ? Order::greater : Order::less;
      }
      return order_references(first, second, compare_category);
    }
  }
  if (a != b)
    return a < b ? Order::greater : Order::less;
  if (!first || !second || first == second)
    return Order::equivalent;

  // Only the same user-defined conversion allows comparison of the
  // final standard sequences. Its result determines the value category.
  Node converted{N::Unresolved, operand->loc};
  if (a == 4) {
    auto scalar = [](Ty t) { return (t->ref() ? t->elem : t)->scalar(); };
    if (!operand->type && operand->kind == N::Init &&
        operand->children.size() == 1 && operand->arg()->type &&
        scalar(first) && scalar(second))
      operand = operand->arg();
    if (!operand->type) {
      auto left = first->ref() ? first->elem : first;
      auto right = second->ref() ? second->elem : second;
      if (!left->object() || left->plain != right->plain)
        return Order::equivalent;
      converted.type = left->plain;
      operand = &converted;
    }
    auto selected = [&](Ty dest) {
      // A conversion function can be available for both destinations
      // but lose to a constructor for one of them. Compare the actual
      // winning sequences, including deleted candidates.
      auto result =
          dest->ref() || (dest->object() && operand->type->plain != dest->plain)
              ? select_initialization(operand, dest)
              : select_conversion(operand, dest);
      return result ? *result : result.error().deleted;
    };
    auto fn = selected(first);
    if (fn != selected(second))
      return Order::equivalent;
    Ty type;
    if (fn && !fn->ctor)
      type = fn->result;
    else {
      // Converting constructors produce a prvalue of the common class.
      auto left = first->ref() ? first->elem : first;
      auto right = second->ref() ? second->elem : second;
      if (!left->object() || left->plain != right->plain)
        return Order::equivalent;
      type = left->plain;
    }
    call_result(converted, type);
    operand = &converted;
    auto final_rank = [&](Ty dest) {
      return standard_rank(rank(operand, dest, false), operand, dest);
    };
    int left = final_rank(first), right = final_rank(second);
    if (left != right)
      return left < right ? Order::greater : Order::less;
  }
  if (better_standard_conversion(operand, second, first))
    return Order::less;
  if (better_standard_conversion(operand, first, second))
    return Order::greater;
  return order_references(first, second, compare_category);
}

Parser::Selection Parser::best_overload(const Overloads &set, const Args &args,
                                        Expr object, bool user_conversion,
                                        OperatorCandidates *operators,
                                        Ty conversion_target,
                                        const BlockFunctions *block,
                                        OverloadProbe *probe) {
  struct Match {
    Function *fn;
    vector<int> score;
    Ty receiver;
    bool rewritten, reversed;
    int result_rank;
    string_view loss;
    bool repeated_default = false;
  };
  vector<Match> viable;
  bool explicit_copy = false;
  // [over.ics.rank] Direct binding with added top-level cv is still
  // an exact match. Compare cv only when both sequences bind references.
  auto conversion_rank = [&](Expr argument, Ty parameter,
                             RankUse use = RankUse::Candidate,
                             bool *copy = nullptr) {
    int cost = rank(argument, parameter, user_conversion, use, copy);
    return standard_rank(cost, argument, parameter);
  };
  // [over.match.oper], [over.match.copy] Align a non-member operator's
  // or constructor's first parameter with a competing member's object
  // parameter. A constructor has no implicit object argument.
  auto aligned = [&](Function *f) { return object && (!f->owner || f->ctor); };
  auto parameters = [&](Function *f) {
    return f->non_object_parameters().subspan(
        size_t(aligned(f) && !f->params.empty()));
  };
  auto collect = [&](const Overloads &candidates, Expr object, const Args &args,
                     bool rewritten, bool reversed) {
    for (auto f : candidates) {
      auto reject = [&](string_view reason, int argument = -1) {
        if (probe)
          probe->candidate(*f, "rejected", reason, argument);
      };
      if (f->defaulted_first() && f->is_deleted && transfer_member(*f) &&
          f->non_object_parameters().front()->type->k == K::RRef) {
        reject("deleted-defaulted-move");
        continue;
      }
      if (f->method() && !object && !f->ctor) {
        reject("missing-object");
        continue;
      }
      if (object && !f->accepts_implicit_object(object)) {
        reject("object-qualifiers");
        continue;
      }
      if (aligned(f) && f->params.empty() && !(f->ctor && f->variadic)) {
        reject("missing-operand");
        continue;
      }
      auto params = parameters(f);
      if (args.size() > params.size() && !f->variadic) {
        reject("too-many-arguments");
        continue;
      }
      if (args.size() < params.size()) {
        auto defaults =
            block && block->parameters.contains(f)
                ? std::span<Variable *const>(block->parameters.at(f))
                : params;
        if (!defaults[args.size()]->has_initializer()) {
          reject("too-few-arguments");
          continue;
        }
      }
      if (!eligible(f)) {
        reject("constraints");
        continue;
      }
      vector<int> score;
      Ty receiver = nullptr;
      // Only the built-in logical operators use contextual conversion.
      // An ordinary bool parameter still needs an implicit conversion.
      auto use = operators && operators->logical == f ? RankUse::ContextualBool
                                                      : RankUse::Candidate;
      if (object) {
        int r = 0;
        if (f->ctor && f->params.empty()) {
          r = 8;
        } else if (f->explicit_object() || aligned(f)) {
          receiver = f->params.front()->type;
          r = conversion_rank(object, receiver, use);
          if (r >= 99) {
            reject("object-conversion");
            continue;
          }
        } else if (f->implicit_object() && !f->ctor) {
          // [over.match.funcs] Conversion members and members introduced
          // by a using-declaration use the implied object's class.
          auto type = f->owner->type;
          if (f->name.contains("::operator "))
            type = object->type->plain;
          else if (object->type->object() && object->type->record != f->owner)
            if (auto entry = member_introduction(object->type->record, f->owner,
                                                 unqualified(f->name)))
              type = entry->scope->type;
          receiver = ty.ref(ty.qualify(type, f->is_const, f->is_volatile),
                            f->ref_qualifier == K::RRef);
          if (object->type->plain != type)
            r = 2;
        }
        score.push_back(r);
      }
      bool ok = true;
      for (size_t i = 0; i < args.size(); ++i) {
        int r = 8;
        if (i < params.size()) {
          auto param = params[i]->type;
          bool copy = !i && f->ctor && f->owner && !args[i]->type &&
                      args[i]->kind == N::Init && param->ref() &&
                      param->elem->plain == f->owner->type;
          r = conversion_rank(args[i], param, use,
                              copy ? &explicit_copy : nullptr);
        }
        if (r >= 99) {
          reject("argument-conversion", int(i));
          ok = false;
          break;
        }
        score.push_back(r);
      }
      int result_rank = 0;
      if (ok && conversion_target && !f->ctor) {
        Node value{N::Unresolved, object->loc, nullptr};
        call_result(value, f->result);
        result_rank = conversion_rank(&value, conversion_target);
        if (result_rank >= 99) {
          reject("result-conversion");
          continue;
        }
      }
      if (ok) {
        // [over.match.best.general] Two declarations of one C function
        // are one candidate. Only viable declarations participate, so a
        // default in just one scope can still make that declaration win.
        if (f->c_link) {
          auto same = std::ranges::find_if(viable, [&](const Match &m) {
            return m.rewritten == rewritten && m.reversed == reversed &&
                   same_entity(m.fn, f);
          });
          if (same != viable.end()) {
            if (same->fn != f && args.size() < params.size())
              same->repeated_default = true;
            if (f->defined && !same->fn->defined)
              same->fn = f;
            continue;
          }
        }
        // Keep scores in source operand order even when the implicit
        // object is the right operand of a synthesized comparison.
        if (reversed)
          std::ranges::reverse(score);
        viable.push_back(
            {f, std::move(score), receiver, rewritten, reversed, result_rank});
      }
    }
  };
  collect(set, object, args, false, false);
  if (operators) {
    collect(operators->forward, object, args, true, false);
    if (!operators->reverse.empty())
      collect(operators->reverse, args.front(), {object}, true, true);
  }
  if (viable.empty()) {
    if (probe)
      probe->finish("no-match");
    return std::unexpected(
        Rejection{OverloadFailure::NoMatch, nullptr, explicit_copy});
  }
  auto parameter = [&](const Match &m, size_t i) -> Ty {
    if (m.reversed)
      i = 1 - i;
    if (object && !i)
      return m.receiver;
    i -= size_t(object != nullptr);
    auto params = parameters(m.fn);
    return i < params.size() ? params[i]->type : nullptr;
  };
  // Only the winning pass compares successfully against every other
  // candidate. Its comparisons overwrite all tentative loss reasons.
  auto better = [&](const Match &a, Match &b) {
    b.loss = "conversion-sequence";
    bool less = false;
    for (size_t i = 0; i < a.score.size(); ++i) {
      // [over.ics.scs] A static member's implicit object conversion
      // ties other standard sequences and beats a user-defined one.
      bool comparing_object = object && i == 0;
      if (comparing_object && !conversion_target &&
          (!a.receiver || !b.receiver)) {
        if (a.score[i] >= 4)
          return false;
        less |= b.score[i] >= 4;
        continue;
      }
      auto operand =
          comparing_object ? object : args[i - size_t(object != nullptr)];
      auto unqualified = [&](const Match &m) {
        return object && !m.fn->ctor && i == size_t(m.reversed) &&
               m.fn->implicit_object() && m.fn->ref_qualifier == K::Void;
      };
      auto preference = compare_conversions(
          operand, parameter(a, i), a.score[i], parameter(b, i), b.score[i],
          !unqualified(a) && !unqualified(b), user_conversion);
      if (preference < 0)
        return false;
      less |= preference > 0;
    }
    if (less)
      return true;
    // [over.match.best.general] Compare the final standard conversions
    // only after the implicit object conversions tie.
    if (conversion_target && !a.fn->ctor && !b.fn->ctor) {
      if (a.result_rank != b.result_rank)
        return a.result_rank < b.result_rank;
      if (better_result_conversion(conversion_target, a.fn->result,
                                   b.fn->result))
        return true;
      if (better_result_conversion(conversion_target, b.fn->result,
                                   a.fn->result))
        return false;
    }
    b.loss = "non-template-preferred";
    if (a.fn->function_template != b.fn->function_template)
      return !a.fn->function_template;
    if (a.fn->ctor != b.fn->ctor)
      return false;
    // A derived constructor wins the tie for matching parameter types
    // at each supplied argument. Defaulted trailing parameters may differ.
    b.loss = "derived-constructor";
    if (a.fn->ctor && b.fn->ctor && a.fn->owner != b.fn->owner) {
      auto same = [&](size_t i) {
        auto at = [i](Function *f) {
          return i < f->params.size() ? f->params[i]->type->plain : nullptr;
        };
        return at(a.fn) == at(b.fn);
      };
      bool corresponding = true;
      for (size_t i = 0; i < a.score.size(); ++i)
        corresponding &= same(i);
      if (corresponding && a.fn->owner->offset_to(b.fn->owner, false) != -1)
        return true;
      if (corresponding && b.fn->owner->offset_to(a.fn->owner, false) != -1)
        return false;
    }
    auto order = a.reversed != b.reversed ? FunctionOrder::Reversed
                                          : FunctionOrder::Call;
    auto count = args.size() + size_t(aligned(a.fn) && aligned(b.fn));
    if (auto preference = prefer_function(a.fn, b.fn, count, order, b.loss))
      return *preference;
    if (a.rewritten != b.rewritten)
      return !a.rewritten;
    return !a.reversed && b.reversed;
  };
  Function *best = nullptr;
  for (auto &a : viable) {
    bool wins = true;
    for (auto &b : viable)
      if ((a.fn != b.fn || a.reversed != b.reversed ||
           a.rewritten != b.rewritten) &&
          !better(a, b)) {
        wins = false;
        break;
      }
    if (wins) {
      // The duplicate-default restriction applies only to the winner.
      if (a.repeated_default)
        break;
      best = a.fn;
      if (operators) {
        operators->rewritten = a.rewritten;
        operators->reversed = a.reversed;
      }
      break;
    }
  }
  if (probe) {
    unsigned winner = 0;
    for (auto &m : viable) {
      auto id = probe->candidate(*m.fn,
                                 !best          ? "viable"
                                 : m.fn == best ? "selected"
                                                : "worse",
                                 best && m.fn != best ? m.loss : string_view{},
                                 -1, &m.score);
      if (m.fn == best)
        winner = id;
    }
    probe->finish(!best              ? "ambiguous"
                  : best->is_deleted ? "deleted"
                                     : "selected",
                  winner);
  }
  if (!best)
    return std::unexpected(Rejection{OverloadFailure::Ambiguous});
  if (best->is_deleted)
    return std::unexpected(Rejection{OverloadFailure::Deleted, best});
  return best;
}

Function *Parser::resolve(const Overloads &set, const Args &args, Expr object,
                          Loc loc, string name, const BlockFunctions *block,
                          OverloadProbe *probe) {
  auto selected =
      best_overload(set, args, object, true, nullptr, nullptr, block, probe);
  if (selected)
    return *selected;
  if (selected.error().kind == OverloadFailure::NoMatch) {
    string signature = name + "(";
    for (size_t i = 0; i < args.size(); ++i) {
      if (i)
        signature += ", ";
      signature += args[i]->type ? args[i]->type->name : "{...}";
    }
    diagnostic(loc, "no viable overload for '" + signature + ")'",
               "E.overload.none");
  }
  if (selected.error().kind == OverloadFailure::Ambiguous)
    diagnostic(loc, "ambiguous overload for '" + name + "'",
               "E.overload.ambiguous");
  diagnostic(loc, selected.error().deleted->deleted_diagnostic(name),
             "E.overload.deleted");
}
Expr Parser::invoke(Function *f, Args args, Expr object, Loc loc,
                    const BlockFunctions *block, Record *constructed,
                    Record *lookup) {
  if (!unevaluated)
    complete_class(f->result, loc);
  for (auto v : f->params)
    complete_class(v->type, loc);
  if (f->is_deleted)
    diagnostic(loc, f->deleted_diagnostic(f->name), "E.overload.deleted");
  Record *through = object && object->type ? object->type->record : nullptr;
  if (object && object->access_through)
    through = object->access_through;
  if (!spliced_access)
    require_access(*f, loc, constructed ? constructed : through, lookup);
  spliced_access = false;
  is_noexcept(f);
  if (f->immediate && f->name.starts_with("std::meta::") && args.empty()) {
    auto &store = reflections(ctx);
    auto info = [&](uint64_t id) { return ctx.literal(loc, ty[K::Info], id); };
    if (f->name == "std::meta::current_function")
      return info(store.function(fn));
    if (f->name == "std::meta::current_class")
      return info(owner ? store.type(owner->type) : 0);
    if (f->name == "std::meta::current_namespace")
      return info(store.space(ns));
    if (f->name == "std::meta::access_context::current") {
      auto id = fn      ? store.function(fn)
                : owner ? store.type(owner->type)
                        : store.space(ns);
      return ctx.make(N::Init, loc, f->result, {info(id), info(0)});
    }
  }
  if (f->source_location)
    return source_location(f->result, loc, fn ? unqualified(fn->name) : "");
  return form_call(f, std::move(args), object, loc, block, lookup);
}

Expr Parser::form_call(Function *f, Args args, Expr object, Loc loc,
                       const BlockFunctions *block, Record *lookup) {
  if (!unevaluated || f->result->placeholder())
    require_body(f, loc);
  if (f->result->placeholder())
    diagnostic(loc, "call before return type deduction");
  if (!unevaluated) {
    if (f->result->object())
      require_destructor(f->result, loc);
    for (auto v : f->params)
      if (v->type->object())
        require_destructor(v->type, loc);
  }
  if (!f->defined && !f->c_link && !f->no_throw)
    ctx.exceptions = true;
  if (f->explicit_object()) {
    if (!object)
      diagnostic(loc, "explicit object member requires an object",
                 "E.object.missing");
    args.insert(args.begin(), object);
  }
  const auto &defaults = block && block->parameters.contains(f)
                             ? block->parameters.at(f)
                             : f->params;
  auto supplied = args.size();
  while (args.size() < f->params.size()) {
    auto init = parameter_default(defaults[args.size()], loc);
    args.push_back(
        default_at(init, loc, fn ? string_view(fn->name) : string_view{}));
  }
  for (size_t i = 0; i < args.size(); ++i) {
    if (i < f->params.size())
      args[i] = copy_initialize(f->params[i]->type, args[i]);
    else
      args[i] = default_promotion(args[i]);
  }
  if (f->implicit_object() && !f->ctor) {
    if (!object)
      diagnostic(loc, "call to non-static member requires an object");
    if (object->type->object() && object->type->record != f->owner) {
      auto adjust = [&](Record *base, int delta) {
        if (delta < 0)
          diagnostic(loc, "ambiguous or inaccessible base member",
                     "E.class.conversion");
        object = base_cast(object,
                           ty.qualify(base->type, object->type->is_const,
                                      object->type->is_volatile,
                                      object->type->is_unaligned),
                           delta);
      };
      auto id = unqualified(f->name);
      auto from = object->type->record;
      auto delta = member_offset(from, f->owner, id, lookup);
      // A using-declaration can leave the declaring class ambiguous
      // until overload resolution chooses the implicit object member.
      // Walk the qualified path in two steps, including virtual bases.
      if (delta < 0 && lookup && lookup != from && lookup != f->owner &&
          member_introduction(lookup, f->owner, id)) {
        adjust(lookup, base_offset(from, lookup));
        delta = member_offset(lookup, f->owner, id, lookup);
      }
      adjust(f->owner, delta);
    }
    args.insert(args.begin(), object);
  }
  auto e = ctx.make(f->ctor ? N::Construct : N::Call, loc, nullptr,
                    std::move(args), f->name);
  e->fn = f;
  if (supplied < f->params.size() && ctx.opt.track_definitions()) {
    auto &used = ctx.used_defaults[e];
    for (size_t i = supplied; i < f->params.size(); ++i)
      used.push_back(defaults[i]->init);
  }
  call_result(*e, f->ctor ? f->owner->type : f->result);
  return e;
}
namespace {
// [over.call.object] A surrogate participates in overload resolution as
// a free function. Its first parameter represents conversion of the
// object. Only the selected conversion and indirect call enter the AST.
struct SurrogateCall {
  Function *source;
  Function candidate;
  vector<Variable> parameters;

  SurrogateCall(SurrogateCall &&) = default;
  SurrogateCall(Function &conversion, Ty signature) : source(&conversion) {
    candidate.name = conversion.name;
    candidate.loc = conversion.loc;
    candidate.result = signature->elem;
    candidate.variadic = signature->variadic;
    parameters.resize(signature->params.size() + 1);
    parameters.front().type = conversion.result;
    for (size_t i = 0; i < signature->params.size(); ++i)
      parameters[i + 1].type = signature->params[i];
    for (auto &parameter : parameters) {
      parameter.storage = Storage::Parameter;
      candidate.params.push_back(&parameter);
    }
  }
};
} // namespace

Expr Parser::call(Expr callee, Args args, Loc loc,
                  const vector<TemplateArgument> *resolved) {
  if (resolved) {
    auto can_name_template = [&] {
      if (unqualified_calls.contains(callee) ||
          ctx.generic.contains(callee->text))
        return true;
      auto extra = additional_sets.find(callee);
      return extra != additional_sets.end() &&
             std::ranges::any_of(extra->second, [&](const string &path) {
               return ctx.generic.contains(path);
             });
    };
    if (callee->kind != N::Function || !can_name_template())
      diagnostic(loc, "expected a function template-id", "E.template");
  }
  vector<SurrogateCall> surrogates;
  if (callee->kind != N::Function && callee->type && callee->type->object()) {
    for (auto method :
         conversion_candidates(callee, nullptr, false, IntegralContext::None)) {
      if (method->function_template)
        continue;
      Ty result = method->result;
      auto type = result->ref() ? result->elem : result;
      if (type->ptr())
        type = type->elem;
      if (type->k != K::Fn)
        continue;
      // A virtual base can be visited along several paths. Distinct
      // conversion declarations can produce identical surrogate signatures.
      if (method->accepts_implicit_object(callee) && eligible(method) &&
          std::ranges::find(surrogates, method, &SurrogateCall::source) ==
              surrogates.end())
        surrogates.emplace_back(*method, type);
    }
    if (surrogates.empty())
      callee = member(callee, "operator()", loc, false, false);
    else {
      auto record = callee->type->record;
      auto owner = member_owner(record, "operator()", loc);
      auto name = (owner ? owner : record)->name + "::operator()";
      callee = ctx.make(N::Function, loc, nullptr, {callee}, name);
      callee->access_through = record;
    }
  }
  if (callee->kind == N::Function) {
    string name = callee->text;
    auto object = callee->children.empty() ? nullptr : callee->arg();
    auto written = explicit_template_args.find(callee);
    TemplateArguments explicit_list =
        resolved ? TemplateArguments(*resolved)
                 : TemplateArguments(written == explicit_template_args.end()
                                         ? nullptr
                                         : &written->second);
    auto block =
        block_calls.contains(callee) ? &block_calls.at(callee) : nullptr;
    bool spliced = callee->bits == 2 && callee->fn;
    if (object && !explicit_list.specified && !spliced && !block &&
        name.ends_with("::operator=") && !ctx.overloads.contains(name) &&
        !ctx.generic.contains(name)) {
      if (args.size() != 1)
        diagnostic(loc, "assignment requires one source argument",
                   "E.overload.none");
      auto result = assign("=", object, args.front(), loc);
      // Explicit call syntax sequences the receiver first, unlike the
      // assignment expression which evaluates the right operand first.
      if (result->kind == N::Assign)
        result->text = "operator=";
      return result;
    }
    std::optional<OverloadProbe> observation;
    if (auto log = ctx.opt.overloads; log &&
                                      (log->name.empty() || log->name == name ||
                                       log->name == unqualified(name)) &&
                                      !log->full()) {
      Json::Array arguments;
      for (auto arg : args)
        arguments.emplace_back(arg->type ? arg->type->name : "{...}");
      Json event{{"kind", "overload.begin"},
                 {"location", callee->loc.json()},
                 {"name", name},
                 {"arguments", std::move(arguments)},
                 {"object", object != nullptr}};
      if (auto context = semantic_context(); context.definition) {
        event["definition_epoch"] = context.definition;
        event["instantiation_epoch"] = context.instantiation;
      }
      auto id = log->record(std::move(event));
      observation.emplace(OverloadProbe{ctx, *log, id});
      if (auto it = lookup_exclusions.find(callee);
          it != lookup_exclusions.end())
        observation->exclude(it->second, false);
    }
    auto probe = observation ? &*observation : nullptr;
    CandidateDefaults used;
    auto defaults = ctx.opt.track_definitions() ? &used : nullptr;
    bool ordinary = unqualified_calls.contains(callee);
    auto limit = definition_epoch();
    auto pinned = pinned_templates.find(callee);
    auto candidates = [&](const string &path) {
      if (pinned != pinned_templates.end() && pinned->second) {
        ReflectedFunctions rf{pinned->second};
        return specialize(path, explicit_list, args, loc, nullptr, object,
                          nullptr, false, limit, probe,
                          TemplateLookup::Ordinary, defaults, &rf);
      }
      return functions(path, args, loc, explicit_list, nullptr, object, nullptr,
                       false, limit, probe, TemplateLookup::Ordinary, defaults);
    };
    auto set = spliced ? Overloads{callee->fn}
               : block ? block->functions
                       : candidates(name);
    if (object && object->type->object() && !explicit_list.specified &&
        !spliced && !block && name.ends_with("::operator="))
      ctx.include_assignments(object->type->record, set);
    if (auto extra = additional_sets.find(callee);
        extra != additional_sets.end()) {
      for (auto &path : extra->second)
        for (auto candidate : candidates(path))
          if (std::ranges::find(set, candidate) == set.end())
            set.push_back(candidate);
    }
    if (ordinary && !callee->parenthesized) {
      set = argument_lookup(
          unqualified(name), args, loc, explicit_list, std::move(set), probe,
          defaults, callee->type_dependence == TypeDependence::Dependent);
      if (set.empty() && (block_calls.contains(callee) ||
                          (!visible_template(name, limit) &&
                           visible_functions(name, limit).empty()))) {
        if (probe)
          probe->finish("not-found");
        diagnostic(callee->loc, "use of undeclared identifier '" + name + "'",
                   "E.lookup.name");
      }
    }
    for (auto &entry : surrogates)
      set.push_back(&entry.candidate);
    auto chosen = resolve(set, args, object, loc, name, block, probe);
    for (auto &entry : surrogates)
      if (chosen == &entry.candidate) {
        auto target = invoke(entry.source, {}, object, loc);
        return call(target, std::move(args), loc);
      }
    // Test the written arguments before conversions and default
    // arguments replace them. A containing call can itself need ADL.
    bool fixed = limit && !object && !chosen->owner && !spliced && !resolved &&
                 callee->type_dependence != TypeDependence::Dependent &&
                 fixed_call(args, explicit_list);
    spliced_access = spliced;
    auto result = invoke(chosen, std::move(args), object, loc, block, nullptr,
                         callee->access_through);
    if (fixed && result->kind == N::Call)
      result->type_dependence = TypeDependence::Independent;
    if (defaults && result->fn == chosen) {
      auto it = used.find(chosen);
      if (it != used.end())
        ctx.used_template_defaults.emplace(result, std::move(it->second));
    }
    if (chosen->is_virtual && result->kind == N::Call)
      result->bits = callee->bits == 1;
    if (chosen->is_static && evaluate_object(object, self)) {
      auto sequenced =
          ctx.make(N::Binary, loc, result->type, {object, result}, ",");
      sequenced->lvalue = result->lvalue;
      sequenced->xvalue = result->xvalue;
      return sequenced;
    }
    return result;
  }
  bool bound = callee->kind == N::MemberAccess && callee->type->k == K::Fn;
  if (!bound) {
    callee = decay(callee);
    if (!callee->type->ptr() || callee->type->elem->k != K::Fn)
      diagnostic(loc, "called expression is not a function");
  }
  auto type = bound ? callee->type : callee->type->elem;
  if (args.size() < type->params.size() ||
      (!type->variadic && args.size() != type->params.size()))
    diagnostic(loc, "wrong number of function pointer arguments");
  for (size_t i = 0; i < args.size(); ++i)
    args[i] = i < type->params.size()
                  ? copy_initialize(type->params[i], args[i])
                  : default_promotion(args[i]);
  args.insert(args.begin(), callee);
  Ty t = type->elem;
  if (!unevaluated) {
    complete_class(t, loc);
    if (t->object())
      require_destructor(t, loc);
    for (auto param : type->params)
      if (param->object())
        require_destructor(param, loc);
  }
  auto e = ctx.make(N::Indirect, loc, nullptr, std::move(args));
  call_result(*e, t);
  return e;
}
void Parser::prepare_transfer(Ty type, bool assignment, bool rvalue,
                              bool const_source, const Loc &loc, Expr use) {
  if (type->array())
    return prepare_transfer(type->elem, assignment, rvalue, const_source, loc,
                            use);
  if (!type->object())
    return;
  auto plan = transfer_for(type, assignment, rvalue, const_source);
  if (plan.ambiguous)
    diagnostic(loc, "ambiguous special member call", "E.overload.ambiguous");
  if (plan.deleted) {
    string msg = assignment ? "use of deleted assignment operator"
                            : "use of deleted copy or move constructor";
    if (plan.selected && !plan.selected->deletion_message.empty())
      msg += ": " + plan.selected->deletion_message;
    diagnostic(loc, std::move(msg),
               assignment ? "E.assign.deleted" : "E.copy.deleted");
  }
  if (plan.selected)
    require_access(*plan.selected, loc, type->record);
  if (!unevaluated && use && !assignment && !plan.method &&
      ctx.opt.track_definitions())
    ctx.used_transfers.try_emplace(
        use, TransferUse{type, loc, plan.move, plan.const_source});
  if (plan.trivial && plan.no_throw)
    return;
  require_transfer_parts(type, assignment, plan, loc, use);
}

void Parser::require_transfer_parts(Ty type, bool assignment,
                                    const Transfer &plan, const Loc &loc,
                                    Expr use) {
  // transfer_for has already checked each subobject in the context of
  // the enclosing special member. Only the outer call is made from the
  // use site. Requiring a delayed body must not recheck access there.
  auto materialize = [&](auto &&visit, Ty t, const Transfer &step,
                         Record *enclosing, Function *operation) -> void {
    // A trivial defaulted member may still have an explicit conditional
    // exception specification. Evaluate only the selected operation.
    if (step.selected && step.selected->defaulted_first() &&
        step.selected->explicit_noexcept) {
      is_noexcept(step.selected);
      if (unevaluated)
        return;
    }
    if (step.needs_arguments() || step.needs_assignment_call()) {
      auto method = step.method;
      is_noexcept(method);
      if (unevaluated) {
        if (step.by_value()) {
          auto copy = implicit_transfer(t->plain, step.argument_rvalue,
                                        step.const_source);
          require_transfer_parts(t, false, copy, loc, nullptr);
        } else {
          for (auto p : method->non_object_parameters().subspan(1))
            parameter_default(p, loc);
        }
        return;
      }
      auto &calls = ctx.transfer_calls[use];
      for (auto &call : calls)
        if (call.matches(step))
          return;
      if (step.needs_assignment_call()) {
        // [class.copy.assign] A qualified assignment can require a
        // parameter object, an explicit receiver or a discarded class
        // result. Use the ordinary argument and lifetime machinery.
        Parser p(ctx, {});
        p.owner = enclosing;
        p.fn = operation;
        p.template_depth = template_depth;
        auto object = ctx.make(N::Empty, loc, t);
        object->lvalue = true;
        auto from = ty.qualify(t->plain, step.const_source, t->is_volatile);
        auto arg = ctx.make(N::Empty, loc, from);
        arg->xvalue = step.argument_rvalue;
        arg->lvalue = !arg->xvalue;
        auto call = p.form_call(method, {arg}, object, loc);
        call->bits = 1;
        calls.push_back({call, arg, object});
        return;
      }
      // [class.copy.ctor] A subobject can need a constructor with
      // trailing default arguments. Bind its first parameter to the
      // source subobject at lowering time. All other arguments use
      // normal call initialization in the declaration's context.
      auto first = method->params.front()->type;
      auto arg = ctx.make(N::Empty, loc, first->elem);
      arg->lvalue = first->k == K::Ref;
      arg->xvalue = !arg->lvalue;
      calls.push_back({form_call(method, {arg}, nullptr, loc), arg, nullptr});
      return;
    }
    if (step.method) {
      if (unevaluated)
        is_noexcept(step.method);
      else
        require_body(step.method, loc);
      return;
    }
    if (!unevaluated && step.selected && step.selected->contracts &&
        !step.selected->body)
      return require_body(step.selected, loc);
    for (auto field : t->record->fields) {
      if (!assignment && t->record->abstract && field->is_virtual_base)
        continue;
      Ty part = field->type;
      while (part->array())
        part = part->elem;
      if (!part->object())
        continue;
      auto sub = transfer_for(part, assignment, step.move,
                              step.const_subobject(field, part));
      if (!sub.trivial || !sub.no_throw)
        visit(visit, part, sub, t->record, step.selected);
    }
  };
  materialize(materialize, type, plan, owner, fn);
}

// [over.match.copy] A conversion to the destination can supply the
// reference argument of a copy or move constructor. The implicit special
// members are represented by transfer plans and do not appear in the
// constructor overload set. Direct construction with a standard argument
// conversion takes priority over this user-defined conversion.
Function *Parser::direct_conversion(Ty target, const Args &args,
                                    const Overloads &constructors) {
  if (args.size() != 1 || !args[0]->type || !args[0]->type->object() ||
      args[0]->type->plain == target->plain)
    return nullptr;
  if (!constructors.empty()) {
    auto match = best_overload(constructors, args, nullptr, false);
    if (match || match.error().kind != OverloadFailure::NoMatch)
      return nullptr;
  }
  auto method = conversion_function(args[0], target, true);
  if (!method)
    return nullptr;
  auto result = method->result;
  return (result->ref() ? result->elem : result)->plain == target->plain
             ? method
             : nullptr;
}

Expr Parser::construct(Ty t, Args args, Loc loc, Conversion mode) {
  bool implicit = mode == Conversion::Implicit;
  complete_class(t, loc);
  if (t->incomplete())
    diagnostic(loc, "cannot construct incomplete type '" + t->name + "'");
  if (t->object()) {
    if (args.empty())
      return default_initialize(t, loc, true);
    // Form the complete constructor set before considering the fallback
    // to parenthesized aggregate initialization. This can require the
    // deletion status of an implicitly declared default constructor.
    if (t->record->default_form == DefaultConstructor::Implicit)
      complete_default(*t->record);
    string name = t->record->name + "::" + unqualified(t->record->name);
    auto set = implicit ? converting_constructors(name, args, loc)
                        : functions(name, args, loc);
    // [over.match.ctor] A single braced argument in parentheses can
    // initialize the parameter of an implicit copy/move constructor.
    // Consider those overloads before falling back to aggregate elements.
    if (args.size() == 1 && args[0]->kind == N::Init && !args[0]->type) {
      if (mode == Conversion::Direct) {
        SpecialMemberCandidates candidates(ty, t, SpecialOperation::Construct,
                                           set);
        auto match = best_overload(candidates.all(), args, nullptr);
        if (match) {
          auto ctor = *match;
          if (!candidates.implicit(ctor))
            return invoke_constructor(*t->record, ctor, std::move(args), loc);
          auto source = copy_initialize(ctor->params.front()->type, args[0]);
          return construct(t, {source}, loc);
        }
        if (match.error().kind != OverloadFailure::NoMatch)
          resolve(candidates.all(), args, nullptr, loc, name);
        if (match.error().explicit_copy)
          diagnostic(args[0]->loc,
                     "explicit constructor in copy-list-initialization",
                     "E.init.explicit");
      } else if (mode == Conversion::DirectList)
        restrict_nested_list(t, args, set);
    }
    if (args.size() == 1 && args.front()->type &&
        args.front()->type->plain == t->plain) {
      auto arg = args.front();
      if (!arg->lvalue && !arg->xvalue)
        return arg;
      auto plan = transfer_for(t, false, arg->xvalue, arg->type->is_const);
      if (plan.ambiguous)
        diagnostic(loc, "ambiguous copy or move constructor",
                   "E.overload.ambiguous");
      if (plan.deleted) {
        string msg = "use of deleted copy or move constructor";
        if (plan.selected && !plan.selected->deletion_message.empty())
          msg += ": " + plan.selected->deletion_message;
        diagnostic(loc, std::move(msg), "E.copy.deleted");
      }
      if (!plan.method) {
        auto init = ctx.make(N::Construct, loc, t, {arg}, "memberwise");
        prepare_transfer(t, false, arg->xvalue, arg->type->is_const, loc, arg);
        return init;
      }
      return invoke(plan.method, std::move(args), nullptr, loc);
    }
    // [over.match.ctor] A derived argument binds to the implicit copy/move
    // parameters by a standard conversion. Rank those parameters alongside
    // converting constructors before selecting the source subobject.
    if (args.size() == 1 && args[0]->type && args[0]->type->object()) {
      auto source = args[0]->type;
      complete_class(source, loc);
      if (auto offset = base_offset(source->record, t->record); offset >= 0) {
        SpecialMemberCandidates candidates(ty, t, SpecialOperation::Construct,
                                           std::move(set));
        auto selected = resolve(candidates.all(), args, nullptr, loc, name);
        if (!candidates.implicit(selected))
          return invoke_constructor(*t->record, selected, std::move(args), loc);
        auto base = ty.qualify(t->plain, source->is_const, source->is_volatile,
                               source->is_unaligned);
        return construct(t, {base_cast(args[0], base, offset)}, loc);
      }
    }
    if (implicit && set.empty())
      diagnostic(loc, "no converting constructor for '" + t->name + "'",
                 "E.type.conversion");
    if (!implicit)
      if (auto method = direct_conversion(t, args, set)) {
        auto converted = invoke(method, {}, args[0], loc);
        return construct(t, {converted}, loc);
      }
    if (!set.empty() || ctx.generic.contains(name)) {
      auto f = resolve(set, args, nullptr, loc, name);
      return invoke_constructor(*t->record, f, std::move(args), loc);
    }
    if (!t->record->aggregate())
      diagnostic(loc, "class '" + t->name + "' is not an aggregate",
                 "E.init.aggregate");
    return initialize_aggregate(t, args, loc, true);
  }
  return initialize(t, ctx.make(N::Init, loc, nullptr, std::move(args)), false);
}
} // namespace cf::front
