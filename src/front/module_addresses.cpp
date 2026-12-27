#include "front/layout.hpp"
#include "front/modules.hpp"
#include "front/reference.hpp"
#include "front/union.hpp"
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
bool designates(Ty slot, Ty type, int first, int offset, int last,
                string_view erased_type, int *packing) {
  if (first < 0 || first >= last || last > type->size() || offset < first ||
      offset > last || (slot->ref() && offset == last))
    return false;
  auto matches = [&](Ty part) {
    if (!erased_type.empty())
      return erased_type == similar_type_id(part) &&
             (slot->void_pointer() ||
              (slot->ptr() && loses_array_bound(part, slot->elem) &&
               similar_types(part, slot->elem)));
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
           designates(slot, part, first - start, offset - start, last - start,
                      erased_type, packing);
  };
  if (type->array())
    return within(type->elem, first - first % type->elem->size());
  if (type->object() && !type->record->is_union)
    for (auto field : type->record->fields)
      if (!field->is_bit_field() && !field->type->ref() &&
          within(field->type, field->offset)) {
        // Reconstruct the access alignment from the consumer's layout.
        if (packing) {
          auto cap = access_packing(*field);
          if (cap && (!*packing || *packing > cap))
            *packing = cap;
        }
        return true;
      }
  return false;
}

bool valid_string_slot(const Context &ctx, Ty slot, int align,
                       string_view erased_type) {
  if (!slot || !slot->ptr() || !slot->elem->is_const)
    return false;
  K k = slot->elem->k;
  if (!erased_type.empty()) {
    if (k != K::Void)
      return false;
    for (auto kind : {K::Char, K::Char8, K::Char16, K::Char32, K::WChar}) {
      auto t = ctx.types[kind];
      if (t->align() == align && similar_type_id(t) == erased_type)
        return true;
    }
    return false;
  }
  if (k == K::Void)
    return align == 1 || align == 2 || align == 4;
  if (k == K::Char || k == K::Char8 || k == K::Char16 || k == K::Char32 ||
      k == K::WChar)
    return align == slot->elem->align();
  return false;
}

bool fn_matches_slot(const Function &fn, Ty expected) {
  if (!expected || expected->k != K::Fn || fn.result != expected->elem ||
      fn.variadic != expected->variadic || fn.no_throw != expected->no_throw ||
      expected->function_const || expected->function_volatile ||
      expected->function_ref != K::Void ||
      fn.params.size() != expected->params.size())
    return false;
  for (size_t i = 0; i < fn.params.size(); ++i)
    if (fn.params[i]->type->plain != expected->params[i])
      return false;
  return true;
}

bool valid(Ty type, const Variable &target, const Address &p,
           int *packing = nullptr) {
  if (target.storage != Storage::Global || target.is_static ||
      target.thread_storage || target.type->ref() || target.external ||
      target.type->incomplete() || target.binding || target.owner)
    return false;
  auto slot = pointer_slot(type, p.slot);
  return slot && designates(slot, target.type, p.first, p.offset, p.last,
                            p.erased_type, packing);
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
  std::unordered_map<string_view, const ir::Data *> strings;
  for (auto &s : ctx.strings)
    strings.emplace(s.name, &s);
  std::unordered_map<string_view, const Function *> functions;
  for (auto &fn : ctx.functions)
    if (fn.name.starts_with(prefix) && !fn.owner && !fn.local && !fn.is_deleted)
      functions.emplace(fn.symbol, &fn);
  vector<Address> addresses;
  for (auto &fix : image.fixups) {
    if (!fix.path.empty())
      unsupported(loc, "an address outside the named object declarations");
    auto target = targets.find(fix.symbol);
    if (target == targets.end()) {
      auto sit = strings.find(fix.symbol);
      if (sit != strings.end()) {
        auto *str = sit->second;
        if (fix.addend < 0 || fix.addend > INT_MAX || fix.lo < 0 ||
            fix.lo > INT_MAX || fix.hi > INT_MAX)
          unsupported(loc, "an out-of-range string address");
        int len = int(str->bytes.size());
        int hi = fix.hi < 0 ? len : int(fix.hi);
        if (len <= 0 || size_t(len) > Object::max_bytes ||
            fix.lo > fix.addend || fix.addend > hi || hi > len ||
            !(str->align == 1 || str->align == 2 || str->align == 4) ||
            len % str->align != 0 ||
            !valid_string_slot(ctx, pointer_slot(type, fix.offset), str->align,
                               fix.erased_type))
          unsupported(loc, "an unsupported string literal address");
        addresses.push_back({fix.offset,
                             {},
                             int(fix.addend),
                             int(fix.lo),
                             hi,
                             true,
                             str->bytes,
                             str->align,
                             false,
                             fix.erased_type});
        continue;
      }
      auto fit = functions.find(fix.symbol);
      if (fit != functions.end()) {
        auto *fn = fit->second;
        auto slot = pointer_slot(type, fix.offset);
        if (fix.addend != 0 || fix.lo != 0 || fix.hi >= 0 || !slot ||
            !slot->ptr() || !fn_matches_slot(*fn, slot->elem))
          unsupported(loc, "an unsupported function pointer address");
        addresses.push_back({fix.offset,
                             fn->name.substr(prefix.size()),
                             0,
                             0,
                             0,
                             false,
                             {},
                             1,
                             true});
        continue;
      }
      unsupported(loc, "an address outside the named object declarations");
    }
    auto dest = ctx.globals.at(target->second);
    if (fix.addend < 0 || fix.addend > INT_MAX || fix.lo < 0 ||
        fix.lo > INT_MAX || fix.hi > INT_MAX || dest->type->incomplete())
      unsupported(loc, "an out-of-range address");
    Address p{fix.offset, target->second.substr(prefix.size()), int(fix.addend),
              int(fix.lo), fix.hi < 0 ? dest->type->size() : int(fix.hi)};
    p.erased_type = fix.erased_type;
    if (!valid(type, *dest, p))
      unsupported(loc, "an address without a matching subobject");
    addresses.push_back(std::move(p));
  }
  std::ranges::sort(addresses, {}, &Address::slot);
  return addresses;
}

