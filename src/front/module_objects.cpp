#include "front/layout.hpp"
#include "front/lower.hpp"
#include "front/modules.hpp"
#include "front/parser.hpp"
#include <algorithm>
#include <bit>

namespace cf::front {
uint64_t ModuleDeclarations::Object::scalar_bits(string_view value) {
  uint64_t bits = 0;
  for (size_t i = value.size(); i; --i)
    bits = (bits << 8) | uint8_t(value[i - 1]);
  return bits;
}

// Validate the target representation against the layout computed by
// the importer. An aggregate can contain a bool or a pointer at any
// depth. Never interpret serialized integers as object addresses.
bool ModuleDeclarations::Object::valid_value(Ty type, string_view bytes,
                                             size_t depth) {
  if (depth >= ModuleDeclarations::max_layers || type->ref() ||
      type->is_volatile || bytes.size() != size_t(type->size()))
    return false;
  if (type->array()) {
    auto stride = type->elem->size();
    for (int i = 0; i < type->count; ++i)
      if (!valid_value(type->elem, bytes.substr(i * stride, stride), depth + 1))
        return false;
    return true;
  }
  if (type->object()) {
    auto &record = *type->record;
    if (record.is_union || (!record.aggregate() && !structural(type)))
      return false;
    for (auto field : record.fields) {
      auto part = field->type;
      if (part->ref() || part->is_volatile)
        return false;
      if (field->is_bit_field() || (field->is_base && empty_class(part)))
        continue;
      if (!valid_value(part, bytes.substr(field->offset, part->size()),
                       depth + 1))
        return false;
    }
    return true;
  }
  if (type->k == K::Enum) {
    if (type->elem->k == K::Bool)
      return scalar_bits(bytes) <= 1;
    return true;
  }
  if (type->member())
    return std::ranges::all_of(bytes, [](char ch) { return ch == 0; });
  if (!type->scalar() || bytes.size() > 8)
    return false;
  if (type->k == K::Bool)
    return scalar_bits(bytes) <= 1;
  return !(type->ptr() || type->k == K::Null) || scalar_bits(bytes) == 0;
}

bool ModuleDeclarations::Object::valid_union_value(
    Ty type, string_view bytes, const vector<ir::UnionState> &active,
    int base_offset, size_t depth) {
  if (depth >= ModuleDeclarations::max_layers || type->ref() ||
      type->is_volatile || bytes.size() != size_t(type->size()))
    return false;
  if (type->array()) {
    auto stride = type->elem->size();
    for (int i = 0; i < type->count; ++i)
      if (!valid_union_value(type->elem, bytes.substr(i * stride, stride),
                             active, base_offset + i * stride, depth + 1))
        return false;
    return true;
  }
  if (type->object()) {
    auto &record = *type->record;
    if (!record.aggregate() && !structural(type))
      return false;
    if (record.is_union) {
      auto it = std::ranges::find_if(active, [&](const ir::UnionState &s) {
        return s.offset == base_offset && s.type == record.name;
      });
      if (it == active.end())
        return true;
      if (it->index < 0 || size_t(it->index) >= record.fields.size())
        return false;
      auto field = record.fields[it->index];
      auto part = field->type;
      if (part->ref() || part->is_volatile)
        return false;
      if (field->is_bit_field())
        return true;
      return valid_union_value(part, bytes.substr(field->offset, part->size()),
                               active, base_offset + field->offset, depth + 1);
    }
    for (auto field : record.fields) {
      auto part = field->type;
      if (part->ref() || part->is_volatile)
        return false;
      if (field->is_bit_field() || (field->is_base && empty_class(part)))
        continue;
      if (!valid_union_value(part, bytes.substr(field->offset, part->size()),
                             active, base_offset + field->offset, depth + 1))
        return false;
    }
    return true;
  }
  return valid_value(type, bytes, depth);
}

namespace {
bool usable(const Variable &v, string_view bytes) {
  if (v.type->k == K::Ref)
    return !v.external && bytes.size() == 8 &&
           !ModuleDeclarations::Object::scalar_bits(bytes);
  bool const_usable =
      const_object(v.type) &&
      (v.constant || v.type->integral() || v.type->k == K::Enum);
  return !v.external && (const_usable || v.inline_storage) &&
         bytes.size() <= ModuleDeclarations::Object::max_bytes &&
         ModuleDeclarations::Object::valid_value(v.type, bytes);
}

[[noreturn]] void invalid(const Loc &loc, string message) {
  fail(loc, std::move(message) + " in module interface", "E.module.image");
}
} // namespace

string ModuleDeclarations::Object::representation(const Variable &v) {
  if (v.image && v.image->active.empty() && v.image->inactive.empty() &&
      (v.constant || v.folded || v.inline_storage || v.type->ref()) &&
      usable(v, v.image->bytes))
    return v.image->bytes;
  if (!v.image && !v.external && v.inline_storage && !v.has_initializer() &&
      !v.type->ref() && !v.type->incomplete() &&
      size_t(v.type->size()) <= max_bytes) {
    string zeros(v.type->size(), '\0');
    if (usable(v, zeros))
      return zeros;
  }
  return {};
}

void ModuleDeclarations::capture_objects(const Context &ctx,
                                         const ModuleScope &scope) {
  auto prefix = scope.prefix + "::";
  for (auto &[id, point] : ctx.declarations.objects) {
    if (!id.starts_with(prefix) ||
        ((point.imported || scope.inherited(point.epoch)) &&
         !scope.partition_externs.contains(id)))
      continue;
    auto found = ctx.globals.find(id);
    if (found == ctx.globals.end() || !point.epoch)
      unsupported(point.site, "an object declaration");
    auto &v = *found->second;
    if (scope.partition_externs.contains(id) && v.external)
      continue;
    if (v.storage == Storage::Enumerator)
      continue;
    if (v.owner && v.owner->name.starts_with(prefix) &&
        records.contains(v.owner->name.substr(prefix.size())))
      continue;
    auto rel = id.substr(prefix.size());
    if (std::ranges::any_of(using_declarations, [&](const auto &u) {
          return u.kind == "object" && u.name == rel;
        }))
      continue;
    if (v.storage != Storage::Global || v.owner || v.name != id || v.binding ||
        v.block_static || v.is_static || v.anonymous_union || v.indeterminate ||
        v.no_unique_address || v.type->k == K::RRef ||
        v.symbol != v.object_symbol(ctx) || ctx.names.contains(id) ||
        ctx.namespaces.contains(id) || ctx.overloads.contains(id) ||
        ctx.generic.contains(id))
      unsupported(v.loc, "object '" + unqualified(id) + "'");
    auto value = Object::representation(v);
    // Inline definitions need a full initializer in each importing unit.
    if ((v.constant || v.inline_storage || (v.type->ref() && !v.external)) &&
        value.empty())
      unsupported(v.loc, "the initializer of '" + unqualified(id) + "'");
    objects.emplace(id.substr(prefix.size()),
                    Object{v.loc,
                           Type::capture(ctx, scope, v.type, v.loc),
                           v.declared_alignment.requested,
                           ctx.modules->exported_names.contains(id),
                           !v.external,
                           v.constant,
                           v.inline_storage,
                           v.thread_storage,
                           std::move(value),
                           {},
                           v.c_link,
                           ctx.dll_imports.contains(v.symbol)});
  }
  capture_addresses(ctx, scope);
}

void ModuleDeclarations::restore_objects(
    Context &ctx, ModuleScope &scope,
    const vector<Record *> &spec_records) const {
  for (auto &[name, entry] : objects) {
    auto &loc = entry.location;
    auto id = scope.prefix + "::" + name;
    auto type = entry.type.intern(ctx, scope, loc);
    if (entry.defined) {
      auto elem = type;
      while (elem->array())
        elem = elem->elem;
      if (elem->object() && !elem->record->complete) {
        try {
          Parser(ctx, {}).complete_class(elem, loc);
        } catch (const Error &e) {
          invalid(loc, e.what());
        }
      }
    }
    if (type->k == K::RRef || type->k == K::Void ||
        (entry.defined && type->incomplete()))
      invalid(loc, "invalid object type");
    auto align = entry.alignment;
    if (align < -1 || align > 4096 ||
        (align > 0 && (!std::has_single_bit(unsigned(align)) ||
                       (!type->incomplete() && align < type->align()))))
      invalid(loc, "invalid object alignment");
    // Preserve references already bound by the partition. Only complete
    // a declaration with compatible storage, linkage and object type.
    const bool completes = scope.partition_externs.contains(id);
    if (ctx.namespaces.contains(id) || ctx.names.contains(id) ||
        ctx.overloads.contains(id) || ctx.generic.contains(id) ||
        ctx.globals.contains(id) != completes)
      invalid(loc, "conflicting object declaration");
    auto v = completes ? ctx.globals.at(id)
                       : ctx.variable(id, type, loc, Storage::Global);
    if (completes) {
      if (!entry.defined || !v->external || v->type != type ||
          v->thread_storage != entry.thread_storage ||
          v->c_link != entry.c_link ||
          (v->declared_alignment.requested > 0 &&
           align != v->declared_alignment.requested) ||
          ctx.dll_imports.contains(v->symbol))
        invalid(loc, "incompatible definition of a partition object");
      v->loc = loc;
    }
    v->declared_alignment.requested = align;
    v->alignment = std::max(align, 0);
    v->c_link = entry.c_link;
    v->symbol = v->object_symbol(ctx);
    v->external = !entry.defined;
    v->constant = entry.constant;
    v->thread_storage = entry.thread_storage;
    v->inline_storage = entry.inline_storage;
    if (entry.dll_import)
      ctx.dll_linkage(v->symbol, DllStorage::Import, loc, entry.defined, false,
                      entry.thread_storage);
    // As for a replay import, only inline definitions emit storage.
    v->imported = !v->inline_storage;
    if (!entry.value.empty()) {
      if (!usable(*v, entry.value))
        invalid(loc, "invalid object initializer");
      v->image = static_storage(*v);
      v->image->bytes = entry.value;
      if (type->scalar() && entry.addresses.empty() && const_object(type) &&
          (v->constant || type->integral() || type->k == K::Enum)) {
        v->folded =
            ctx.literal(loc, type->plain, Object::scalar_bits(entry.value));
        v->init = v->folded;
      }
    } else if (v->constant || v->inline_storage ||
               (type->ref() && entry.defined))
      invalid(loc, "missing object initializer");
    ctx.check_c_name(*v);
    ctx.globals.emplace(id, v);
    ctx.declarations.bind(ctx.declarations.objects, id, loc);
    if (entry.exported)
      scope.publish_object(ctx, id, *v);
  }
  auto restore_record_statics = [&](Record &r, const Aggregate &rentry) {
    if (rentry.static_fields.empty())
      return;
    for (auto &sf : rentry.static_fields) {
      auto &loc = sf.location;
      auto id = r.name + "::" + sf.name;
      auto type = sf.type.intern(ctx, scope, loc);
      if (sf.defined) {
        auto elem = type;
        while (elem->array())
          elem = elem->elem;
        if (elem->object() && !elem->record->complete) {
          try {
            Parser(ctx, {}).complete_class(elem, loc);
          } catch (const Error &e) {
            invalid(loc, e.what());
          }
        }
      }
      if (type->k == K::RRef || type->k == K::Void ||
          (sf.defined && type->incomplete()))
        invalid(loc, "invalid static member type");
      auto align = sf.alignment;
      if (align < -1 || align > 4096 ||
          (align > 0 && (!std::has_single_bit(unsigned(align)) ||
                         (!type->incomplete() && align < type->align()))))
        invalid(loc, "invalid static member alignment");
      if (ctx.namespaces.contains(id) || ctx.names.contains(id) ||
          ctx.overloads.contains(id) || ctx.generic.contains(id) ||
          ctx.globals.contains(id))
        invalid(loc, "conflicting static member declaration");
      auto v = ctx.variable(id, type, loc, Storage::Global);
      v->owner = &r;
      v->access = sf.access;
      v->declared_at = ++r.declaration_count;
      v->declared_alignment.requested = align;
      v->alignment = std::max(align, 0);
      v->symbol = v->object_symbol(ctx);
      v->external = !sf.defined;
      v->constant = sf.constant;
      v->thread_storage = sf.thread_storage;
      v->inline_storage = sf.inline_storage;
      if (sf.dll_import) {
        bool constant = type->is_const && !type->is_volatile &&
                        (type->integral() || type->k == K::Enum) &&
                        !sf.value.empty();
        if (sf.defined && !sf.inline_storage && !constant)
          invalid(loc, "invalid imported static member initializer");
        ctx.dll_linkage(v->symbol, DllStorage::Import, loc, false, false,
                        sf.thread_storage);
      }
      v->imported = !v->inline_storage;
      if (!sf.value.empty()) {
        if (!usable(*v, sf.value))
          invalid(loc, "invalid static member initializer");
        v->image = static_storage(*v);
        v->image->bytes = sf.value;
        if (type->scalar() && sf.addresses.empty() && const_object(type) &&
            (v->constant || type->integral() || type->k == K::Enum)) {
          v->folded =
              ctx.literal(loc, type->plain, Object::scalar_bits(sf.value));
          v->init = v->folded;
        }
      } else if (v->constant || v->inline_storage ||
                 (type->ref() && sf.defined))
        invalid(loc, "missing static member initializer");
      ctx.globals.emplace(id, v);
      ctx.declarations.bind(ctx.declarations.objects, id, loc);
    }
  };
  for (auto &[rname, rentry] : records)
    restore_record_statics(*ctx.names.at(scope.prefix + "::" + rname)->record,
                           rentry);
  for (size_t i = 0; i < specializations.size(); ++i)
    restore_record_statics(*spec_records[i], specializations[i].body);
  // Every object has an identity before we resolve even a self-reference.
  restore_addresses(ctx, scope);
  auto restore_record_static_fixups = [&](Record &r, const Aggregate &rentry) {
    if (rentry.static_fields.empty())
      return;
    for (auto &sf : rentry.static_fields) {
      auto v = ctx.globals.at(r.name + "::" + sf.name);
      if (v->type->ref() && !v->external && sf.addresses.size() != 1)
        fail(sf.location, "missing static reference binding", "E.module.image");
      if (!sf.addresses.empty() && !v->image)
        fail(sf.location, "invalid address in module interface",
             "E.module.image");
      if (v->image)
        Object::restore_fixups(ctx, scope, v->type, sf.addresses, *v->image,
                               sf.location);
    }
  };
  for (auto &[rname, rentry] : records)
    restore_record_static_fixups(
        *ctx.names.at(scope.prefix + "::" + rname)->record, rentry);
  for (size_t i = 0; i < specializations.size(); ++i)
    restore_record_static_fixups(*spec_records[i], specializations[i].body);
}
} // namespace cf::front
