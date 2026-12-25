#include "front/modules.hpp"
#include <algorithm>
#include <bit>

namespace cf::front {
namespace {
bool usable(Ty type, bool constant) {
  return type->scalar() && type->is_const && !type->is_volatile &&
         (constant || type->integral());
}

[[noreturn]] void invalid(const Loc &loc, string message) {
  fail(loc, std::move(message) + " in module interface", "E.module.image");
}
} // namespace

string ModuleDeclarations::Object::representation(const Variable &v) {
  if (!v.external && usable(v.type, v.constant) && v.folded && v.image &&
      v.image->fixups.empty())
    return v.image->bytes;
  return {};
}

void ModuleDeclarations::capture_objects(const Context &ctx,
                                         const ModuleScope &scope) {
  auto prefix = scope.prefix + "::";
  for (auto &[id, point] : ctx.declarations.objects) {
    if (!id.starts_with(prefix) || point.imported)
      continue;
    auto found = ctx.globals.find(id);
    if (found == ctx.globals.end() || !point.epoch)
      unsupported(point.site, "an object declaration");
    auto &v = *found->second;
    if (v.storage != Storage::Global || v.owner || v.name != id || v.binding ||
        v.block_static || v.is_static || v.anonymous_union || v.indeterminate ||
        v.no_unique_address || v.type->ref() || v.symbol != v.object_symbol() ||
        ctx.names.contains(id) || ctx.namespaces.contains(id) ||
        ctx.overloads.contains(id) || ctx.generic.contains(id))
      unsupported(v.loc, "object '" + unqualified(id) + "'");
    auto value = Object::representation(v);
    // Inline definitions need a full initializer in each importing unit.
    if ((v.constant || v.inline_storage) && value.empty())
      unsupported(v.loc, "the initializer of '" + unqualified(id) + "'");
    objects.emplace(id.substr(prefix.size()),
                    Object{v.loc, Type::capture(ctx, scope, v.type, v.loc),
                           v.declared_alignment.requested,
                           ctx.modules->exported_names.contains(id),
                           !v.external, v.constant, v.inline_storage,
                           v.thread_storage, std::move(value)});
  }
}

void ModuleDeclarations::restore_objects(Context &ctx,
                                         ModuleScope &scope) const {
  for (auto &[name, entry] : objects) {
    auto &loc = entry.location;
    auto id = scope.prefix + "::" + name;
    auto type = entry.type.intern(ctx, scope, loc);
    if (type->ref() || type->k == K::Void ||
        (entry.defined && type->incomplete()))
      invalid(loc, "invalid object type");
    auto align = entry.alignment;
    if (align < -1 || align > 16 ||
        (align > 0 && (!std::has_single_bit(unsigned(align)) ||
                       (!type->incomplete() && align < type->align()))))
      invalid(loc, "invalid object alignment");
    if (ctx.namespaces.contains(id) || ctx.names.contains(id) ||
        ctx.overloads.contains(id) || ctx.generic.contains(id) ||
        ctx.globals.contains(id))
      invalid(loc, "conflicting object declaration");
    auto v = ctx.variable(id, type, loc, Storage::Global);
    v->declared_alignment.requested = align;
    v->alignment = std::max(align, 0);
    v->symbol = v->object_symbol();
    v->external = !entry.defined;
    v->constant = entry.constant;
    v->thread_storage = entry.thread_storage;
    v->inline_storage = entry.inline_storage;
    // As for a replay import, only inline definitions emit storage.
    v->imported = !v->inline_storage;
    if (!entry.value.empty()) {
      if (v->external || !usable(type, v->constant) ||
          entry.value.size() != size_t(type->size()))
        invalid(loc, "invalid object initializer");
      uint64_t bits = 0;
      for (auto i = entry.value.size(); i; --i)
        bits = (bits << 8) | uint8_t(entry.value[i - 1]);
      if ((type->k == K::Bool && bits > 1) ||
          ((type->ptr() || type->k == K::Null) && bits))
        invalid(loc, "invalid scalar representation");
      v->folded = ctx.literal(loc, type->plain, bits);
      v->init = v->folded;
      static_initialize(ctx, *v, true);
      if (Object::representation(*v) != entry.value)
        invalid(loc, "inconsistent scalar initialization");
    } else if (v->constant || v->inline_storage)
      invalid(loc, "missing object initializer");
    ctx.globals.emplace(id, v);
    ctx.declarations.bind(ctx.declarations.objects, id, loc);
    if (entry.exported)
      scope.publish_object(ctx, id, *v);
  }
}
} // namespace cf::front
