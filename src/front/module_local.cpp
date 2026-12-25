#include "front/modules.hpp"
#include <algorithm>

namespace cf::front {
// [basic.lookup.general], [basic.link] An implementation unit can name
// non-exported declarations in its own module. Declarations with internal
// linkage and members of unnamed namespaces are confined to their source
// unit. Keep the provider's entities alive for already-bound expressions
// and constant evaluation, but end their namespace bindings here.
void ModuleScope::finish_import(Context &ctx, size_t vars, size_t functions,
                                size_t templates) const {
  auto scope = prefix + "::";
  auto owned = [&](const string &name) {
    return !prefix.empty() && name.starts_with(scope);
  };
  bool objects = false, routines = false, patterns = false;
  for (size_t i = vars; i < ctx.variables.size(); ++i) {
    auto &v = ctx.variables[i];
    if (v.storage != Storage::Global || v.inline_storage || v.block_static)
      continue;
    if (!v.is_static)
      v.imported = true;
    else if (!v.owner && owned(v.name)) {
      objects = true;
      // Dynamic initialization and destruction belong to the provider.
      // Retain static images of constant scalars for value substitutions.
      if (!v.image || !v.type->is_const || !v.type->scalar())
        v.imported = true;
    }
  }
  for (size_t i = functions; i < ctx.functions.size(); ++i) {
    auto &f = ctx.functions[i];
    if (!f.weak && !f.local)
      f.imported = true;
    if (f.local && !f.owner && owned(f.name))
      routines = true;
  }
  for (size_t i = templates; i < ctx.templates.size(); ++i) {
    auto &t = ctx.templates[i];
    if (t.unit_local && owned(t.name))
      patterns = true;
  }
  for (auto &name : unnamed) {
    auto parent = scope_of(name);
    std::erase(ctx.namespace_uses[parent], name);
    std::erase(ctx.inline_namespaces[parent], name);
    ctx.namespaces.erase(name);
    ctx.declarations.spaces.erase(name);
  }
  if (objects)
    std::erase_if(ctx.globals, [&](const auto &entry) {
      auto v = entry.second;
      if (!v->is_static || v->owner || !owned(v->name))
        return false;
      ctx.declarations.objects.erase(entry.first);
      return true;
    });
  // Remove individual overloads and using-declarations, leaving the rest
  // of a mixed linkage overload set available.
  auto retire = [&](auto &table, auto local) {
    for (auto entry = table.begin(); entry != table.end();) {
      auto &set = entry->second;
      std::erase_if(set, [&](auto item) {
        if (!local(item) || !owned(item->name))
          return false;
        auto &index = ctx.declarations.introductions;
        if (auto it = index.find(entry->first); it != index.end())
          it->second.erase(item->first_declaration);
        return true;
      });
      if (set.empty())
        entry = table.erase(entry);
      else
        ++entry;
    }
  };
  if (routines)
    retire(ctx.overloads, [](Function *f) { return f->local && !f->owner; });
  if (patterns)
    retire(ctx.generic, [](Template *t) { return t->unit_local; });
}
} // namespace cf::front
