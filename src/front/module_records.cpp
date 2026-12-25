#include "front/layout.hpp"
#include "front/modules.hpp"
#include "front/parser.hpp"
#include <algorithm>
#include <bit>

namespace cf::front {
ModuleDeclarations::Aggregate ModuleDeclarations::Aggregate::capture(
    const Context &ctx, const ModuleScope &scope, const Record &r) {
  if (r.enclosing || r.enclosing_function || r.lambda || r.anonymous_union ||
      r.primary_template || !r.bases.empty() || !r.methods.empty() ||
      !r.declared_types.empty() || !r.friend_classes.empty() ||
      !r.friend_functions.empty() || !r.friend_templates.empty() ||
      !r.introduced_friends.empty() || !r.imports.empty() ||
      r.declaration_count != r.fields.size() + r.padding.size() ||
      (r.complete && !r.aggregate()))
    unsupported(r.loc, "a non-aggregate class or member declaration");
  Aggregate result{r.loc,
                   r.declared_alignment.requested,
                   ctx.modules->exported_names.contains(r.name),
                   r.complete,
                   r.is_class,
                   r.is_union,
                   r.is_final};
  auto add = [&](Variable *v) {
    if (v->access != Access::Public || v->has_initializer() ||
        v->anonymous_union || v->indeterminate || v->storage != Storage::Field)
      unsupported(v->loc, "a non-public or initialized field");
    result.fields.push_back(
        {v->name, v->loc, Type::capture(ctx, scope, v->type, v->loc),
         v->alignment, v->bit_width, v->mutable_field, v->no_unique_address});
  };
  // Unnamed bit-fields have layout but are absent from aggregate
  // initialization. Restore their positions in the declaration sequence.
  size_t padding = 0;
  for (size_t i = 0; i <= r.fields.size(); ++i) {
    while (padding < r.padding.size() && r.padding[padding].first == i)
      add(r.padding[padding++].second);
    if (i != r.fields.size())
      add(r.fields[i]);
  }
  return result;
}

namespace {
bool alignment(int n) {
  return n > 0 && n <= 16 && std::has_single_bit(unsigned(n));
}
[[noreturn]] void invalid(const Loc &loc, string message) {
  fail(loc, std::move(message) + " in module interface", "E.module.image");
}
} // namespace

void ModuleDeclarations::restore_records(Context &ctx,
                                         ModuleScope &scope) const {
  if (records.empty())
    return;
  auto path = [&](const string &name) { return scope.prefix + "::" + name; };
  // Allocate identities before resolving any field. Pointers may be
  // cyclic and declaration order need not match definition order.
  for (auto &[name, entry] : records) {
    auto id = path(name);
    if (ctx.namespaces.contains(id) || ctx.names.contains(id))
      invalid(entry.location, "conflicting class declaration");
    if (entry.alignment != -1 && entry.alignment != 0 &&
        !alignment(entry.alignment))
      invalid(entry.location, "invalid class alignment");
    auto &r = ctx.new_record(id, entry.location);
    r.is_class = entry.is_class;
    r.is_union = entry.is_union;
    r.is_final = entry.is_final;
    r.declared_alignment.requested = entry.alignment;
    ctx.names.emplace(id, r.type);
    ctx.declarations.bind(ctx.declarations.types, id, entry.location);
    if (entry.exported)
      scope.publish_type(ctx, id, r.type);
  }

  // A by-value edge requires a complete type. Use the ordinary layout and
  // special-member services. No byte offset comes from the interface.
  Parser parser(ctx, {});
  FileSet visiting;
  auto define = [&](auto &&visit, const string &name,
                    const Aggregate &entry) -> void {
    auto &r = *ctx.names.at(path(name))->record;
    if (r.complete || !entry.complete)
      return;
    if (visiting.size() >= max_layers || !visiting.insert(name).second)
      invalid(r.loc, "invalid by-value class dependency");
    r.align = std::max(r.align, entry.alignment);
    for (auto &f : entry.fields) {
      auto &loc = f.location;
      // Forming an array needs its complete element even inside a
      // pointer to array. An array of pointers can remain recursive.
      if (f.type.record &&
          (f.type.layers.empty() || f.type.layers.front().kind == K::Array)) {
        auto nested = records.find(f.type.base);
        if (nested != records.end())
          visit(visit, nested->first, nested->second);
      }
      auto type = f.type.intern(ctx, scope, loc);
      if (type->incomplete() || (r.is_union && type->ref()) ||
          (f.mutable_field && (type->ref() || type->is_const)))
        invalid(loc, "invalid field type");
      int natural = type->ref() ? 8 : type->align();
      if (!alignment(f.alignment) || f.alignment < natural)
        invalid(loc, "invalid field alignment");
      if (f.width < -1 || (f.width == -1 && f.name.empty()) ||
          (f.width >= 0 &&
           (!type->integral() || f.alignment != natural ||
            f.no_unique_address || (!f.width && !f.name.empty()) ||
            (f.name.empty() && (type->is_const || type->is_volatile)))))
        invalid(loc, "invalid bit-field");
      auto v = ctx.variable(f.name, type, loc, Storage::Field);
      v->owner = &r;
      v->declared_at = ++r.declaration_count;
      v->alignment = f.alignment;
      v->bit_width = f.width;
      v->mutable_field = f.mutable_field;
      v->no_unique_address = f.no_unique_address;
      try {
        place_field(r, *v);
      } catch (const Error &e) {
        invalid(loc, e.what());
      }
      if (f.name.empty())
        r.padding.emplace_back(r.fields.size(), v);
      else
        r.fields.push_back(v);
    }
    if (entry.alignment > 0 && entry.alignment < r.align)
      invalid(r.loc, "class alignment weaker than a field");
    r.size = int(align_up(std::max(1, r.size), r.align));
    r.complete = true;
    observe_layout(ctx, r, "module");
    parser.complete_special_members(r);
    visiting.erase(name);
  };
  for (auto &[name, entry] : records)
    define(define, name, entry);
}
} // namespace cf::front