void ModuleDeclarations::Object::restore_fixups(
    Context &ctx, const ModuleScope &scope, Ty type,
    const vector<Address> &addresses, ir::Data &image, const Loc &loc) {
  auto prefix = scope.prefix + "::";
  for (auto &p : addresses) {
    if (p.is_function) {
      auto slot = pointer_slot(type, p.slot);
      if (p.is_string || p.target.empty() || p.offset != 0 || p.first != 0 ||
          p.last != 0 || !slot || !slot->ptr() || slot->elem->k != K::Fn)
        fail(loc, "invalid function address in module interface",
             "E.module.image");
      auto oit = ctx.overloads.find(prefix + p.target);
      if (oit == ctx.overloads.end())
        fail(loc, "unknown function address in module interface",
             "E.module.image");
      Function *matched = nullptr;
      for (auto *fn : oit->second) {
        if (fn->owner || fn->local || fn->is_deleted)
          continue;
        if (fn_matches_slot(*fn, slot->elem)) {
          if (matched)
            fail(loc, "ambiguous function address in module interface",
                 "E.module.image");
          matched = fn;
        }
      }
      if (!matched)
        fail(loc, "mismatched function address in module interface",
             "E.module.image");
      image.fixups.push_back(ir::Fixup{p.slot, matched->symbol, 0});
      continue;
    }
    if (p.is_string) {
      int len = int(p.string_bytes.size());
      bool nul_ok =
          len >= p.string_align &&
          std::all_of(p.string_bytes.end() - p.string_align,
                      p.string_bytes.end(), [](char ch) { return ch == 0; });
      if (!p.target.empty() ||
          !(p.string_align == 1 || p.string_align == 2 ||
            p.string_align == 4) ||
          p.string_bytes.empty() || p.string_bytes.size() > Object::max_bytes ||
          p.string_bytes.size() % size_t(p.string_align) != 0 ||
          !valid_string_slot(ctx, pointer_slot(type, p.slot), p.string_align,
                             p.erased_type) ||
          p.first < 0 || p.first > p.offset || p.offset > p.last ||
          p.last > len || !nul_ok)
        fail(loc, "invalid string address in module interface",
             "E.module.image");
      auto key = "#sem" + to_string(p.string_align) + "\n" + p.string_bytes;
      auto &name = ctx.literals[key];
      if (name.empty()) {
        name = ".Lcf.str." + to_string(ctx.strings.size());
        ctx.strings.push_back(
            {name, p.string_bytes, p.string_align, true, true});
      }
      ir::Fixup fix{p.slot, name, p.offset};
      if (p.first || p.last != len) {
        fix.lo = p.first;
        fix.hi = p.last;
      }
      fix.erased_type = p.erased_type;
      image.fixups.push_back(std::move(fix));
      continue;
    }
    auto target = ctx.globals.find(prefix + p.target);
    int packing = 0;
    if (target == ctx.globals.end() ||
        !valid(type, *target->second, p, &packing))
      fail(loc, "invalid address in module interface", "E.module.image");
    auto dest = target->second;
    ir::Fixup fix{p.slot, dest->symbol, p.offset};
    fix.packing = packing;
    if (p.first || p.last != dest->type->size()) {
      fix.lo = p.first;
      fix.hi = p.last;
    }
    fix.erased_type = p.erased_type;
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
    if (!v->image)
      continue;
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
