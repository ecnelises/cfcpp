#include "front/layout.hpp"
#include "front/lower.hpp"
#include "front/modules.hpp"
#include "front/parser.hpp"
#include <algorithm>
#include <bit>

namespace cf::front {
namespace {
bool uses_self(Expr e, const Variable *self) {
  if (!e)
    return false;
  if (e->kind == N::This ||
      (e->kind == N::Name &&
       (e->var == self || e->var->storage == Storage::Parameter)))
    return true;
  return std::ranges::any_of(
      e->children, [&](Expr child) { return uses_self(child, self); });
}

ValuePattern extract_field_expr(const Context &ctx, const ModuleScope &scope,
                                Expr e, const Variable *self, const Record &r,
                                const FileSet &earlier, unsigned depth = 0) {
  if (!e || depth >= 64)
    return {};
  if (e->kind == N::Cast && e->children.size() == 1 && e->type &&
      e->type->scalar() && e->arg()->type && e->arg()->type->scalar() &&
      e->text.empty())
    return extract_field_expr(ctx, scope, e->arg(), self, r, earlier,
                              depth + 1);
  if (e->kind == N::Init && e->type &&
      (e->type->array() || (e->type->object() && !e->type->record->is_union &&
                            e->type->record->aggregate()))) {
    if (e->text == "default" || e->text == "value") {
      auto node = std::make_shared<DependentValue>();
      node->loc = e->loc;
      node->is_init = true;
      return node;
    }
    if (!e->text.empty() || e->children.size() > 256)
      return {};
    vector<ValuePattern> elems;
    elems.reserve(e->children.size());
    for (auto child : e->children) {
      auto parsed =
          extract_field_expr(ctx, scope, child, self, r, earlier, depth + 1);
      if (!parsed)
        return {};
      elems.push_back(std::move(parsed));
    }
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->is_init = true;
    node->elements = std::move(elems);
    return node;
  }
  if (e->kind == N::Literal && e->type && e->type->scalar()) {
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->literal_kind = e->type->plain->k;
    node->literal = e->bits;
    if (node->literal_kind == K::Enum) {
      if (e->type->plain->unit_local)
        return {};
      node->enum_type = e->type->plain;
      node->enum_name =
          string(ModuleVisibility::relative(e->type->plain->name));
    }
    return node;
  }
  auto prefix = scope.prefix + "::";
  if (e->kind == N::Name && e->var && e->var->storage == Storage::Global &&
      !e->var->owner && !e->var->is_static && !e->var->type->ref() &&
      e->var->type->scalar() && e->var->name.starts_with(prefix) &&
      ctx.declarations.objects.contains(e->var->name)) {
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->object_name = e->var->name.substr(prefix.size());
    return node;
  }
  if (e->kind == N::Call && e->fn && !e->fn->owner && !e->fn->local &&
      !e->fn->variadic && !e->fn->is_deleted && e->fn->result &&
      e->fn->result->scalar() && e->fn->name.starts_with(prefix)) {
    auto it = ctx.overloads.find(e->fn->name);
    if (it != ctx.overloads.end() && it->second.size() == 1 &&
        e->children.size() == e->fn->params.size()) {
      vector<ValuePattern> args;
      args.reserve(e->children.size());
      for (auto child : e->children) {
        auto parsed =
            extract_field_expr(ctx, scope, child, self, r, earlier, depth + 1);
        if (!parsed)
          return {};
        args.push_back(std::move(parsed));
      }
      auto node = std::make_shared<DependentValue>();
      node->loc = e->loc;
      node->callee_name = e->fn->name.substr(prefix.size());
      node->call_args = std::move(args);
      return node;
    }
  }
  if (e->kind == N::Field && e->var && e->var->owner == &r &&
      earlier.contains(e->var->name) && e->children.size() == 1) {
    auto base = e->arg();
    bool is_self = (base->kind == N::Name && base->var == self) ||
                   (base->kind == N::Deref && base->children.size() == 1 &&
                    base->arg()->kind == N::Name && base->arg()->var == self);
    if (is_self) {
      auto node = std::make_shared<DependentValue>();
      node->loc = e->loc;
      node->field_name = e->var->name;
      return node;
    }
    return {};
  }
  if (e->kind == N::Unary && e->children.size() == 1 &&
      DependentValue::operation(e->text, true)) {
    auto left =
        extract_field_expr(ctx, scope, e->arg(), self, r, earlier, depth + 1);
    if (!left)
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->op = e->text;
    node->left = std::move(left);
    return node;
  }
  if (e->kind == N::Binary && e->children.size() == 2 &&
      DependentValue::operation(e->text, false)) {
    auto left =
        extract_field_expr(ctx, scope, e->arg(0), self, r, earlier, depth + 1);
    auto right =
        extract_field_expr(ctx, scope, e->arg(1), self, r, earlier, depth + 1);
    if (!left || !right)
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->op = e->text;
    node->left = std::move(left);
    node->right = std::move(right);
    return node;
  }
  return {};
}

bool needs_module_entities(const ValuePattern &pattern) {
  if (!pattern)
    return false;
  if (!pattern->object_name.empty() || !pattern->callee_name.empty())
    return true;
  if (needs_module_entities(pattern->left) ||
      needs_module_entities(pattern->right))
    return true;
  if (std::ranges::any_of(pattern->elements, needs_module_entities))
    return true;
  return std::ranges::any_of(pattern->call_args, needs_module_entities);
}

ValuePattern rebind_record_enums(const ValuePattern &pattern,
                                 const Context &ctx, const ModuleScope &scope,
                                 const Loc &loc) {
  if (!pattern)
    return {};
  auto node = std::make_shared<DependentValue>(*pattern);
  if (node->literal_kind == K::Enum && !node->enum_name.empty()) {
    auto found = ctx.names.find(scope.prefix + "::" + node->enum_name);
    if (found == ctx.names.end() || found->second->k != K::Enum)
      fail(loc, "invalid enumeration constant in module interface",
           "E.module.image");
    node->enum_type = found->second->plain;
  }
  if (!node->object_name.empty()) {
    auto found = ctx.globals.find(scope.prefix + "::" + node->object_name);
    if (found == ctx.globals.end() ||
        found->second->storage != Storage::Global || found->second->is_static ||
        found->second->owner)
      fail(loc, "unknown module object in member initializer",
           "E.module.image");
  }
  if (!node->callee_name.empty()) {
    auto found = ctx.overloads.find(scope.prefix + "::" + node->callee_name);
    if (found == ctx.overloads.end() || found->second.size() != 1)
      fail(loc, "unknown module function in member initializer",
           "E.module.image");
  }
  for (auto &a : node->call_args)
    a = rebind_record_enums(a, ctx, scope, loc);
  for (auto &el : node->elements)
    el = rebind_record_enums(el, ctx, scope, loc);
  node->left = rebind_record_enums(node->left, ctx, scope, loc);
  node->right = rebind_record_enums(node->right, ctx, scope, loc);
  return node;
}

bool no_bit_fields(Ty t, size_t depth = 0) {
  if (depth >= ModuleDeclarations::max_layers)
    return false;
  if (t->array())
    return no_bit_fields(t->elem, depth + 1);
  if (!t->object())
    return true;
  return std::ranges::all_of(t->record->fields, [&](Variable *f) {
    return !f->is_bit_field() && no_bit_fields(f->type, depth + 1);
  });
}

string encode_bits(uint64_t bits, int size) {
  string bytes(size, '\0');
  for (int i = 0; i < size; ++i)
    bytes[i] = char((bits >> (i * 8)) & 0xffu);
  return bytes;
}

Expr reconstruct_constant(Context &ctx, Ty type, string_view bytes,
                          const Loc &loc, size_t depth = 0) {
  if (depth >= ModuleDeclarations::max_layers)
    fail(loc, "deeply nested initializer in module interface",
         "E.module.image");
  if (type->scalar()) {
    auto e = ctx.literal(loc, type->plain,
                         ModuleDeclarations::Object::scalar_bits(bytes));
    e->integer_literal = type->k != K::Bool;
    return e;
  }
  if (type->array()) {
    int stride = type->elem->size();
    Args elements;
    elements.reserve(type->count);
    for (int i = 0; i < type->count; ++i)
      elements.push_back(reconstruct_constant(
          ctx, type->elem, bytes.substr(i * stride, stride), loc, depth + 1));
    return ctx.make(N::Init, loc, type, std::move(elements));
  }
  Args members;
  members.reserve(type->record->fields.size());
  for (auto field : type->record->fields)
    members.push_back(reconstruct_constant(
        ctx, field->type, bytes.substr(field->offset, field->type->size()), loc,
        depth + 1));
  return ctx.make(N::Init, loc, type, std::move(members));
}
} // namespace

Expr ModuleDeclarations::reconstruct_field_init(
    Context &ctx, Parser &parser, const ModuleScope &scope, Ty target,
    const ValuePattern &pattern, Variable *self, Record &owner, const Loc &loc,
    unsigned depth) {
  if (depth >= 64)
    fail(loc, "deeply nested initializer in module interface",
         "E.module.image");
  if (pattern->is_init) {
    bool is_arr = target->array();
    bool is_agg = target->object() && !target->record->is_union &&
                  target->record->aggregate();
    if (!is_arr && !is_agg)
      fail(loc, "invalid aggregate initializer in module interface",
           "E.module.image");
    size_t max_count =
        is_arr ? size_t(target->count) : target->record->fields.size();
    if (pattern->elements.size() > max_count)
      fail(loc, "too many elements in module member initializer",
           "E.module.image");
    Args items;
    items.reserve(pattern->elements.size());
    for (size_t i = 0; i < pattern->elements.size(); ++i) {
      Ty elem_type = is_arr ? target->elem : target->record->fields[i]->type;
      items.push_back(reconstruct_field_init(ctx, parser, scope, elem_type,
                                             pattern->elements[i], self, owner,
                                             loc, depth + 1));
    }
    auto list = ctx.make(N::Init, pattern->loc, nullptr, std::move(items));
    try {
      return parser.initialize(target, list, true);
    } catch (const Error &e) {
      fail(loc, string(e.what()) + " in module interface", "E.module.image");
    }
  }
  auto expr = rebind_record_enums(pattern, ctx, scope, loc);
  auto formed =
      expr->substitute(ctx, Template{}, Scope{}, nullptr, self, &owner);
  if (!formed)
    fail(loc, string(formed.error().what()) + " in module interface",
         "E.module.image");
  try {
    return parser.initialize(target, *formed);
  } catch (const Error &e) {
    fail(loc, string(e.what()) + " in module interface", "E.module.image");
  }
}

ModuleDeclarations::Aggregate
ModuleDeclarations::Aggregate::capture(Context &ctx, const ModuleScope &scope,
                                       const Record &r) {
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
  FileSet earlier;
  auto add = [&](Variable *v) {
    if (v->access != Access::Public || v->anonymous_union || v->indeterminate ||
        v->storage != Storage::Field)
      unsupported(v->loc, "a non-public or unsupported field");
    Field field{v->name,
                v->loc,
                Type::capture(ctx, scope, v->type, v->loc),
                v->alignment,
                v->bit_width,
                v->mutable_field,
                v->no_unique_address};
    if (v->has_initializer()) {
      if (!v->init || v->pending_default || v->type->ref() ||
          v->type->is_volatile || v->type->incomplete())
        unsupported(v->loc, "a non-constant member initializer");
      if (uses_self(v->init, v->initializer_self)) {
        bool supported_type =
            v->type->scalar() || v->is_bit_field() || v->type->array() ||
            (v->type->object() && !v->type->record->is_union &&
             v->type->record->aggregate());
        if (r.is_union || !supported_type)
          unsupported(v->loc, "a non-constant member initializer");
        auto expr = extract_field_expr(ctx, scope, v->init, v->initializer_self,
                                       r, earlier);
        if (!expr)
          unsupported(v->loc, "a non-constant member initializer");
        field.has_initializer = true;
        field.expression = std::move(expr);
      } else if (v->type->scalar() || v->is_bit_field()) {
        auto c = try_constant(ctx, v->init);
        if (!c || v->type->size() > 8) {
          auto expr = r.is_union
                          ? ValuePattern{}
                          : extract_field_expr(ctx, scope, v->init,
                                               v->initializer_self, r, earlier);
          if (!expr)
            unsupported(v->loc, "a non-constant member initializer");
          field.has_initializer = true;
          field.expression = std::move(expr);
        } else {
          auto bytes = encode_bits(c->bits, v->type->size());
          if (!v->is_bit_field() && !Object::valid_value(v->type, bytes))
            unsupported(v->loc, "a non-constant member initializer");
          field.has_initializer = true;
          field.initializer = std::move(bytes);
        }
      } else {
        auto try_expr = [&] {
          bool supported_type =
              v->type->array() ||
              (v->type->object() && !v->type->record->is_union &&
               v->type->record->aggregate());
          if (!r.is_union && supported_type)
            if (auto expr = extract_field_expr(
                    ctx, scope, v->init, v->initializer_self, r, earlier)) {
              field.has_initializer = true;
              field.expression = std::move(expr);
              return true;
            }
          return false;
        };
        if (size_t(v->type->size()) > Object::max_bytes ||
            !no_bit_fields(v->type)) {
          if (!try_expr())
            unsupported(v->loc, "a non-constant member initializer");
        } else {
          Variable temp{v->name, ctx.types.qualify(v->type, true), v->loc,
                        Storage::Global};
          temp.constant = true;
          temp.inline_storage = true;
          temp.init = v->init;
          bool ok = false;
          try {
            static_initialize(ctx, temp, false);
            ok = temp.image && temp.image->fixups.empty() &&
                 temp.image->active.empty() && temp.image->inactive.empty() &&
                 Object::valid_value(v->type, temp.image->bytes);
          } catch (const Error &) {
            ok = false;
          }
          if (ok) {
            field.has_initializer = true;
            field.initializer = std::move(temp.image->bytes);
          } else if (!try_expr()) {
            unsupported(v->loc, "a non-constant member initializer");
          }
        }
      }
    }
    if (!r.is_union && !v->name.empty())
      earlier.insert(v->name);
    result.fields.push_back(std::move(field));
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
  return n > 0 && n <= 4096 && std::has_single_bit(unsigned(n));
}
[[noreturn]] void invalid(const Loc &loc, string message) {
  fail(loc, std::move(message) + " in module interface", "E.module.image");
}
} // namespace

void ModuleDeclarations::declare_records(Context &ctx,
                                         ModuleScope &scope) const {
  if (records.empty())
    return;
  auto path = [&](const string &name) { return scope.prefix + "::" + name; };
  // Allocate identities before restoring templates or resolving any field.
  // Pointers may be cyclic and declaration order need not match definition
  // order.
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
}

void ModuleDeclarations::define_records(Context &ctx,
                                        ModuleScope &scope) const {
  if (records.empty())
    return;
  auto path = [&](const string &name) { return scope.prefix + "::" + name; };
  // A by-value edge requires a complete type. Use the ordinary layout and
  // special-member services. No byte offset comes from the interface.
  Parser parser(ctx, {});
  FileSet visiting;
  auto prepare_value_types = [&](auto &&visit, auto &&prepare, const Type &t,
                                 bool in_argument) -> void {
    if (t.record && (in_argument || t.layers.empty() ||
                     t.layers.front().kind == K::Array)) {
      if (t.specialization) {
        for (auto &arg : t.arguments)
          if (arg.type)
            prepare(visit, prepare, *arg.type, true);
      } else {
        auto nested = records.find(t.base);
        if (nested != records.end() &&
            !(in_argument && visiting.contains(nested->first)))
          visit(visit, nested->first, nested->second);
      }
    }
  };
  auto define = [&](auto &&visit, const string &name,
                    const Aggregate &entry) -> void {
    auto &r = *ctx.names.at(path(name))->record;
    if (r.complete || !entry.complete)
      return;
    if (visiting.size() >= max_layers || !visiting.insert(name).second)
      invalid(r.loc, "invalid by-value class dependency");
    r.align = std::max(r.align, entry.alignment);
    size_t initialized = 0;
    for (auto &f : entry.fields) {
      auto &loc = f.location;
      // Forming an array or a by-value specialization needs its complete
      // element or referenced records first. An argument pointing back to
      // a record currently being defined can remain incomplete (e.g.
      // Ptr<Node>).
      prepare_value_types(visit, prepare_value_types, f.type, false);
      auto type = f.type.intern(ctx, scope, loc);
      if (type->object() || type->array()) {
        auto elem = type;
        while (elem->array())
          elem = elem->elem;
        if (elem->object() && !elem->record->complete) {
          try {
            parser.complete_class(elem, loc);
          } catch (const Error &e) {
            invalid(loc, e.what());
          }
        }
      }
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
      if (f.has_initializer) {
        if (f.name.empty() || (r.is_union && ++initialized > 1) ||
            type->ref() || type->is_volatile)
          invalid(loc, "invalid field initializer");
        if (f.expression) {
          bool supported_type = type->scalar() || v->is_bit_field() ||
                                type->array() ||
                                (type->object() && !type->record->is_union &&
                                 type->record->aggregate());
          if (r.is_union || !supported_type)
            invalid(loc, "invalid field initializer expression");
          if (!needs_module_entities(f.expression)) {
            auto self = ctx.variable("this", ctx.types.ptr(r.type), loc,
                                     Storage::Parameter);
            v->init = reconstruct_field_init(ctx, parser, scope, type,
                                             f.expression, self, r, loc);
            v->initializer_self = self;
          }
        } else if (f.initializer.size() > Object::max_bytes) {
          invalid(loc, "invalid field initializer");
        } else if (v->is_bit_field()) {
          if (!type->integral() ||
              f.initializer.size() != size_t(type->size()) ||
              f.initializer.size() > 8)
            invalid(loc, "invalid bit-field initializer");
          auto e =
              ctx.literal(loc, type->plain, Object::scalar_bits(f.initializer));
          e->integer_literal = type->k != K::Bool;
          v->init = e;
        } else {
          if (!Object::valid_value(type, f.initializer) || !no_bit_fields(type))
            invalid(loc, "invalid field initializer");
          v->init = reconstruct_constant(ctx, type, f.initializer, loc);
        }
      }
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

void ModuleDeclarations::restore_record_initializers(
    Context &ctx, const ModuleScope &scope) const {
  Parser parser(ctx, {});
  auto validate_pattern = [&](auto &&self_fn, const ValuePattern &pattern,
                              const Loc &loc) -> void {
    if (!pattern)
      return;
    if (!pattern->object_name.empty()) {
      auto found = ctx.globals.find(scope.prefix + "::" + pattern->object_name);
      if (found == ctx.globals.end() ||
          found->second->storage != Storage::Global ||
          found->second->is_static || found->second->owner)
        fail(loc, "unknown module object in template member initializer",
             "E.module.image");
    }
    if (!pattern->callee_name.empty()) {
      auto found =
          ctx.overloads.find(scope.prefix + "::" + pattern->callee_name);
      if (found == ctx.overloads.end() || found->second.size() != 1)
        fail(loc, "unknown module function in template member initializer",
             "E.module.image");
    }
    for (auto &a : pattern->call_args)
      self_fn(self_fn, a, loc);
    for (auto &el : pattern->elements)
      self_fn(self_fn, el, loc);
    self_fn(self_fn, pattern->left, loc);
    self_fn(self_fn, pattern->right, loc);
  };
  for (auto &[name, entry] : records) {
    bool updated = false;
    auto &r = *ctx.names.at(scope.prefix + "::" + name)->record;
    for (auto &f : entry.fields) {
      if (!f.expression || !needs_module_entities(f.expression))
        continue;
      auto *v = r.field(f.name);
      if (!v)
        invalid(f.location, "missing field for deferred initializer");
      auto self = ctx.variable("this", ctx.types.ptr(r.type), f.location,
                               Storage::Parameter);
      v->init = reconstruct_field_init(ctx, parser, scope, v->type,
                                       f.expression, self, r, f.location);
      v->initializer_self = self;
      updated = true;
    }
    if (updated)
      parser.complete_special_members(r);
  }
  for (auto &def : templates) {
    if (!def.record)
      continue;
    for (auto &f : def.record->fields)
      if (f.default_value)
        validate_pattern(validate_pattern, f.default_value, f.init_location);
  }
}
} // namespace cf::front
