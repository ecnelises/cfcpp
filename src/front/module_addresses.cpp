#include "front/modules.hpp"
#include <algorithm>
#include <climits>

namespace cf::front {
namespace {
using Address = ModuleDeclarations::Object::Address;

// Only a pointer slot or the binding of a reference may receive a
// relocation. In particular, an integer or padding of the same width
// cannot contain an address in the declaration table.
Ty pointer_slot(Ty type, int slot) {
  if (type->ref() || type->ptr())
    return slot == 0 ? type : nullptr;
  if (slot < 0 || slot >= type->size())
    return nullptr;
  if (type->array())
    return pointer_slot(type->elem, slot % type->elem->size());
  if (type->object() && !type->record->is_union)
    for (auto field : type->record->fields) {
      int part = slot - field->offset;
      if (part >= 0 && !field->is_bit_field() && !field->type->ref() &&
          part < field->type->size())
        if (auto found = pointer_slot(field->type, part))
          return found;
    }
  return nullptr;
}

// The interval must coincide with a complete object, an array or an
// addressable subobject. Check it against the receiving target's layout.
// A pointer can designate the position just past the last element.
bool designates(Ty slot, Ty type, int first, int offset, int last) {
  if (first < 0 || first >= last || last > type->size() || offset < first ||
      offset > last || (slot->ref() && offset == last))
    return false;
  auto matches = [&](Ty part) {
    return slot->elem->k == K::Void || slot->elem->plain == part->plain;
  };
  if (!first && last == type->size()) {
    if (matches(type) && (offset == 0 || offset == last))
      return true;
    if (type->array() && matches(type->elem) &&
        offset % type->elem->size() == 0)
      return true;
  }
  auto within = [&](Ty part, int start) {
    return start <= first && last - start <= part->size() &&
           designates(slot, part, first - start, offset - start, last - start);
  };
  if (type->array())
    return within(type->elem, first - first % type->elem->size());
  if (type->object() && !type->record->is_union)
    for (auto field : type->record->fields)
      if (!field->is_bit_field() && !field->type->ref() &&
          within(field->type, field->offset))
        return true;
  return false;
}

bool valid(Ty type, const Variable &target, const Address &p) {
  if (target.storage != Storage::Global || target.is_static ||
      target.thread_storage || target.type->ref() || target.external ||
      target.type->incomplete() || target.binding || target.owner)
    return false;
  auto slot = pointer_slot(type, p.slot);
  return slot && designates(slot, target.type, p.first, p.offset, p.last);
}
} // namespace

vector<Address> ModuleDeclarations::Object::capture_fixups(
    const Context &ctx, const ModuleScope &scope, Ty type,
    const ir::Data &image, const Loc &loc) {
  auto prefix = scope.prefix + "::";
  // An imported declaration has a binding here and a symbol in its
  // origin module. Retain the binding that the importer can resolve.
  Map<string> targets;
  for (auto &[id, v] : ctx.globals)
    if (id.starts_with(prefix) && ctx.declarations.objects.contains(id))
      targets.emplace(v->symbol, id);
  vector<Address> addresses;
  for (auto &fix : image.fixups) {
    auto target = targets.find(fix.symbol);
    if (target == targets.end() || !fix.path.empty())
      unsupported(loc, "an address outside the named object declarations");
    auto dest = ctx.globals.at(target->second);
    if (fix.addend < 0 || fix.addend > INT_MAX || fix.lo < 0 ||
        fix.lo > INT_MAX || fix.hi > INT_MAX || dest->type->incomplete())
      unsupported(loc, "an out-of-range address");
    Address p{fix.offset, target->second.substr(prefix.size()), int(fix.addend),
              int(fix.lo), fix.hi < 0 ? dest->type->size() : int(fix.hi)};
    if (!valid(type, *dest, p))
      unsupported(loc, "an address without a matching subobject");
    addresses.push_back(std::move(p));
  }
  std::ranges::sort(addresses, {}, &Address::slot);
  return addresses;
}

void ModuleDeclarations::Object::restore_fixups(
    const Context &ctx, const ModuleScope &scope, Ty type,
    const vector<Address> &addresses, ir::Data &image, const Loc &loc) {
  auto prefix = scope.prefix + "::";
  for (auto &p : addresses) {
    auto target = ctx.globals.find(prefix + p.target);
    if (target == ctx.globals.end() || !valid(type, *target->second, p))
      fail(loc, "invalid address in module interface", "E.module.image");
    auto dest = target->second;
    ir::Fixup fix{p.slot, dest->symbol, p.offset};
    if (p.first || p.last != dest->type->size()) {
      fix.lo = p.first;
      fix.hi = p.last;
    }
    image.fixups.push_back(std::move(fix));
  }
}

void ModuleDeclarations::capture_addresses(const Context &ctx,
                                           const ModuleScope &scope) {
  auto prefix = scope.prefix + "::";
  for (auto &[name, entry] : objects) {
    if (entry.value.empty())
      continue;
    auto v = ctx.globals.at(prefix + name);
    entry.addresses =
        Object::capture_fixups(ctx, scope, v->type, *v->image, v->loc);
    if (v->type->ref() && entry.addresses.size() != 1)
      unsupported(v->loc, "a reference without a named referent");
  }
}

void ModuleDeclarations::restore_addresses(Context &ctx,
                                           const ModuleScope &scope) const {
  auto prefix = scope.prefix + "::";
  for (auto &[name, entry] : objects) {
    auto v = ctx.globals.at(prefix + name);
    if (v->type->ref() && !v->external && entry.addresses.size() != 1)
      fail(v->loc, "missing module reference binding", "E.module.image");
    if (!entry.addresses.empty() && !v->image)
      fail(v->loc, "invalid address in module interface", "E.module.image");
    if (v->image)
      Object::restore_fixups(ctx, scope, v->type, entry.addresses, *v->image,
                             v->loc);
  }
}
} // namespace cf::front
