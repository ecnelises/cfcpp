#include "front/match.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
string_view access_name(Access access) {
  switch (access) {
  case Access::Public:
    return "public";
  case Access::Protected:
    return "protected";
  case Access::Private:
    return "private";
  }
  return {};
}

bool Record::aggregate() const {
  if (lambda || has_constructor_template || !inherited_bases.empty() ||
      !virtual_bases.empty() || polymorphic())
    return false;
  for (auto field : fields)
    if (field->access != Access::Public)
      return false;
  return std::ranges::none_of(methods, [](auto f) { return f->ctor; });
}

namespace {
bool grants_access(const Record *grantor, const Record *context,
                   const Function *function) {
  auto friend_function = [&](const Function *f) {
    return f &&
           (grantor->friend_functions.contains(f) ||
            (f->pattern && grantor->friend_templates.contains(f->pattern)));
  };
  if (friend_function(function))
    return true;
  for (auto r = context; r; r = r->enclosing) {
    if (r == grantor || grantor->friend_classes.contains(r) ||
        friend_function(r->enclosing_function))
      return true;
    if (auto primary = r->primary_template;
        primary && grantor->friend_templates.contains(primary))
      return true;
  }
  return false;
}

// A friend of an intermediate derived class may access a protected member
// through an object of that class or of a further derived class.
bool protected_path(const Record *r, const Record *declaring,
                    const Record *context, const Function *fn) {
  if (!r || r->offset_to(declaring, false) == -1)
    return false;
  if (grants_access(r, context, fn))
    return true;
  for (auto base : r->bases)
    if (protected_path(base->type->record, declaring, context, fn))
      return true;
  return false;
}
} // namespace

bool Record::permits(Access access, const Record *context,
                     const Function *function, const Record *through) const {
  if (access == Access::Public || grants_access(this, context, function))
    return true;
  if (access == Access::Private)
    return false;
  if (through)
    return protected_path(through, this, context, function);
  for (auto r = context; r; r = r->enclosing)
    if (r->offset_to(this, false) != -1)
      return true;
  return false;
}

bool Parser::accessible(Record *declaring, Access access,
                        Record *through) const {
  if (!declaring || access == Access::Public)
    return true;
  return !unrelated_access &&
         declaring->permits(access, friend_class ? friend_class : owner, fn,
                            through);
}

bool Parser::accessible_base(Record *derived, Record *base) const {
  if (!derived || !base || derived == base)
    return true;
  for (auto edge : derived->bases) {
    auto next = edge->type->record;
    if (next->offset_to(base, false) == -1)
      continue;
    if (accessible(derived, edge->access) && accessible_base(next, base))
      return true;
  }
  return false;
}

int Parser::base_offset(Record *derived, Record *base) const {
  int delta = derived->offset_to(base, false);
  if (delta < 0 || derived == base)
    return delta;
  // Access is checked after subobject identity. One public path to
  // a shared virtual base suffices even if an earlier path was private.
  for (auto edge : derived->bases) {
    auto next = edge->type->record;
    if (next->offset_to(base, false) == -1)
      continue;
    if (accessible(derived, edge->access) && base_offset(next, base) >= 0)
      return delta;
  }
  return -3;
}

std::optional<MemberIntroduction>
member_introduction(Record *lookup, Record *declaring, const string &id) {
  if (!lookup || !declaring || lookup == declaring || lookup->bases.empty())
    return {};
  // The nearest using-declaration governs access. It can name an
  // overload set that includes members introduced by another using.
  if (auto group = lookup->imports.find(id); group != lookup->imports.end())
    for (auto &entry : group->second)
      if (entry.declaring == declaring ||
          member_introduction(entry.declaring, declaring, id))
        return MemberIntroduction{lookup, entry.access};
  for (auto edge : lookup->bases)
    if (auto entry = member_introduction(edge->type->record, declaring, id))
      return entry;
  return {};
}

int Parser::member_offset(Record *derived, Record *base, const string &name,
                          Record *lookup) const {
  if (auto entry = member_introduction(lookup ? lookup : derived, base, name)) {
    // The private part of the path was checked at the using-declaration.
    // The use still needs an accessible introducing base and a unique
    // subobject containing the original member.
    int offset = base_offset(derived, entry->scope);
    return offset < 0 ? offset : derived->offset_to(base, false);
  }
  return base_offset(derived, base);
}

