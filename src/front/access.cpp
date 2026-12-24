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
  if (grantor->friend_functions.contains(function))
    return true;
  for (auto r = context; r; r = r->enclosing) {
    if (r == grantor || grantor->friend_classes.contains(r) ||
        grantor->friend_functions.contains(r->enclosing_function))
      return true;
    if (!grantor->friend_templates.empty() && r->name.contains('<')) {
      auto base = scope_of(r->name);
      auto id = unqualified(r->name);
      if (grantor->friend_templates.contains((base.empty() ? "" : base + "::") +
                                             id.substr(0, id.find('<'))))
        return true;
    }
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

const Record::Import *Record::introduced(Record *base, const string &id) const {
  if (auto found = imports.find(id); found != imports.end())
    for (auto &entry : found->second)
      if (entry.declaring == base)
        return &entry;
  return nullptr;
}
int Parser::member_offset(Record *derived, Record *base,
                          const string &name) const {
  if (derived->introduced(base, name))
    return derived->offset_to(base, false);
  return base_offset(derived, base);
}

bool Parser::import_member(const string &name, const Loc &loc) {
  auto path = scope_of(name);
  auto base = path.empty() ? nullptr : lookup_type(path);
  if (!base || !base->object() || base->record == owner)
    return false;
  if (base_offset(owner, base->record) < 0)
    diagnostic(loc, "using-declaration needs an accessible base class",
               "E.class.conversion");
  auto id = unqualified(name);
  auto source = member_owner(base->record, id, loc);
  if (!source)
    return false;
  auto key = source->name + "::" + id;
  // Access is checked when the name is introduced. The using-declaration
  // then governs how the member can be named through this derived class.
  if (auto field = lookup_field(source, id, loc))
    require_access(*field, loc, owner);
  else if (auto item = ctx.globals.find(key); item != ctx.globals.end())
    require_access(*item->second, loc, owner);
  else {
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

void Parser::require_access(Record *declaring, Access access, string_view name,
                            const Loc &where, Record *through) const {
  if (declaring && through && !through->imports.empty()) {
    if (auto entry = through->introduced(declaring, unqualified(name))) {
      declaring = through;
      access = entry->access;
    }
  }
  if (!accessible(declaring, access, through))
    diagnostic(where,
               "'" + string(name) + "' is a " + string(access_name(access)) +
                   " member of '" + declaring->name + "'",
               "E.member.access");
}

void Parser::require_access(const Function &f, const Loc &loc,
                            Record *through) const {
  if (f.ctor)
    through = initializing_base == f.owner ? owner : f.owner;
  require_access(f.owner, f.access, f.name, loc,
                 f.is_static ? nullptr : through);
}

void Parser::require_access(const Variable &v, const Loc &loc,
                            Record *through) const {
  require_access(v.owner, v.access, v.name, loc,
                 v.storage == Storage::Field ? through : nullptr);
}

void Parser::require_type_access(const string &name, const Loc &loc) const {
  if (ctx.type_access.empty())
    return;
  // A local typedef or template parameter can hide a class member.
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
    if (it->names.contains(name))
      return;
  for (const auto &path : paths(name)) {
    if (!ctx.names.contains(path))
      continue;
    if (auto it = ctx.type_access.find(path); it != ctx.type_access.end())
      require_access(it->second.first, it->second.second, path, loc);
    break;
  }
}

// A friend type declaration grants access without declaring a data member.
// An elaborated unqualified friend name may introduce a namespace class.
bool Parser::friend_type(Record &record, bool pattern) {
  size_t start = pos;
  auto loc = need("friend").loc;
  auto key = peek();
  bool elaborated = take("class") || take("struct") || take("union");
  if (!elaborated && (pattern || !type_start())) {
    pos = start;
    return false;
  }
  if (!elaborated && !is(";", 1) && !is("::", 1) && !is("<", 1)) {
    pos = start;
    return false;
  }
  auto name = qualified_id();
  // Naming a specialization as a friend needs its identity only.
  // It may even derive from the granting class, still being defined.
  Ty type = is("<") ? template_type(name, loc, true) : lookup_type(name);
  if (!take(";")) {
    pos = start;
    return false;
  }
  string full = (ns.empty() || name.contains("::")) ? name : ns + "::" + name;
  if (pattern) {
    record.friend_templates.insert(full);
    return true;
  }
  if (!type && elaborated && !name.contains("::")) {
    auto &r = ctx.records.emplace_back(full, loc);
    r.is_class = key.is("class");
    r.is_union = key.is("union");
    type = r.type = ty.add({K::Record, full});
    type->record = &r;
    ctx.names[full] = type;
  }
  if (!type)
    diagnostic(loc, "unknown friend type '" + name + "'", "E.lookup.type");
  if (type->object())
    record.friend_classes.insert(type->record);
  return true;
}
} // namespace cf::front