bool Parser::import_member(Ty base, const string &name, const Loc &loc,
                           bool type_only) {
  auto type = lookup_type(name);
  if (type_only && !type)
    diagnostic(loc, "using-declaration does not name a type '" + name + "'",
               "E.lookup.type");
  // [namespace.udecl] Only an enumerator may come from outside the
  // class hierarchy, including a scoped enumeration.
  if (!base || !base->object() || base->record == owner ||
      base_offset(owner, base->record) < 0) {
    auto item = type ? nullptr : lookup(name);
    if (!item || item->storage != Storage::Enumerator)
      diagnostic(loc, "using-declaration needs a base class or an enumerator",
                 "E.class.conversion");
    require_access(*item, loc);
    import_enumerator(item, loc);
    return true;
  }
  auto id = unqualified(name);
  if (type) {
    require_type_access(name, loc);
    alias(id, type, loc);
    note_using(id);
    return true;
  }
  auto source = member_owner(base->record, id, loc);
  if (!source)
    return false;
  auto key = source->name + "::" + id;
  // Access is checked when the name is introduced. The using-declaration
  // then governs how the member can be named through this derived class.
  if (auto field = lookup_field(source, id, loc))
    require_access(*field, loc, owner);
  else if (auto item = ctx.globals.find(key); item != ctx.globals.end()) {
    if (item->second->storage == Storage::Enumerator)
      require_enumerator_access(key, loc, base->record);
    require_access(*item->second, loc, owner);
  } else {
    if (auto set = ctx.overloads.find(key); set != ctx.overloads.end())
      for (auto method : set->second)
        require_access(*method, loc, owner);
    if (auto items = ctx.generic.find(key); items != ctx.generic.end())
      for (auto def : items->second)
        require_access(def->owner, def->access, def->name, loc, owner);
  }
  owner->imports[id].push_back({source, member_access});
  return true;
}

void Parser::require_enumerator_access(const string &path, const Loc &loc,
                                       Record *naming) const {
  auto &bindings = ctx.declarations.member_enumerators;
  auto it = bindings.find(path);
  if (it == bindings.end())
    return;
  auto [declaring, access] = it->second;
  if (!naming)
    for (auto r = owner; r; r = r->enclosing)
      if (r->offset_to(declaring, false) != -1) {
        naming = r;
        break;
      }
  require_access(declaring, access, path, loc, nullptr, naming);
}

void Parser::require_access(Record *declaring, Access access, string_view name,
                            const Loc &where, Record *through,
                            Record *lookup) const {
  if (specialization_declarator)
    return;
  if (!lookup)
    lookup = through;
  if (lookup && declaring && !lookup->bases.empty() && lookup != declaring) {
    if (auto entry =
            member_introduction(lookup, declaring, unqualified(name))) {
      declaring = entry->scope;
      access = entry->access;
    }
    // Static members have no object conversion to check the inheritance
    // path. A using-declaration has already checked its own base path.
    if (!through && lookup != declaring &&
        lookup->offset_to(declaring, false) != -1 &&
        !accessible_base(lookup, declaring))
      diagnostic(where,
                 "'" + string(name) + "' is inaccessible through '" +
                     lookup->name + "'",
                 "E.member.access");
  }
  // [class.access.base] A friend of the naming class (or of an
  // accessible base on its path to the declaration) can use inherited
  // protected types and static members. These have no object expression.
  if (!through && lookup && access == Access::Protected &&
      accessible(declaring, access, lookup))
    return;
  if (!accessible(declaring, access, through))
    diagnostic(where,
               "'" + string(name) + "' is a " + string(access_name(access)) +
                   " member of '" + declaring->name + "'",
               "E.member.access");
}

void Parser::require_access(const Function &f, const Loc &loc, Record *through,
                            Record *lookup) const {
  if (f.ctor) {
    // [class.protected] An inherited constructor still belongs to its
    // original base, but access is through the object being constructed.
    if (!through)
      through = f.owner;
    if (initializing_base == through)
      through = owner;
  }
  require_access(f.owner, f.access, f.name, loc,
                 f.is_static ? nullptr : through, lookup ? lookup : through);
}

void Parser::require_access(const Variable &v, const Loc &loc, Record *through,
                            Record *lookup) const {
  require_access(v.owner, v.access, v.name, loc,
                 v.storage == Storage::Field ? through : nullptr,
                 lookup ? lookup : through);
  // [class.union.anon] Injected names inhabit the enclosing scope.
  // Access is governed by the declaration of each anonymous object,
  // but a using-declaration introduces the name of the actual field.
  if (v.storage != Storage::Field)
    return;
  for (auto r = v.owner;
       r && (r->anonymous_union || r->anonymous_struct) && r->enclosing;
       r = r->enclosing) {
    auto enclosing = r->enclosing;
    auto holder = enclosing->anonymous_holder(v.name);
    if (!holder || holder->type->record != r)
      break;
    require_access(enclosing, holder->access, v.name, loc, through, lookup);
  }
}

void Parser::require_type_access(const string &name, const Loc &loc,
                                 bool as_template) const {
  if (specialization_declarator || unrelated_access)
    return;
  if (ctx.type_access.empty() && !name.contains("::"))
    return;
  // A local typedef or template parameter can hide a class member.
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
    if (it->names.contains(name))
      return;
  Record *lookup_record = owner;
  if (name.contains("::")) {
    lookup_record = nullptr;
    if (auto scope =
            lookup_type(scope_of(name), false, nullptr, LookupKind::TypeOnly);
        scope && scope->object())
      lookup_record = scope->record;
  }
  for (const auto &path : paths(name, as_template)) {
    if (!ctx.names.contains(path))
      continue;
    Record *declaring = nullptr;
    Access access = Access::Public;
    auto type = ctx.names.at(path);
    if (lookup_record && type->object() && type->record != lookup_record &&
        path == type->record->name &&
        lookup_record->offset_to(type->record, false) != -1) {
      // An inherited injected-class-name is a public member of its
      // own class. Its canonical type has no separate nested binding,
      // but the inheritance path still has to be accessible.
      declaring = type->record;
    } else if (auto it = ctx.type_access.find(path);
               it != ctx.type_access.end()) {
      declaring = it->second.first;
      access = it->second.second;
    } else if (path.contains("::")) {
      if (auto it2 = ctx.names.find(scope_of(path));
          it2 != ctx.names.end() && it2->second->object())
        declaring = it2->second->record;
    }
    if (lookup_record && declaring && lookup_record != declaring) {
      if (!name.contains("::")) {
        Record *holder = nullptr;
        for (auto r = lookup_record; r; r = r->enclosing) {
          if (r == declaring)
            break;
          if (r->offset_to(declaring, false) != -1) {
            holder = r;
            break;
          }
        }
        lookup_record = holder;
      } else if (lookup_record->offset_to(declaring, false) == -1) {
        lookup_record = nullptr;
      }
    }
    if (declaring) {
      // A public name may still traverse a non-public base. Defer that
      // path with the access specifier until the declarator supplies
      // the member or friend context.
      if (specifier_access && !owner && !fn && !friend_class &&
          (access != Access::Public ||
           (lookup_record && lookup_record != declaring)))
        specifier_access->push_back(
            {declaring, access, path, loc, lookup_record});
      else if (friend_class && owner && owner != friend_class) {
        // [class.access.general] Types in the suffix use the context
        // of the nominated member. The grant itself is still checked
        // in the befriending class when the function is matched.
        Parser member(ctx, {});
        member.owner = owner;
        member.require_access(declaring, access, path, loc, nullptr,
                              lookup_record);
      } else
        require_access(declaring, access, path, loc, nullptr, lookup_record);
    }
    break;
  }
}

// [class.friend] Process each type separately. An elaborated name can
// introduce a new namespace class. A specialization only needs an
// identity here and may even derive from the class being defined.
bool Parser::friend_type(Record &record, Template *pattern) {
  auto start = pos;
  need("friend");
  bool first = true;
  for (;;) {
    auto key = peek();
    auto loc = key.loc;
    bool elaborated = take("class") || take("struct") || take("union");
    string name;
    Ty type = nullptr;
    if (elaborated) {
      name = qualified_id();
      if (pattern && is("<")) {
        // [temp.friend] Do not instantiate an apparent partial
        // specialization. It may instead be a dependent return type.
        template_args();
        if (is(";"))
          diagnostic(loc, "a template friend cannot declare a specialization",
                     "E.friend.type");
        pos = start;
        return false;
      }
      type = is("<") ? template_type(name, loc, true, LookupKind::TypeOnly)
                     : lookup_type(name, false, nullptr, LookupKind::TypeOnly);
    } else {
      if (key.id() && pack(key.text) && (is(";", 1) || is(",", 1)))
        diagnostic(loc, "unexpanded friend type pack", "E.template.pack");
      if (first && (pattern || (!type_start() && !is("[:")))) {
        pos = start;
        return false;
      }
      if (!first && !type_start() && !is("[:"))
        diagnostic(loc, "expected a friend type", "E.friend.type");
      Spec spec;
      type = specifiers(spec, SpecifierUse::Type, true);
    }
    if (is("..."))
      diagnostic(peek().loc, "friend expansion requires a parameter pack",
                 "E.template.pack");
    if (!is(";") && !is(",")) {
      if (!first)
        diagnostic(loc, "expected a friend type", "E.friend.type");
      // A function declaration can start with the same type specifier.
      pos = start;
      return false;
    }
    if (is(",")) {
      since(26, peek().loc, "friend type list");
      if (pattern)
        diagnostic(peek().loc, "a template can declare only one friend type",
                   "E.friend.type");
    }
    string full = (ns.empty() || name.contains("::")) ? name : ns + "::" + name;
    if (pattern) {
      // [temp.param] A friend class template cannot add a default.
      // Parameters of a template template parameter have their own list.
      if (pattern->params.empty())
        diagnostic(loc, "a template friend requires template parameters",
                   "E.friend.type");
      for (const auto &param : pattern->params) {
        if (param.pack && &param != &pattern->params.back())
          diagnostic(loc,
                     "template parameter pack must be last in a class template",
                     "E.template.pack");
        if (param.has_default())
          diagnostic(loc,
                     "default template argument on a friend class template",
                     "E.friend.type");
      }
      // [temp.friend] The grant names the primary, including when
      // lookup went through a namespace alias or inline namespace.
      const Template *target = nullptr;
      bool qualified = name.contains("::");
      // [dcl.type.elab] Unqualified lookup stops at the innermost
      // namespace. A member template in an enclosing class may have
      // been declared after the nested class body was saved.
      auto visible = [&](const Template &candidate) {
        if (qualified)
          return true;
        if (!candidate.owner)
          return scope_of(candidate.name) == ns;
        for (auto r = &record; r; r = r->enclosing)
          if (r->enclosing == candidate.owner && r->definition_point)
            return candidate.first_declaration <= r->definition_point;
        return true;
      };
      for (const auto &path : ordinary_paths(name, &loc, true)) {
        auto it = ctx.generic.find(path);
        if (it == ctx.generic.end())
          continue;
        for (auto candidate : it->second)
          if (candidate->record && !candidate->partial && visible(*candidate)) {
            if (target && target != candidate)
              diagnostic(loc, "ambiguous friend template '" + name + "'",
                         "E.lookup.ambiguous");
            target = candidate;
          }
        if (target)
          break;
      }
      if (!target && !qualified) {
        auto hidden = ctx.unbound_class_templates.find(full);
        if (hidden != ctx.unbound_class_templates.end())
          target = hidden->second;
      }
      if (target) {
        if ((class_template_key(*target) == "union") != key.is("union") ||
            !equivalent_heads(*target, *pattern, this))
          diagnostic(loc,
                     "conflicting declaration of friend class template '" +
                         name + "'",
                     "E.template.redecl");
      } else {
        if (qualified)
          diagnostic(loc, "unknown friend class template '" + name + "'",
                     "E.friend.type");
        if (ctx.names.contains(full) || ctx.globals.contains(full) ||
            ctx.namespaces.contains(full) ||
            ctx.namespace_alias.contains(full) ||
            (ctx.overloads.contains(full) && !ctx.overloads.at(full).empty()) ||
            (ctx.generic.contains(full) && !ctx.generic.at(full).empty()))
          diagnostic(loc,
                     "conflicting declaration of friend class template '" +
                         name + "'",
                     "E.template.redecl");
        // Preserve one identity across grants and the first namespace
        // declaration. Its head is needed even if the name is never used.
        pattern->name = full;
        pattern->scope = ns;
        pattern->owner = nullptr;
        pattern->record = pattern->forward = true;
        pattern->body.push_back(key);
        ctx.unbound_class_templates.emplace(full, pattern);
        target = pattern;
      }
      record.friend_templates.insert(target);
      need(";");
      return true;
    }
    if (!type && elaborated && !name.contains("::")) {
      if (ctx.unbound_class_templates.contains(full))
        diagnostic(loc, "friend class conflicts with a class template",
                   "E.template.redecl");
      // A template can be instantiated after the friend has acquired
      // a definition. Its visibility at the definition point is separate
      // from the identity of the introduced namespace class.
      if (auto known = ctx.names.find(full); known != ctx.names.end())
        type = known->second;
      else {
        auto &r = ctx.records.emplace_back(full, loc);
        r.is_class = key.is("class");
        r.is_union = key.is("union");
        type = r.type = ty.add({K::Record, full});
        type->record = &r;
        type->unit_local = ns.contains("__anonymous");
        ctx.names[full] = type;
        ctx.declarations.types.emplace(full, DeclarationIndex::Point{0, loc});
      }
    }
    if (!type)
      diagnostic(loc, "unknown friend type '" + name + "'", "E.lookup.type");
    if (elaborated) {
      if (!type->object() || type->record->is_union != key.is("union"))
        diagnostic(loc, "friend class key does not match its type",
                   "E.friend.type");
      auto id = unqualified(type->plain->name);
      if (id.substr(0, id.find('<')) != unqualified(name))
        diagnostic(loc, "elaborated friend requires a class name",
                   "E.friend.type");
      require_type_access(name, loc);
    } else if (key.is("enum") || key.is("const") || key.is("volatile") ||
               type->placeholder() || type->k == K::Deduced)
      diagnostic(loc, "invalid friend type specifier", "E.friend.type");
    if (type->object())
      record.friend_classes.insert(type->record);
    if (take(";"))
      return true;
    need(",");
    first = false;
  }
}
} // namespace cf::front
