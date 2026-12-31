#include "front/allocation.hpp"
#include "front/layout.hpp"
#include "front/lower.hpp"
#include "front/modules.hpp"
#include "front/parser.hpp"
#include "front/reflection.hpp"
#include <algorithm>
#include <bit>

namespace cf::front {
namespace {
string ordering_name(Ty t) {
  if (!t || !t->object())
    return {};
  if (t->plain->name == "std::strong_ordering")
    return "strong_ordering";
  if (t->plain->name == "std::weak_ordering")
    return "weak_ordering";
  if (t->plain->name == "std::partial_ordering")
    return "partial_ordering";
  return {};
}

bool is_synthesized_eq(const Function *m, const vector<Function *> &methods) {
  if (!m || !m->defaulted || !m->name.ends_with("::operator=="))
    return false;
  return std::ranges::any_of(methods, [&](const Function *o) {
    return o && o != m && o->defaulted && o->name.ends_with("::operator<=>") &&
           o->declared_at == m->declared_at &&
           o->params.size() == m->params.size();
  });
}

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
                                const FileSet &earlier, unsigned depth = 0,
                                const Vars *params = nullptr) {
  if (!e || depth >= 64)
    return {};
  // Reapply array and function decay at the point of initialization.
  // Unlike an explicit address, decay does not point at an entire array.
  if (e->kind == N::Address && e->text == "decay" && e->children.size() == 1)
    return extract_field_expr(ctx, scope, e->arg(), self, r, earlier, depth + 1,
                              params);
  if (e->kind == N::Cast && !depth && e->children.size() == 1 &&
      (e->text == "base" || e->text == "reference" ||
       (e->type && e->type->ptr() && e->text == "implicit")))
    return extract_field_expr(ctx, scope, e->arg(), self, r, earlier, depth + 1,
                              params);
  if (e->kind == N::Cast && e->children.size() == 1 && e->type &&
      e->type->scalar() && !e->type->ptr() && !e->type->member() &&
      e->type->k != K::Null && e->arg()->type && e->arg()->type->scalar() &&
      (e->text.empty() || e->text == "implicit" || e->text == "explicit" ||
       e->text == "value")) {
    if (e->type->plain == e->arg()->type->plain)
      return extract_field_expr(ctx, scope, e->arg(), self, r, earlier,
                                depth + 1, params);
    auto inner = extract_field_expr(ctx, scope, e->arg(), self, r, earlier,
                                    depth + 1, params);
    if (!inner)
      return {};
    auto target_kind = e->type->plain->k;
    if (target_kind == K::Enum && e->type->plain->unit_local)
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->op = "cast";
    node->cast_kind = target_kind;
    if (target_kind == K::Enum) {
      node->enum_type = e->type->plain;
      node->enum_name =
          string(ModuleVisibility::relative(e->type->plain->name));
    }
    node->left = std::move(inner);
    return node;
  }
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
    vector<DependentValue::InitClause> elems;
    elems.reserve(e->children.size());
    for (auto child : e->children) {
      auto parsed = extract_field_expr(ctx, scope, child, self, r, earlier,
                                       depth + 1, params);
      if (!parsed)
        return {};
      elems.push_back({std::move(parsed)});
    }
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->is_init = true;
    node->elements = std::move(elems);
    return node;
  }
  if (e->kind == N::String && e->type && e->type->array()) {
    auto it = std::ranges::find(ctx.strings, e->text, &ir::Data::name);
    if (it == ctx.strings.end() ||
        it->bytes.size() > ModuleDeclarations::Object::max_bytes)
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->literal_kind = e->type->elem->k;
    node->string_bytes = std::make_shared<const string>(it->bytes);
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
  if (e->kind == N::Name && e->var &&
      (e->var->storage == Storage::Parameter ||
       e->var->storage == Storage::Local)) {
    if (params) {
      auto it = std::ranges::find(*params, e->var);
      if (it != params->end()) {
        auto node = std::make_shared<DependentValue>();
        node->loc = e->loc;
        node->parameter = size_t(it - params->begin());
        return node;
      }
    }
  }
  auto prefix = scope.prefix + "::";
  if (e->kind == N::Name && e->var && e->var->storage == Storage::Global &&
      !e->var->owner && !e->var->is_static && !e->var->type->ref() &&
      e->var->name.starts_with(prefix) &&
      ctx.declarations.objects.contains(e->var->name)) {
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->object_name = e->var->name.substr(prefix.size());
    return node;
  }
  if (e->kind == N::Function && e->fn && !e->fn->owner && !e->fn->local &&
      !e->fn->is_deleted && !e->fn->function_template && e->children.empty() &&
      e->fn->name.starts_with(prefix)) {
    auto set = ModuleVisibility::local_functions(ctx, e->fn->name);
    auto pos = std::ranges::find(set, e->fn);
    if (pos == set.end())
      return {};
    auto node = std::make_shared<DependentValue>();
    node->op = "function-id";
    node->loc = e->loc;
    node->callee_name = e->fn->name.substr(prefix.size());
    node->callee_index = 1 + size_t(pos - set.begin());
    return node;
  }
  if (e->kind == N::Call && e->fn && !e->fn->owner && !e->fn->local &&
      !e->fn->variadic && !e->fn->is_deleted && e->fn->result &&
      (e->fn->result->scalar() || e->fn->result->ref() ||
       (e->fn->result->object() && !e->fn->result->record->is_union &&
        e->fn->result->record->aggregate())) &&
      e->fn->name.starts_with(prefix) &&
      e->children.size() == e->fn->params.size() && e->children.size() <= 16) {
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->callee_name = e->fn->name.substr(prefix.size());
    if (e->fn->function_template) {
      auto *def = e->fn->pattern;
      if (!ctx.modules || !def || e->fn->explicit_specialization)
        return {};
      auto set = ModuleVisibility::local_templates(ctx, e->fn->name);
      auto pos = std::ranges::find(set, def);
      auto &instances = ctx.modules->function_instances;
      auto it = instances.find(e->fn);
      if (pos == set.end() || it == instances.end() ||
          it->second.args.size() > 16)
        return {};
      // A flattened argument list can only reproduce a trailing pack.
      for (auto &param : def->params)
        if (param.template_params ||
            (param.pack && &param != &def->params.back()))
          return {};
      node->callee_index = 1 + size_t(pos - set.begin());
      auto &targs = node->callee_template_args.emplace();
      for (auto &arg : it->second.args) {
        auto &result = targs.emplace_back();
        if (arg.value) {
          result.expression = extract_field_expr(ctx, scope, arg.value, nullptr,
                                                 r, earlier, depth + 1);
          if (!result.expression)
            return {};
        } else {
          if (!arg.type || arg.type->deduction)
            return {};
          auto use = std::make_shared<DependentValue::TypeUse>();
          use->image.location = e->loc;
          use->image.fixed =
              ModuleDeclarations::Type::capture(ctx, scope, arg.type, e->loc);
          result.pattern = std::move(use);
        }
      }
    } else {
      auto set = ModuleVisibility::local_functions(ctx, e->fn->name);
      auto pos = std::ranges::find(set, e->fn);
      if (pos == set.end())
        return {};
      if (set.size() > 1 || ctx.generic.contains(e->fn->name))
        node->callee_index = 1 + size_t(pos - set.begin());
    }
    for (auto child : e->children) {
      auto parsed = extract_field_expr(ctx, scope, child, self, r, earlier,
                                       depth + 1, params);
      if (!parsed)
        return {};
      node->call_args.push_back(std::move(parsed));
    }
    return node;
  }
  if (e->kind == N::Call && e->fn && e->fn->owner == &r && !e->fn->local &&
      !e->fn->variadic && !e->fn->is_deleted && !e->fn->is_virtual &&
      !e->fn->ctor && !e->fn->dtor && e->fn->result &&
      e->fn->result->scalar() && !r.is_union) {
    auto it = ctx.overloads.find(e->fn->name);
    if (it != ctx.overloads.end() && it->second.size() == 1) {
      size_t arg_start = 0;
      bool recv_ok = false;
      if (e->fn->is_static) {
        recv_ok = e->children.size() == e->fn->params.size();
      } else if (e->fn->implicit_object() && self &&
                 e->children.size() == 1 + e->fn->params.size()) {
        auto base = e->arg(0);
        recv_ok = (base->kind == N::Name && base->var == self) ||
                  (base->kind == N::Deref && base->children.size() == 1 &&
                   base->arg()->kind == N::Name && base->arg()->var == self);
        arg_start = 1;
      }
      if (recv_ok) {
        vector<ValuePattern> args;
        args.reserve(e->children.size() - arg_start);
        bool ok = true;
        for (size_t i = arg_start; i < e->children.size(); ++i) {
          auto parsed = extract_field_expr(ctx, scope, e->children[i], self, r,
                                           earlier, depth + 1, params);
          if (!parsed) {
            ok = false;
            break;
          }
          args.push_back(std::move(parsed));
        }
        if (ok) {
          auto node = std::make_shared<DependentValue>();
          node->loc = e->loc;
          node->is_member_call = true;
          node->callee_name = string(unqualified(e->fn->name));
          node->call_args = std::move(args);
          return node;
        }
      }
    }
  }
  if (e->kind == N::Call && e->fn && e->fn->owner && !e->fn->local &&
      !e->fn->variadic && !e->fn->is_deleted && !e->fn->is_virtual &&
      !e->fn->ctor && !e->fn->dtor && !e->fn->is_static &&
      e->fn->implicit_object() &&
      e->children.size() == 1 + e->fn->params.size()) {
    auto base = e->arg(0);
    bool is_arrow = base->kind == N::Deref && base->children.size() == 1 &&
                    base->text != "[]";
    if (auto obj = extract_field_expr(ctx, scope, is_arrow ? base->arg() : base,
                                      self, r, earlier, depth + 1, params)) {
      vector<ValuePattern> args;
      args.reserve(e->children.size() - 1);
      bool ok = true;
      for (size_t i = 1; i < e->children.size(); ++i) {
        auto parsed = extract_field_expr(ctx, scope, e->children[i], self, r,
                                         earlier, depth + 1, params);
        if (!parsed) {
          ok = false;
          break;
        }
        args.push_back(std::move(parsed));
      }
      if (ok) {
        auto node = std::make_shared<DependentValue>();
        node->loc = e->loc;
        node->op = is_arrow ? "->" : ".";
        node->left = std::move(obj);
        node->is_member_call = true;
        node->callee_name = string(unqualified(e->fn->name));
        node->call_args = std::move(args);
        return node;
      }
    }
  }
  if (e->kind == N::Field && e->var && e->children.size() == 1) {
    auto base = e->arg();
    bool is_self = (base->kind == N::Name && base->var == self) ||
                   (base->kind == N::Deref && base->children.size() == 1 &&
                    base->arg()->kind == N::Name && base->arg()->var == self);
    if (is_self && e->var->owner == &r && earlier.contains(e->var->name)) {
      auto node = std::make_shared<DependentValue>();
      node->loc = e->loc;
      node->field_name = e->var->name;
      return node;
    }
    if (base->kind == N::Deref && base->children.size() == 1 &&
        base->text != "[]") {
      if (auto obj = extract_field_expr(ctx, scope, base->arg(), self, r,
                                        earlier, depth + 1, params)) {
        auto node = std::make_shared<DependentValue>();
        node->loc = e->loc;
        node->op = "->";
        node->field_name = e->var->name;
        node->left = std::move(obj);
        return node;
      }
      return {};
    }
    if (auto obj = extract_field_expr(ctx, scope, base, self, r, earlier,
                                      depth + 1, params)) {
      auto node = std::make_shared<DependentValue>();
      node->loc = e->loc;
      node->op = ".";
      node->field_name = e->var->name;
      node->left = std::move(obj);
      return node;
    }
    return {};
  }
  if (e->kind == N::Deref && e->text == "[]" && e->children.size() == 1 &&
      e->arg()->kind == N::Binary && e->arg()->text == "+" &&
      e->arg()->children.size() == 2) {
    auto obj = extract_field_expr(ctx, scope, e->arg()->arg(0), self, r,
                                  earlier, depth + 1, params);
    auto idx = extract_field_expr(ctx, scope, e->arg()->arg(1), self, r,
                                  earlier, depth + 1, params);
    if (!obj || !idx)
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->op = "[]";
    node->left = std::move(obj);
    node->right = std::move(idx);
    return node;
  }
  if (e->kind == N::Deref && e->text != "[]" && e->children.size() == 1) {
    auto left = extract_field_expr(ctx, scope, e->arg(), self, r, earlier,
                                   depth + 1, params);
    if (!left)
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->op = "*";
    node->left = std::move(left);
    return node;
  }
  if (e->kind == N::Address && e->text == "&" && e->children.size() == 1) {
    auto left = extract_field_expr(ctx, scope, e->arg(), self, r, earlier,
                                   depth + 1, params);
    if (!left)
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->op = "&";
    node->left = std::move(left);
    return node;
  }
  if (e->kind == N::Unary && e->children.size() == 1 &&
      DependentValue::operation(e->text, true)) {
    auto left = extract_field_expr(ctx, scope, e->arg(), self, r, earlier,
                                   depth + 1, params);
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
    auto left = extract_field_expr(ctx, scope, e->arg(0), self, r, earlier,
                                   depth + 1, params);
    auto right = extract_field_expr(ctx, scope, e->arg(1), self, r, earlier,
                                    depth + 1, params);
    if (!left || !right)
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->op = e->text;
    node->left = std::move(left);
    node->right = std::move(right);
    return node;
  }
  if (e->kind == N::Conditional && e->children.size() == 3) {
    auto cond = extract_field_expr(ctx, scope, e->arg(0), self, r, earlier,
                                   depth + 1, params);
    auto yes = extract_field_expr(ctx, scope, e->arg(1), self, r, earlier,
                                  depth + 1, params);
    auto no = extract_field_expr(ctx, scope, e->arg(2), self, r, earlier,
                                 depth + 1, params);
    if (!cond || !yes || !no)
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = e->loc;
    node->op = "?:";
    node->left = std::move(cond);
    node->right = std::move(yes);
    node->third = std::move(no);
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
      needs_module_entities(pattern->right) ||
      needs_module_entities(pattern->third))
    return true;
  if (std::ranges::any_of(pattern->elements, needs_module_entities,
                          &DependentValue::InitClause::value))
    return true;
  return std::ranges::any_of(pattern->call_args, needs_module_entities);
}

ValuePattern rebind_record_enums(const ValuePattern &pattern, Context &ctx,
                                 const ModuleScope &scope, const Loc &loc) {
  if (!pattern)
    return {};
  auto node = std::make_shared<DependentValue>(*pattern);
  if ((node->literal_kind == K::Enum || node->cast_kind == K::Enum) &&
      !node->enum_name.empty()) {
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
  if (!node->callee_name.empty() && !node->is_member_call &&
      !node->callee_index) {
    auto found = ctx.overloads.find(scope.prefix + "::" + node->callee_name);
    if (found == ctx.overloads.end() || found->second.size() != 1)
      fail(loc, "unknown module function in member initializer",
           "E.module.image");
  }
  if (node->callee_template_args)
    for (auto &arg : *node->callee_template_args) {
      arg.expression = rebind_record_enums(arg.expression, ctx, scope, loc);
      if (arg.pattern) {
        auto use = std::make_shared<DependentValue::TypeUse>(*arg.pattern);
        if (node->callee_index) {
          // A provider-selected argument is already a complete type,
          // including cv-qualification, pointers and references.
          auto &image = use->image;
          if (!image.fixed)
            fail(loc, "missing resolved type in module call", "E.module.image");
          auto t = image.fixed->intern(ctx, scope, image.location);
          use->bound = DependentType{image.location, t};
        } else
          use->bound = use->image.intern(ctx, scope);
        arg.pattern = std::move(use);
      }
    }
  for (auto &a : node->call_args)
    a = rebind_record_enums(a, ctx, scope, loc);
  for (auto &el : node->elements)
    el.value = rebind_record_enums(el.value, ctx, scope, loc);
  node->left = rebind_record_enums(node->left, ctx, scope, loc);
  node->right = rebind_record_enums(node->right, ctx, scope, loc);
  node->third = rebind_record_enums(node->third, ctx, scope, loc);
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

ValuePattern ModuleDeclarations::capture_return_expr(const Context &ctx,
                                                     const ModuleScope &scope,
                                                     const Function &f,
                                                     const Record *owner,
                                                     const FileSet *fields) {
  if (!f.defined || !f.body || f.body->kind != N::Block ||
      f.body->children.empty() || f.body->children.size() > 16)
    return {};
  if (!f.result || f.result->ref() || f.result->is_volatile ||
      f.result->incomplete() ||
      !(f.result->scalar() ||
        (f.result->object() && !f.result->record->is_union &&
         f.result->record->aggregate())))
    return {};
  const Record empty_record{"", {}};
  const FileSet empty_fields;
  Vars cur_params = f.params;
  auto extract_stmt = [&](auto &&self_fn, Expr stmt,
                          unsigned depth) -> ValuePattern {
    if (!stmt || depth >= 16)
      return {};
    while (stmt->kind == N::Block && stmt->children.size() == 1)
      stmt = stmt->children[0];
    if (stmt->kind == N::Return && stmt->children.size() == 1) {
      Expr val = stmt->arg();
      if (val->kind == N::Cast && val->text == "implicit" &&
          val->children.size() == 1 && val->type && f.result->scalar() &&
          val->type->plain == f.result->plain && val->arg()->type &&
          val->arg()->type->scalar())
        val = val->arg();
      return extract_field_expr(ctx, scope, val, owner ? f.self : nullptr,
                                owner ? *owner : empty_record,
                                fields ? *fields : empty_fields, 0,
                                &cur_params);
    }
    if (stmt->kind == N::If && stmt->children.size() == 3 && stmt->arg(2)) {
      auto cond =
          extract_field_expr(ctx, scope, stmt->arg(0), owner ? f.self : nullptr,
                             owner ? *owner : empty_record,
                             fields ? *fields : empty_fields, 0, &cur_params);
      auto yes = self_fn(self_fn, stmt->arg(1), depth + 1);
      auto no = self_fn(self_fn, stmt->arg(2), depth + 1);
      if (!cond || !yes || !no)
        return {};
      auto node = std::make_shared<DependentValue>();
      node->loc = stmt->loc;
      node->op = "if";
      node->left = std::move(cond);
      node->right = std::move(yes);
      node->third = std::move(no);
      return node;
    }
    return {};
  };
  auto extract_seq = [&](auto &&self_fn, size_t idx,
                         unsigned depth) -> ValuePattern {
    if (idx >= f.body->children.size() || depth >= 16)
      return {};
    Expr stmt = f.body->children[idx];
    while (stmt && stmt->kind == N::Block && stmt->children.size() == 1)
      stmt = stmt->children[0];
    if (stmt && stmt->kind == N::Decl && stmt->var &&
        stmt->children.size() == 1 && !stmt->var->is_static &&
        !stmt->var->thread_storage && stmt->var->type &&
        stmt->var->type->scalar() && !stmt->var->type->ref() &&
        idx + 1 < f.body->children.size()) {
      auto init =
          extract_field_expr(ctx, scope, stmt->arg(), owner ? f.self : nullptr,
                             owner ? *owner : empty_record,
                             fields ? *fields : empty_fields, 0, &cur_params);
      if (!init)
        return {};
      cur_params.push_back(stmt->var);
      auto rest = self_fn(self_fn, idx + 1, depth + 1);
      cur_params.pop_back();
      if (!rest)
        return {};
      auto node = std::make_shared<DependentValue>();
      node->loc = stmt->loc;
      node->op = stmt->var->constant ? "let_constexpr" : "let";
      node->field_name = stmt->var->name;
      node->cast_kind = stmt->var->type->plain->k;
      node->left = std::move(init);
      node->right = std::move(rest);
      return node;
    }
    size_t rem = f.body->children.size() - idx;
    if (rem == 1)
      return extract_stmt(extract_stmt, stmt, depth);
    if (rem == 2) {
      Expr second = f.body->children[idx + 1];
      if (stmt && stmt->kind == N::If && stmt->children.size() == 3 &&
          !stmt->arg(2)) {
        auto cond = extract_field_expr(
            ctx, scope, stmt->arg(0), owner ? f.self : nullptr,
            owner ? *owner : empty_record, fields ? *fields : empty_fields, 0,
            &cur_params);
        auto yes = extract_stmt(extract_stmt, stmt->arg(1), depth + 1);
        auto no = extract_stmt(extract_stmt, second, depth + 1);
        if (!cond || !yes || !no)
          return {};
        auto node = std::make_shared<DependentValue>();
        node->loc = stmt->loc;
        node->op = "if";
        node->left = std::move(cond);
        node->right = std::move(yes);
        node->third = std::move(no);
        return node;
      }
    }
    return {};
  };
  return extract_seq(extract_seq, 0, 0);
}

Expr ModuleDeclarations::reconstruct_field_init(
    Context &ctx, Parser &parser, const ModuleScope &scope, Ty target,
    const ValuePattern &pattern, Variable *self, Record &owner, const Loc &loc,
    unsigned depth, const vector<TemplateArgument> *bindings) {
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
                                             pattern->elements[i].value, self,
                                             owner, loc, depth + 1, bindings));
    }
    auto list = ctx.make(N::Init, pattern->loc, nullptr, std::move(items));
    try {
      return parser.initialize(target, list, true);
    } catch (const Error &e) {
      fail(loc, string(e.what()) + " in module interface", "E.module.image");
    }
  }
  auto expr = rebind_record_enums(pattern, ctx, scope, loc);
  auto formed = expr->substitute(
      {ctx, Template{}, Scope{}, self, &owner, nullptr, nullptr, bindings});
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
                                       const Record &r, bool allow_primary) {
  auto prefix = scope.prefix + "::";
  string enclosing_record;
  Access record_access = Access::Public;
  if (r.enclosing) {
    if (r.enclosing_function || r.lambda || r.anonymous_union ||
        r.anonymous_struct || r.primary_template || r.type->unit_local ||
        !r.enclosing->name.starts_with(prefix) ||
        r.name != r.enclosing->name + "::" + unqualified(r.name) ||
        !ctx.type_access.contains(r.name))
      unsupported(r.loc, "a local or unsupported nested class");
    enclosing_record = r.enclosing->name.substr(prefix.size());
    record_access = ctx.type_access.at(r.name).second;
  }
  if (r.enclosing_function || r.lambda || r.anonymous_union ||
      r.anonymous_struct || (r.primary_template && !allow_primary) ||
      !r.friend_templates.empty() || r.has_constructor_template)
    unsupported(r.loc, "a non-aggregate class or member declaration");
  for (auto *b : r.bases) {
    if (!b->type->object() || b->type->unit_local ||
        !b->type->record->complete || b->type->record->is_union)
      unsupported(b->loc, "an unsupported base class");
  }
  Aggregate result{r.loc,
                   r.declared_alignment.requested,
                   ctx.modules->exported_names.contains(r.name),
                   r.complete,
                   r.is_class,
                   r.is_union,
                   r.is_final,
                   r.packing,
                   r.end_packing};
  result.intrin_type = r.intrin_type;
  result.novtable = r.novtable;
  if (auto id = ctx.type_uuids.find(r.type); id != ctx.type_uuids.end())
    result.uuid = id->second;
  result.enclosing_record = std::move(enclosing_record);
  result.access = record_access;
  for (auto &[id, entries] : r.imports) {
    for (auto &imp : entries) {
      if (!imp.declaring || imp.declaring->type->unit_local)
        unsupported(r.loc, "an unsupported member using-declaration");
      auto rel = string(ModuleVisibility::relative(imp.declaring->name));
      auto it = ctx.names.find(scope.prefix + "::" + rel);
      if (it == ctx.names.end() || it->second != imp.declaring->type->plain)
        unsupported(r.loc, "an unbound member using-declaration");
      result.member_usings.push_back({id, std::move(rel), imp.access});
    }
  }
  std::ranges::sort(result.member_usings, [](const auto &a, const auto &b) {
    return std::tuple(a.name, a.declaring, int(a.access)) <
           std::tuple(b.name, b.declaring, int(b.access));
  });
  for (auto *edge : r.inherited_bases) {
    if (!edge || std::ranges::find(r.bases, edge) == r.bases.end())
      unsupported(r.loc, "an unsupported inherited constructor base");
    result.inherited_bases.push_back(
        string(ModuleVisibility::relative(edge->type->plain->name)));
  }
  for (auto *b : r.bases)
    result.bases.push_back({Type::capture(ctx, scope, b->type, b->loc), b->loc,
                            b->access, b->is_virtual_base});
  FileSet earlier;
  auto add = [&](Variable *v) {
    if (v->is_base)
      return;
    if (v->anonymous_struct)
      unsupported(v->loc, "an anonymous struct");
    if (v->anonymous_union) {
      if (r.is_union || v->indeterminate || v->storage != Storage::Field ||
          v->has_initializer() || !v->type || !v->type->object() ||
          !v->type->record->anonymous_union || !v->type->record->is_union ||
          !v->type->record->complete)
        unsupported(v->loc, "an unsupported field");
      Field field{v->name, v->loc, {}, v->alignment, -1, false, false};
      field.access = v->access;
      field.packing = v->packing;
      field.is_anonymous_union = true;
      auto &u = *v->type->record;
      if (!u.name.starts_with(prefix))
        unsupported(v->loc, "an unsupported anonymous union name");
      field.union_name = u.name.substr(prefix.size());
      size_t u_inits = 0;
      for (auto *mv : u.fields) {
        if (mv->injects_members() || mv->indeterminate ||
            mv->storage != Storage::Field || mv->name.empty())
          unsupported(mv->loc, "an unsupported field");
        Field mf{mv->name,
                 mv->loc,
                 Type::capture(ctx, scope, mv->type, mv->loc),
                 mv->alignment,
                 mv->bit_width,
                 mv->mutable_field,
                 mv->no_unique_address};
        mf.access = mv->access;
        mf.packing = mv->packing;
        mf.explicitly_aligned = mv->declared_alignment.requested > 0;
        if (mv->has_initializer()) {
          if (++u_inits > 1 || !mv->init || mv->pending_default ||
              mv->type->ref() || mv->type->is_volatile ||
              mv->type->incomplete() ||
              uses_self(mv->init, mv->initializer_self))
            unsupported(mv->loc, "a non-constant member initializer");
          if (mv->type->scalar() || mv->is_bit_field()) {
            auto c = try_constant(ctx, mv->init);
            if (!c || !c->address.empty() || mv->type->size() > 8)
              unsupported(mv->loc, "a non-constant member initializer");
            auto bytes = encode_bits(c->bits, mv->type->size());
            if (!mv->is_bit_field() && !Object::valid_value(mv->type, bytes))
              unsupported(mv->loc, "a non-constant member initializer");
            mf.has_initializer = true;
            mf.initializer = std::move(bytes);
          } else {
            if (size_t(mv->type->size()) > Object::max_bytes ||
                !no_bit_fields(mv->type))
              unsupported(mv->loc, "a non-constant member initializer");
            Variable temp{mv->name, ctx.types.qualify(mv->type, true), mv->loc,
                          Storage::Global};
            temp.constant = true;
            temp.inline_storage = true;
            temp.init = mv->init;
            bool ok = false;
            try {
              static_initialize(ctx, temp, false);
              ok = temp.image && temp.image->fixups.empty() &&
                   temp.image->active.empty() && temp.image->inactive.empty() &&
                   Object::valid_value(mv->type, temp.image->bytes);
            } catch (const Error &) {
              ok = false;
            }
            if (!ok)
              unsupported(mv->loc, "a non-constant member initializer");
            mf.has_initializer = true;
            mf.initializer = std::move(temp.image->bytes);
          }
        }
        field.union_fields.push_back(std::move(mf));
      }
      if (field.union_fields.empty())
        unsupported(v->loc, "an empty anonymous union");
      result.fields.push_back(std::move(field));
      return;
    }
    if (v->indeterminate || v->storage != Storage::Field)
      unsupported(v->loc, "an unsupported field");
    Field field{v->name,
                v->loc,
                Type::capture(ctx, scope, v->type, v->loc),
                v->alignment,
                v->bit_width,
                v->mutable_field,
                v->no_unique_address};
    field.access = v->access;
    field.packing = v->packing;
    field.explicitly_aligned = v->declared_alignment.requested > 0;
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
        if (!c || !c->address.empty() || v->type->size() > 8) {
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
  size_t data_count = 0;
  for (auto *v : r.fields)
    if (!v->is_base)
      ++data_count;
  vector<std::pair<size_t, string>> ordered_types;
  for (auto &[full, decl_at] : r.declared_types)
    ordered_types.emplace_back(decl_at, full);
  std::ranges::sort(ordered_types);
  size_t nested_type_count = 0;
  for (auto &[decl_at, full] : ordered_types) {
    (void)decl_at;
    auto found = ctx.names.find(full);
    auto ait = ctx.type_access.find(full);
    if (found == ctx.names.end() || ait == ctx.type_access.end() ||
        ait->second.first != &r || !found->second)
      unsupported(r.loc, "an unsupported nested type");
    if (found->second->name == full) {
      bool ok_record = found->second->object() &&
                       found->second->record->enclosing == &r &&
                       !found->second->unit_local;
      bool ok_enum = found->second->k == K::Enum && !found->second->unit_local;
      if (!ok_record && !ok_enum)
        unsupported(r.loc, "an unsupported nested type");
      ++nested_type_count;
      continue;
    }
    Loc loc = r.loc;
    if (ctx.reflections) {
      if (auto sit = ctx.reflections->locations.find(full);
          sit != ctx.reflections->locations.end())
        loc = sit->second;
    } else if (auto dit = ctx.declarations.types.find(full);
               dit != ctx.declarations.types.end()) {
      loc = dit->second.site;
    }
    result.nested_aliases.push_back(
        {unqualified(full), loc, Type::capture(ctx, scope, found->second, loc),
         ait->second.second, ctx.declarations.using_names.contains(full)});
  }
  vector<Variable *> ordered_statics;
  for (auto &[id, v] : ctx.globals)
    if (v->owner == &r && v->storage == Storage::Global && v->name == id)
      ordered_statics.push_back(v);
  std::ranges::sort(ordered_statics, {}, &Variable::declared_at);
  for (auto &ue : r.using_enums) {
    if (!ue.type || ue.type->k != K::Enum || ue.type->unit_local ||
        !ue.type->name.starts_with(prefix) ||
        !ctx.names.contains(ue.type->name))
      unsupported(ue.loc, "an unsupported class-scope using enum");
    result.using_enums.push_back(
        {ue.type->name.substr(prefix.size()), ue.loc, ue.access});
  }
  for (auto *v : ordered_statics) {
    if (v->binding || v->block_static || v->anonymous_union ||
        v->indeterminate || v->no_unique_address || v->type->k == K::RRef ||
        v->symbol != v->object_symbol(ctx) ||
        v->name != r.name + "::" + unqualified(v->name))
      unsupported(v->loc, "static member '" + unqualified(v->name) + "'");
    auto value = Object::representation(*v);
    if (value.empty() && !v->external && v->folded && v->type->scalar() &&
        const_object(v->type) &&
        (v->type->integral() || v->type->k == K::Enum) &&
        v->type->size() <= 8) {
      value = encode_bits(v->folded->bits, v->type->size());
    }
    if ((v->constant || v->inline_storage ||
         (v->type->ref() && !v->external)) &&
        value.empty())
      unsupported(v->loc, "the initializer of static member '" +
                              unqualified(v->name) + "'");
    vector<Object::Address> addresses;
    if (!value.empty() && v->image && !v->image->fixups.empty())
      addresses =
          Object::capture_fixups(ctx, scope, v->type, *v->image, v->loc);
    result.static_fields.push_back(
        {unqualified(v->name), v->loc,
         Type::capture(ctx, scope, v->type, v->loc), v->access,
         v->declared_alignment.requested, !v->external, v->constant,
         v->inline_storage, v->thread_storage, std::move(value),
         std::move(addresses), ctx.dll_imports.contains(v->symbol)});
  }
  size_t synth_eq_count = 0;
  for (auto *m : r.methods)
    if (is_synthesized_eq(m, r.methods))
      ++synth_eq_count;
  if (r.declaration_count !=
      data_count + r.padding.size() + (r.methods.size() - synth_eq_count) +
          result.static_fields.size() + result.nested_aliases.size() +
          nested_type_count)
    unsupported(r.loc, "a non-aggregate class or member declaration");
  FileSet all_fields;
  if (!r.is_union)
    for (auto *v : r.fields)
      if (!v->is_base && !v->anonymous_union && !v->name.empty())
        all_fields.insert(v->name);
  for (auto *m : r.methods) {
    if (is_synthesized_eq(m, r.methods))
      continue;
    if (m->function_template || m->contracts || m->coroutine || m->conversion ||
        m->name.ends_with("::operator"))
      unsupported(m->loc, "an unsupported member");
    if (m->immediate && (m->ctor || m->dtor || m->is_virtual || m->pure ||
                         m->defaulted || m->is_deleted))
      unsupported(m->loc, "an unsupported consteval member");
    // Strong special members are supplied by the provider's object.
    // An inline definition would have to be replayable in the importer.
    if ((m->ctor || m->dtor) && !m->defaulted && !m->is_deleted &&
        !(m->ctor && m->constant) && (m->constant || m->weak || m->inline_decl))
      unsupported(m->loc, "an inline constructor or destructor");
    if (m->defaulted_late)
      unsupported(m->loc, "an out-of-line defaulted special member");
    bool defaulted_spaceship_member = !m->ctor && !m->dtor && m->defaulted &&
                                      !m->is_deleted &&
                                      m->name.ends_with("::operator<=>");
    string ord;
    if (defaulted_spaceship_member) {
      ord = ordering_name(m->result);
      if (ord.empty())
        unsupported(m->loc, "an unsupported defaulted operator<=>");
    }
    Method entry;
    auto unqual = unqualified(m->name);
    if (m->ctor) {
      entry.name = string(
          unqualified(r.primary_template ? r.primary_template->name : r.name));
    } else if (m->dtor) {
      entry.name =
          "~" + string(unqualified(r.primary_template ? r.primary_template->name
                                                      : r.name));
    } else if (unqual.starts_with("operator ") &&
               !is_storage_operator(unqual) && unqual != "operator co_await") {
      entry.is_conversion = true;
      entry.name = "operator";
    } else {
      entry.name = unqual;
    }
    entry.location = m->loc;
    entry.access = m->access;
    if (defaulted_spaceship_member) {
      entry.result = Type{"void"};
      entry.ordering = std::move(ord);
    } else {
      entry.result = Type::capture(ctx, scope, m->result, m->loc);
    }
    entry.is_ctor = m->ctor;
    entry.is_dtor = m->dtor;
    entry.is_static = m->is_static;
    entry.is_const = m->is_const;
    entry.is_volatile = m->is_volatile;
    entry.is_constexpr = m->constant;
    entry.is_consteval = m->immediate;
    entry.is_defaulted = m->defaulted;
    entry.is_explicit = m->explicit_ctor;
    entry.is_virtual = m->is_virtual;
    entry.is_override = m->is_override;
    entry.is_final = m->is_final;
    entry.is_pure = m->pure;
    entry.is_deleted = m->is_deleted;
    entry.deletion_message = m->deletion_message;
    entry.variadic = m->variadic;
    entry.vector_call = m->vector_call;
    entry.no_throw = m->no_throw;
    entry.explicit_noexcept = m->explicit_noexcept;
    entry.no_return = m->no_return;
    entry.dll_import = ctx.dll_imports.contains(m->symbol);
    entry.ref_qualifier = m->ref_qualifier;
    for (auto *param : m->params) {
      if (param->indeterminate)
        unsupported(param->loc, "attributed parameters");
      Parameter item{param->name, param->loc,
                     Type::capture(ctx, scope, param->type, param->loc)};
      item.is_object_param = param->object_parameter;
      if (param->has_initializer()) {
        if (!capture_default(ctx, scope, *param, item.default_bytes,
                             item.default_expr))
          unsupported(param->loc, "default arguments");
        item.has_default = true;
      }
      entry.parameters.push_back(std::move(item));
    }
    if (m->ctor && m->constant && !m->defaulted && !m->is_deleted) {
      if (!m->body || m->body->kind != N::Block)
        unsupported(m->loc, "an unsupported constexpr constructor");
      for (auto stmt : m->body->children) {
        if (stmt->kind == N::SetDynamic)
          continue;
        if (stmt->kind != N::Decl || !stmt->var || stmt->var->owner != &r ||
            stmt->children.size() != 1)
          unsupported(m->loc, "a constructor body statement");
        Expr val = stmt->arg();
        if (stmt->var->is_base && val->type->plain == stmt->var->type->plain &&
            (val->kind == N::Construct ||
             (val->kind == N::Init &&
              (val->text == "default" || val->text == "value") &&
              val->children.empty()))) {
          // Base constructor call or value init captured as init node.
          vector<DependentValue::InitClause> args;
          for (auto child : val->children) {
            auto ex = extract_field_expr(ctx, scope, child, m->self, r, earlier,
                                         0, &m->params);
            if (!ex)
              unsupported(m->loc, "an unsupported base initializer");
            args.push_back({std::move(ex)});
          }
          auto node = std::make_shared<DependentValue>();
          node->loc = val->loc;
          node->is_init = true;
          node->elements = std::move(args);
          entry.initializers.push_back(
              {string(ModuleVisibility::relative(stmt->var->type->plain->name)),
               true, std::move(node)});
        } else {
          auto expr_self = (stmt->var->init && val == stmt->var->init &&
                            stmt->var->initializer_self)
                               ? stmt->var->initializer_self
                               : m->self;
          auto ex = extract_field_expr(ctx, scope, val, expr_self, r, earlier,
                                       0, &m->params);
          if (!ex)
            unsupported(m->loc, "an unsupported member initializer");
          entry.initializers.push_back({stmt->var->is_base
                                            ? string(ModuleVisibility::relative(
                                                  stmt->var->type->plain->name))
                                            : stmt->var->name,
                                        stmt->var->is_base, std::move(ex)});
        }
      }
    } else if (!m->ctor && !m->dtor &&
               (m->constant || m->immediate || (m->weak && m->defined)) &&
               !m->pure && !m->is_deleted) {
      bool defaulted_eq = m->defaulted && m->name.ends_with("::operator==") &&
                          m->result->k == K::Bool;
      bool defaulted_spaceship = m->defaulted &&
                                 m->name.ends_with("::operator<=>") &&
                                 !ordering_name(m->result).empty();
      bool defaulted_assign = m->defaulted && transfer_member(*m) &&
                              m->name.ends_with("::operator=");
      if (!defaulted_eq && !defaulted_spaceship && !defaulted_assign) {
        if (!m->defaulted && !m->is_virtual && !m->variadic &&
            (m->is_static || m->implicit_object()) &&
            (!r.is_union || m->is_static))
          entry.return_expr = capture_return_expr(
              ctx, scope, *m, &r, m->is_static ? nullptr : &all_fields);
        if (entry.return_expr) {
          entry.is_inline = true;
          entry.is_constexpr = m->constant;
          entry.is_consteval = m->immediate;
        } else {
          unsupported(m->loc, m->constant ? "a constexpr member function"
                                          : "an inline member function");
        }
      }
    }
    // Retain strong definitions even when their bodies live only in the
    // provider object. A later unit cannot define the same method again.
    entry.provided_definition = m->defined && !m->weak && !m->defaulted &&
                                !m->is_deleted && !entry.is_inline &&
                                !entry.is_constexpr && !entry.dll_import;
    result.methods.push_back(std::move(entry));
  }
  for (auto *fc : r.friend_classes) {
    if (!fc || fc->type->unit_local || !fc->name.starts_with(prefix) ||
        !ctx.names.contains(fc->name))
      unsupported(r.loc, "an unsupported friend class");
    result.friend_classes.push_back(fc->name.substr(prefix.size()));
  }
  std::ranges::sort(result.friend_classes);
  for (auto *ff : r.friend_functions) {
    bool defaulted_eq = ff && ff->defaulted && !ff->defaulted_late &&
                        unqualified(ff->name) == "operator==" &&
                        ff->result->k == K::Bool && ff->params.size() == 2 &&
                        ff->params[0]->type == ff->params[1]->type;
    bool defaulted_spaceship = ff && ff->defaulted && !ff->defaulted_late &&
                               unqualified(ff->name) == "operator<=>" &&
                               !ordering_name(ff->result).empty() &&
                               ff->params.size() == 2 &&
                               ff->params[0]->type == ff->params[1]->type;
    bool hidden_ok =
        !ff || ff->hidden_in.empty() ||
        ((defaulted_eq || defaulted_spaceship) &&
         std::ranges::find(ff->hidden_in, &r) != ff->hidden_in.end());
    if (!ff || ff->owner || ff->local || (ff->is_deleted && !ff->defaulted) ||
        !hidden_ok || !ff->name.starts_with(prefix))
      unsupported(r.loc, "an unsupported friend function");
    FriendFunction entry{
        ff->name.substr(prefix.size()), {}, ff->variadic, ff->vector_call};
    for (auto *p : ff->params)
      entry.parameters.push_back(
          Type::capture(ctx, scope, p->type->plain, ff->loc));
    result.friend_functions.push_back(std::move(entry));
  }
  std::ranges::sort(result.friend_functions, [](const auto &a, const auto &b) {
    return std::tuple(a.name, a.parameters.size(), a.variadic, a.vector_call) <
           std::tuple(b.name, b.parameters.size(), b.variadic, b.vector_call);
  });
  return result;
}

namespace {
bool alignment(int n) {
  return n > 0 && n <= 4096 && std::has_single_bit(unsigned(n));
}
[[noreturn]] void invalid(const Loc &loc, string message) {
  fail(loc, std::move(message) + " in module interface", "E.module.image");
}

template <class InitFn>
void build_defaulted_ctor(Context &ctx, InitFn &&default_init, Record &r,
                          Function &f) {
  Args stmts;
  bool set_dynamic = r.polymorphic();
  for (auto *field : r.fields) {
    if (r.abstract && field->is_virtual_base)
      continue;
    if (set_dynamic && !field->is_base) {
      stmts.push_back(ctx.make(N::SetDynamic, f.loc));
      set_dynamic = false;
    }
    Expr value = field->init;
    if (r.is_union && !value)
      continue;
    if (!value && field->anonymous_union &&
        std::ranges::none_of(field->type->record->fields,
                             [](auto part) { return part->has_initializer(); }))
      continue;
    if (!value && field->type->aggregate()) {
      try {
        value = default_init(field->type, field->loc);
      } catch (const Error &e) {
        invalid(f.loc, e.what());
      }
    }
    if (value) {
      auto n = ctx.make(N::Decl, value->loc, nullptr, {value});
      n->var = field;
      stmts.push_back(n);
    }
  }
  if (set_dynamic)
    stmts.push_back(ctx.make(N::SetDynamic, f.loc));
  f.body = ctx.make(N::Block, f.loc, nullptr, std::move(stmts));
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
    auto completes = scope.partition_forwards.contains(id);
    if (ctx.namespaces.contains(id) || ctx.names.contains(id) != completes)
      invalid(entry.location, "conflicting class declaration");
    if (entry.alignment != -1 && entry.alignment != 0 &&
        !alignment(entry.alignment))
      invalid(entry.location, "invalid class alignment");
    // A forward declaration can already be named by parameters and fields
    // in the partition. Complete that record without replacing its type.
    auto &r = completes ? *ctx.names.at(id)->record
                        : ctx.new_record(id, entry.location);
    if (completes) {
      if (!entry.complete || r.complete || r.is_union != entry.is_union ||
          (r.declared_alignment.requested > 0 &&
           entry.alignment != r.declared_alignment.requested))
        invalid(entry.location, "incompatible definition of a partition class");
      r.loc = entry.location;
    }
    if (!entry.uuid.empty() &&
        (!ctx.opt.target.windows_x64() || !ctx.opt.ms_extensions))
      invalid(entry.location, "class UUID requires Windows extensions");
    if (!entry.uuid.empty())
      ctx.type_uuids.emplace(r.type, entry.uuid);
    if (entry.intrin_type && !ctx.opt.target.windows_x64())
      invalid(entry.location, "intrin_type requires a Windows x64 target");
    r.intrin_type = entry.intrin_type;
    if (entry.novtable && (!ctx.opt.target.windows_x64() || entry.is_union))
      invalid(entry.location, "novtable requires a Windows class or struct");
    r.novtable = entry.novtable;
    r.is_class = entry.is_class;
    r.is_union = entry.is_union;
    r.is_final = entry.is_final;
    r.declared_alignment.requested = entry.alignment;
    ctx.names.emplace(id, r.type);
    ctx.declarations.bind(ctx.declarations.types, id, entry.location);
    if (entry.exported && entry.enclosing_record.empty())
      scope.publish_type(ctx, id, r.type);
  }
  for (auto &[name, entry] : records) {
    if (entry.enclosing_record.empty())
      continue;
    auto id = path(name);
    if (scope_of(name) != entry.enclosing_record)
      invalid(entry.location, "mismatched enclosing record");
    auto eit = ctx.names.find(path(entry.enclosing_record));
    if (eit == ctx.names.end() || !eit->second->object())
      invalid(entry.location, "unknown enclosing record");
    auto *r = ctx.names.at(id)->record;
    auto *enclosing = eit->second->record;
    r->enclosing = enclosing;
    ctx.type_access[id] = {enclosing, entry.access};
    enclosing->declared_types.try_emplace(id, ++enclosing->declaration_count);
  }
  for (auto &[name, entry] : records) {
    if (entry.enclosing_record.empty())
      continue;
    auto *r = ctx.names.at(path(name))->record;
    size_t steps = 0;
    for (auto *cur = r->enclosing; cur; cur = cur->enclosing)
      if (cur == r || ++steps > max_layers)
        invalid(entry.location, "cyclic enclosing record");
  }
}

void ModuleDeclarations::restore_constructor(Context &ctx, Parser &parser,
                                             const ModuleScope &scope,
                                             const Method &m, Function &f) {
  auto &r = *f.owner;
  vector<TemplateArgument> param_bindings;
  param_bindings.reserve(f.params.size());
  for (auto *p : f.params)
    param_bindings.push_back({nullptr, ctx.use(p, f.loc)});
  Args stmts;
  bool set_dynamic = r.polymorphic();
  for (auto &init : m.initializers) {
    if (set_dynamic && !init.is_base) {
      stmts.push_back(ctx.make(N::SetDynamic, f.loc));
      set_dynamic = false;
    }
    Variable *target = nullptr;
    if (init.is_base) {
      auto bname = scope.prefix + "::" + init.target;
      for (auto *b : r.bases)
        if (b->type->plain->name == bname) {
          target = b;
          break;
        }
    } else {
      target = r.field(init.target);
    }
    if (!target)
      invalid(m.location, "unknown member in constructor initializer");
    Expr value = nullptr;
    if (init.expression->is_init) {
      if (init.is_base && target->type->object()) {
        if (init.expression->elements.empty()) {
          try {
            value =
                parser.default_initialize(target->type, init.expression->loc);
          } catch (const Error &e) {
            invalid(m.location, e.what());
          }
        } else {
          Args ctor_args;
          for (auto &el : init.expression->elements) {
            auto re =
                rebind_record_enums(el.value, ctx, scope, init.expression->loc);
            auto formed = re->substitute({ctx, Template{}, Scope{}, f.self, &r,
                                          nullptr, nullptr, &param_bindings});
            if (!formed)
              invalid(m.location, formed.error().what());
            ctor_args.push_back(*formed);
          }
          try {
            value =
                parser.construct(target->type, ctor_args, init.expression->loc);
          } catch (const Error &e) {
            invalid(m.location, e.what());
          }
        }
      } else {
        value = reconstruct_field_init(ctx, parser, scope, target->type,
                                       init.expression, f.self, r, m.location,
                                       0, &param_bindings);
      }
    } else {
      auto re = rebind_record_enums(init.expression, ctx, scope,
                                    init.expression->loc);
      auto formed = re->substitute({ctx, Template{}, Scope{}, f.self, &r,
                                    nullptr, nullptr, &param_bindings});
      if (!formed)
        invalid(m.location, formed.error().what());
      try {
        value = parser.initialize(target->type, *formed);
      } catch (const Error &e) {
        invalid(m.location, e.what());
      }
    }
    auto n = ctx.make(N::Decl, value->loc, nullptr, {value});
    n->var = target;
    stmts.push_back(n);
  }
  if (set_dynamic)
    stmts.push_back(ctx.make(N::SetDynamic, f.loc));
  f.body = ctx.make(N::Block, f.loc, nullptr, std::move(stmts));
}

void ModuleDeclarations::define_records(
    Context &ctx, ModuleScope &scope,
    const vector<Record *> &spec_records) const {
  if (records.empty() && specializations.empty())
    return;
  auto path = [&](const string &name) { return scope.prefix + "::" + name; };
  // A by-value edge requires a complete type. Use the ordinary layout and
  // special-member services. No byte offset comes from the interface.
  Parser parser(ctx, {});
  FileSet visiting;
  std::unordered_map<const Record *, size_t> spec_by_record;
  for (size_t i = 0; i < spec_records.size(); ++i)
    spec_by_record[spec_records[i]] = i;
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
          visit(visit, *ctx.names.at(path(nested->first))->record,
                nested->second, nested->first);
      }
    }
  };
  auto define = [&](auto &&visit, Record &r, const Aggregate &entry,
                    const string &visit_key) -> void {
    if (r.complete || !entry.complete)
      return;
    if (visiting.size() >= max_layers || !visiting.insert(visit_key).second)
      invalid(r.loc, "invalid by-value class dependency");
    r.packing = entry.packing;
    r.end_packing = entry.end_packing;
    if (ctx.opt.target.abi != Target::MSVC)
      r.align = std::max(r.align, entry.alignment);
    for (auto &base_entry : entry.bases) {
      prepare_value_types(visit, prepare_value_types, base_entry.type, false);
      auto btype = base_entry.type.intern(ctx, scope, base_entry.location);
      if (!btype->object() || btype->record->is_union ||
          btype->record->is_final)
        invalid(base_entry.location, "invalid base class");
      if (!btype->record->complete) {
        try {
          parser.complete_class(btype, base_entry.location);
        } catch (const Error &e) {
          invalid(base_entry.location, e.what());
        }
      }
      auto base = ctx.variable(unqualified(btype->name), btype,
                               base_entry.location, Storage::Field);
      base->is_base = true;
      base->owner = &r;
      base->access = base_entry.access;
      base->is_virtual_base = base_entry.is_virtual;
      align_base(r, *base);
      for (auto *prev : r.bases)
        if (prev->type->plain == btype->plain)
          invalid(base_entry.location, "duplicate direct base class");
      r.bases.push_back(base);
      if (!base_entry.is_virtual) {
        base->offset = int(align_up(r.size, base->alignment));
        r.size = base->offset + btype->record->base_size();
        r.fields.push_back(base);
      }
    }
    auto include_vbase = [&](Variable *edge) {
      auto vtype = edge->type;
      if (r.virtual_base(vtype->record))
        return;
      for (auto *direct : r.bases)
        if (direct->is_virtual_base && direct->type == vtype) {
          r.virtual_bases.push_back(direct);
          return;
        }
      auto vbase = ctx.variable(edge->name, vtype, edge->loc, Storage::Field);
      vbase->owner = &r;
      vbase->is_base = vbase->is_virtual_base = true;
      align_base(r, *vbase);
      r.virtual_bases.push_back(vbase);
    };
    for (auto *direct : r.bases) {
      for (auto *v : direct->type->record->virtual_bases)
        include_vbase(v);
      if (direct->is_virtual_base)
        include_vbase(direct);
    }
    r.fields.insert(r.fields.begin(), r.virtual_bases.begin(),
                    r.virtual_bases.end());
    size_t initialized = 0;
    for (auto &f : entry.fields) {
      auto &loc = f.location;
      if (f.is_anonymous_union) {
        if (r.is_union || f.name.empty() || f.union_name.empty() ||
            f.union_fields.empty() || f.has_initializer)
          invalid(loc, "invalid anonymous union member");
        string uname = scope.prefix + "::" + f.union_name;
        if (ctx.names.contains(uname))
          invalid(loc, "conflicting anonymous union name");
        auto &u = ctx.new_record(uname, loc);
        u.is_union = true;
        u.anonymous_union = true;
        u.enclosing = &r;
        FileSet unames;
        size_t u_inits = 0;
        for (auto &uf : f.union_fields) {
          if (uf.is_anonymous_union || uf.name.empty() ||
              !unames.insert(uf.name).second)
            invalid(uf.location, "invalid anonymous union field");
          prepare_value_types(visit, prepare_value_types, uf.type, false);
          auto utype = uf.type.intern(ctx, scope, uf.location);
          if (utype->incomplete() || utype->k == K::Void || utype->ref())
            invalid(uf.location, "invalid anonymous union field type");
          int unatural = field_alignment(utype, uf.packing);
          if (!alignment(uf.alignment) || uf.alignment < unatural)
            invalid(uf.location, "invalid field alignment");
          if (uf.width < -1 ||
              (uf.width >= 0 &&
               (!utype->integral() || uf.alignment != unatural ||
                uf.explicitly_aligned || uf.no_unique_address || !uf.width)))
            invalid(uf.location, "invalid bit-field");
          auto *mv = ctx.variable(uf.name, utype, uf.location, Storage::Field);
          mv->owner = &u;
          mv->access = uf.access;
          mv->declared_at = ++u.declaration_count;
          mv->packing = uf.packing;
          mv->alignment = uf.alignment;
          if (uf.explicitly_aligned || uf.alignment > unatural)
            mv->declared_alignment.requested = uf.alignment;
          mv->bit_width = uf.width;
          mv->mutable_field = uf.mutable_field;
          mv->no_unique_address = uf.no_unique_address;
          if (uf.has_initializer) {
            if (++u_inits > 1 || uf.expression || utype->is_volatile ||
                uf.initializer.size() > Object::max_bytes)
              invalid(uf.location, "invalid anonymous union initializer");
            if (mv->is_bit_field()) {
              if (!utype->integral() ||
                  uf.initializer.size() != size_t(utype->size()) ||
                  uf.initializer.size() > 8)
                invalid(uf.location,
                        "invalid anonymous union bit-field initializer");
              auto e = ctx.literal(uf.location, utype->plain,
                                   Object::scalar_bits(uf.initializer));
              e->integer_literal = utype->k != K::Bool;
              mv->init = e;
            } else {
              if (!Object::valid_value(utype, uf.initializer) ||
                  !no_bit_fields(utype))
                invalid(uf.location, "invalid anonymous union initializer");
              mv->init =
                  reconstruct_constant(ctx, utype, uf.initializer, uf.location);
            }
          }
          try {
            place_field(u, *mv, ctx.opt.target);
          } catch (const Error &e) {
            invalid(uf.location, e.what());
          }
          u.fields.push_back(mv);
        }
        u.size = int(align_up(std::max(1, u.size), u.align));
        u.complete = true;
        parser.complete_special_members(u);
        ctx.names.emplace(uname, u.type);
        ctx.type_access[uname] = {&r, f.access};
        r.declared_types.try_emplace(uname, ++r.declaration_count);
        auto *v = ctx.variable(f.name, u.type, loc, Storage::Field);
        v->owner = &r;
        v->access = f.access;
        v->anonymous_union = true;
        v->packing = f.packing;
        v->alignment = field_alignment(u.type, f.packing);
        v->declared_at = ++r.declaration_count;
        try {
          place_field(r, *v, ctx.opt.target);
        } catch (const Error &e) {
          invalid(loc, e.what());
        }
        r.fields.push_back(v);
        continue;
      }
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
          if (auto sit = spec_by_record.find(elem->record);
              sit != spec_by_record.end() &&
              !visiting.contains(elem->record->name)) {
            visit(visit, *elem->record, specializations[sit->second].body,
                  elem->record->name);
          } else {
            try {
              parser.complete_class(elem, loc);
            } catch (const Error &e) {
              invalid(loc, e.what());
            }
          }
        }
      }
      if (type->incomplete() || (r.is_union && type->ref()) ||
          (f.mutable_field && (type->ref() || type->is_const)))
        invalid(loc, "invalid field type");
      int natural = field_alignment(type, f.packing);
      if (!alignment(f.alignment) || f.alignment < natural)
        invalid(loc, "invalid field alignment");
      if (f.width < -1 || (f.width == -1 && f.name.empty()) ||
          (f.width >= 0 &&
           (!type->integral() || f.alignment != natural ||
            f.explicitly_aligned || f.no_unique_address ||
            (!f.width && !f.name.empty()) ||
            (f.name.empty() && (type->is_const || type->is_volatile)))))
        invalid(loc, "invalid bit-field");
      auto v = ctx.variable(f.name, type, loc, Storage::Field);
      v->owner = &r;
      v->access = f.access;
      v->declared_at = ++r.declaration_count;
      v->packing = f.packing;
      v->alignment = f.alignment;
      if (f.explicitly_aligned || f.alignment > natural)
        v->declared_alignment.requested = f.alignment;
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
        place_field(r, *v, ctx.opt.target);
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
    for (auto &m : entry.methods) {
      Function f;
      f.loc = m.location;
      f.owner = &r;
      f.access = m.access;
      f.result = m.result.intern(ctx, scope, m.location);
      if ((m.is_ctor || m.is_dtor) && f.result->k != K::Void)
        invalid(m.location, "invalid special member result");
      auto expected_owner = string(
          unqualified(r.primary_template ? r.primary_template->name : r.name));
      if (m.is_conversion) {
        f.name = r.name + "::operator " + f.result->name;
      } else if (m.is_ctor) {
        if (m.name != expected_owner)
          invalid(m.location, "mismatched constructor name");
        f.name = r.name + "::" + unqualified(r.name);
      } else if (m.is_dtor) {
        if (m.name != "~" + expected_owner)
          invalid(m.location, "mismatched destructor name");
        f.name = r.name + "::~" + unqualified(r.name);
      } else {
        f.name = r.name + "::" + m.name;
      }
      f.ctor = m.is_ctor;
      f.dtor = m.is_dtor;
      f.is_static = m.is_static;
      f.is_const = m.is_const;
      f.is_volatile = m.is_volatile;
      f.constant = m.is_constexpr;
      f.immediate = m.is_consteval;
      f.defaulted = m.is_defaulted;
      f.explicit_ctor = m.is_explicit;
      f.is_virtual = m.is_virtual;
      f.is_override = m.is_override;
      f.is_final = m.is_final;
      f.pure = m.is_pure;
      f.is_deleted = m.is_deleted;
      f.deletion_message = m.deletion_message;
      f.variadic = m.variadic;
      f.vector_call = m.vector_call;
      if (f.vector_call && (f.variadic || !ctx.opt.target.windows_x64()))
        invalid(m.location, "invalid member calling convention");
      f.no_throw = m.no_throw;
      f.explicit_noexcept = m.explicit_noexcept;
      f.no_return = m.no_return;
      f.ref_qualifier = m.ref_qualifier;
      bool defaulted_eq = !m.is_ctor && !m.is_dtor && m.is_defaulted &&
                          !m.is_deleted && m.name == "operator==";
      if (defaulted_eq && (!m.is_constexpr || m.is_static || m.is_virtual ||
                           m.is_pure || m.variadic || f.result->k != K::Bool))
        invalid(m.location, "invalid defaulted equality operator");
      bool defaulted_spaceship = !m.is_ctor && !m.is_dtor && m.is_defaulted &&
                                 !m.is_deleted && m.name == "operator<=>";
      if (defaulted_spaceship) {
        if (!m.is_constexpr || m.is_static || m.is_virtual || m.is_pure ||
            m.variadic || m.ordering.empty() ||
            (m.ordering != "strong_ordering" && m.ordering != "weak_ordering" &&
             m.ordering != "partial_ordering"))
          invalid(m.location, "invalid defaulted three-way comparison");
        auto ord_it = ctx.names.find("std::" + m.ordering);
        if (ord_it == ctx.names.end())
          fail(m.location, "defaulted three-way comparison needs <compare>",
               "E.compare.header");
        f.result = ord_it->second;
      }
      bool defaulted_assign =
          !m.is_ctor && !m.is_dtor && m.is_defaulted && m.name == "operator=";
      if (defaulted_assign && (m.is_static || m.is_virtual || m.is_pure ||
                               m.variadic || m.is_conversion))
        invalid(m.location, "invalid defaulted assignment operator");
      bool synthetic_dtor = m.is_dtor && m.is_defaulted && !m.is_deleted;
      bool synthetic_default_ctor =
          m.is_ctor && m.is_defaulted && !m.is_deleted && m.parameters.empty();
      if (m.is_deleted) {
        f.imported = true;
        f.weak = true;
        f.inline_decl = false;
        f.defined = true;
      } else if (defaulted_eq || defaulted_spaceship) {
        f.imported = false;
        f.weak = true;
        f.inline_decl = true;
        f.defined = true;
      } else if (m.return_expr) {
        if (m.is_ctor || m.is_dtor || m.is_defaulted || m.is_deleted ||
            m.is_virtual || m.is_pure || m.variadic ||
            !(m.is_constexpr || m.is_consteval || m.is_inline))
          invalid(m.location, "invalid inline member function");
        f.constant = m.is_constexpr;
        f.immediate = m.is_consteval;
        f.inline_decl = m.is_inline || f.constant;
        f.weak = true;
        f.defined = true;
        f.imported = false;
      } else {
        f.imported = !(m.is_ctor && m.is_constexpr && !m.is_defaulted) &&
                     !synthetic_dtor && !synthetic_default_ctor;
        f.weak = (m.is_ctor && m.is_constexpr && !m.is_defaulted) ||
                 synthetic_dtor || synthetic_default_ctor;
        f.inline_decl = f.weak;
        f.defined =
            m.provided_definition ||
            (!m.is_pure && (m.is_defaulted || (m.is_ctor && m.is_constexpr)));
      }
      for (size_t pi = 0; pi < m.parameters.size(); ++pi) {
        auto &p = m.parameters[pi];
        if (p.is_object_param &&
            (pi != 0 || m.is_static || m.is_ctor || m.is_dtor || m.is_virtual ||
             m.is_const || m.is_volatile || m.ref_qualifier != K::Void))
          invalid(p.location, "invalid explicit object parameter");
        auto ptype = p.type.intern(ctx, scope, p.location);
        if (ptype->k == K::Void || ptype->array())
          invalid(p.location, "invalid method parameter");
        auto *param =
            ctx.variable(p.name, ptype, p.location, Storage::Parameter);
        param->object_parameter = p.is_object_param;
        f.params.push_back(param);
      }
      if (is_storage_operator(m.name)) {
        // Read the parameter types before validating a storage operator.
        // Defaults are restored later, so check the size parameter here.
        if (m.name.starts_with("operator new") && !m.parameters.empty() &&
            m.parameters.front().has_default)
          invalid(m.location, "default allocation size");
        try {
          parser.check_storage_operator(f);
        } catch (const Error &e) {
          invalid(m.location, e.what());
        }
      }
      if (defaulted_assign) {
        if (!transfer_member(f) ||
            !f.non_object_parameters().front()->type->ref() ||
            !(f.result->k == K::Void ||
              (f.result->ref() && f.result->elem->plain == r.type)))
          invalid(m.location, "invalid defaulted assignment operator");
        if (!m.is_deleted) {
          f.imported = false;
          f.weak = true;
          f.inline_decl = true;
          f.defined = true;
        }
      } else if (m.is_ctor && m.is_defaulted && !m.is_deleted &&
                 transfer_member(f)) {
        f.imported = false;
        f.weak = true;
        f.inline_decl = true;
        f.defined = true;
      }
      if (f.implicit_object()) {
        f.self = ctx.variable(
            "this",
            ctx.types.ptr(ctx.types.qualify(r.type, f.is_const, f.is_volatile)),
            f.loc, Storage::Parameter);
      }
      f.symbol = ctx.mangle(f);
      if (m.dll_import)
        ctx.dll_linkage(f.symbol, DllStorage::Import, f.loc,
                        f.defined && !f.inline_decl, false);
      ctx.introduce_function(std::move(f));
    }
    try {
      r.layout_dispatch(ctx.opt.target);
    } catch (const Error &e) {
      invalid(r.loc, e.what());
    }
    finish_layout(r, ctx.opt.target);
    for (auto &ue : entry.using_enums) {
      auto it = ctx.names.find(scope.prefix + "::" + ue.enum_name);
      if (it == ctx.names.end() || it->second->k != K::Enum ||
          !ctx.enumerators.contains(it->second->plain))
        invalid(ue.location, "unknown enumeration in class-scope using enum");
      auto et = it->second->plain;
      for (auto *member : ctx.enumerators.at(et)) {
        auto [ins, added] =
            ctx.globals.emplace(r.name + "::" + member->name, member);
        if (!added && ins->second != member)
          invalid(ue.location, "conflicting class-scope using enum");
        if (added)
          ctx.declarations.member_enumerators.emplace(ins->first,
                                                      std::pair{&r, ue.access});
        if (ctx.opt.dialect.year >= 26)
          ctx.declarations.using_names.insert(r.name + "::" + member->name);
      }
      r.using_enums.push_back({et, ue.location, ue.access});
    }
    FileSet seen_inherited;
    for (auto &base_rel : entry.inherited_bases) {
      if (!seen_inherited.insert(base_rel).second)
        invalid(r.loc, "duplicate inherited constructor base");
      auto bname = scope.prefix + "::" + base_rel;
      auto it = std::ranges::find_if(
          r.bases, [&](auto *b) { return b->type->plain->name == bname; });
      if (it == r.bases.end())
        invalid(r.loc, "unknown inherited constructor base");
      r.inherited_bases.push_back(*it);
    }
    if (!r.inherited_bases.empty())
      ctx.inheriting[r.name + "::" + unqualified(r.name)] = &r;
    for (auto &mu : entry.member_usings) {
      auto it = ctx.names.find(scope.prefix + "::" + mu.declaring);
      if (it == ctx.names.end() || !it->second->object() ||
          !it->second->record->complete ||
          r.offset_to(it->second->record, false) < 0)
        invalid(r.loc, "invalid member using-declaration");
      auto *declaring = it->second->record;
      r.imports[mu.name].push_back({declaring, mu.access});
    }
    // Rebuild lookup from the declarations just as in a source class.
    // Implicit assignments have no serialized method row of their own.
    parser.merge_members(r);
    for (size_t mi = 0; mi < entry.methods.size(); ++mi) {
      auto &m = entry.methods[mi];
      auto *entry_fn = r.methods[mi];
      if (entry_fn->ctor && entry_fn->constant && !entry_fn->defaulted &&
          !entry_fn->is_deleted) {
        // Form calls and references to namespace-scope objects only once
        // all signatures and objects have been restored. A constructor
        // with self-contained initializers is usable during type completion.
        if (std::ranges::none_of(m.initializers, needs_module_entities,
                                 &MemberInit::expression))
          restore_constructor(ctx, parser, scope, m, *entry_fn);
      } else if (entry_fn->dtor && entry_fn->defaulted &&
                 !entry_fn->is_deleted && !entry_fn->body) {
        entry_fn->body = ctx.make(N::Block, entry_fn->loc, nullptr, {});
      } else if (entry_fn->ctor && entry_fn->defaulted &&
                 !entry_fn->is_deleted && entry_fn->params.empty()) {
        build_defaulted_ctor(
            ctx,
            [&](Ty type, const Loc &loc) {
              return parser.default_initialize(type, loc);
            },
            r, *entry_fn);
      } else if (entry_fn->defaulted && !entry_fn->is_deleted &&
                 transfer_member(*entry_fn)) {
        entry_fn->body = ctx.make(N::Block, entry_fn->loc, nullptr, {});
      } else if (!entry_fn->ctor && !entry_fn->dtor && entry_fn->defaulted &&
                 !entry_fn->is_deleted &&
                 (entry_fn->name == r.name + "::operator==" ||
                  entry_fn->name == r.name + "::operator<=>")) {
        auto expected_params = entry_fn->implicit_object() ? 1u : 2u;
        if (entry_fn->params.size() != expected_params ||
            (entry_fn->implicit_object() &&
             (!entry_fn->is_const || entry_fn->is_volatile ||
              entry_fn->ref_qualifier == K::RRef)))
          invalid(m.location, "invalid defaulted equality operator");
        auto param = entry_fn->params.front()->type;
        auto ptype = param->ref() ? param->elem : param;
        if (!ptype->object() || ptype->record != &r ||
            (param->ref() && (param->k != K::Ref || !ptype->is_const)) ||
            (entry_fn->implicit_object() && !param->ref()) ||
            entry_fn->params.back()->type != param)
          invalid(m.location, "invalid defaulted equality operator");
        r.comparisons.push_back(entry_fn);
      }
    }
    if (!r.comparisons.empty()) {
      try {
        parser.define_comparisons(r);
      } catch (const Error &e) {
        invalid(r.loc, e.what());
      }
    }
    observe_layout(ctx, r, "module");
    parser.complete_special_members(r);
    if (r.virtual_destructor) {
      parser.owner = &r;
      parser.select_virtual_deallocation(r);
      parser.owner = nullptr;
    }
    for (auto method : r.methods) {
      if (!method->defaulted || !transfer_member(*method))
        continue;
      auto plan = declared_transfer(*method);
      method->is_deleted = plan.deleted;
      if (!method->explicit_noexcept)
        method->no_throw = plan.no_throw;
      if (plan.deleted)
        method->body = nullptr;
    }
    visiting.erase(visit_key);
  };
  for (auto &[name, entry] : records)
    define(define, *ctx.names.at(path(name))->record, entry, name);
  for (size_t i = 0; i < specializations.size(); ++i)
    define(define, *spec_records[i], specializations[i].body,
           spec_records[i]->name);
}

void ModuleDeclarations::restore_nested_aliases(
    Context &ctx, const ModuleScope &scope,
    const vector<Record *> &spec_records) const {
  auto restore_one = [&](Record &r, const Aggregate &entry) {
    for (auto &a : entry.nested_aliases) {
      auto id = r.name + "::" + a.name;
      auto target = a.target.intern(ctx, scope, a.location);
      if (a.target.specialization && a.target.complete &&
          a.target.layers.empty() && target->object() &&
          !target->record->complete) {
        try {
          Parser(ctx, {}).complete_class(target, a.location);
        } catch (const Error &e) {
          invalid(a.location, e.what());
        }
      }
      if (ctx.namespaces.contains(id) || ctx.overloads.contains(id) ||
          !ctx.names.emplace(id, target).second)
        invalid(a.location, "conflicting nested alias");
      ctx.type_access[id] = {&r, a.access};
      r.declared_types.try_emplace(id, ++r.declaration_count);
      ctx.declarations.bind(ctx.declarations.types, id, a.location);
      if (a.from_using)
        ctx.declarations.using_names.insert(id);
      else if (ctx.opt.dialect.year >= 26)
        reflections(ctx).locations.try_emplace(id, a.location);
    }
  };
  for (auto &[name, entry] : records)
    if (!entry.nested_aliases.empty())
      restore_one(*ctx.names.at(scope.prefix + "::" + name)->record, entry);
  for (size_t i = 0; i < specializations.size(); ++i)
    if (!specializations[i].body.nested_aliases.empty())
      restore_one(*spec_records[i], specializations[i].body);
}

void ModuleDeclarations::restore_friends(
    Context &ctx, const ModuleScope &scope,
    const vector<Record *> &spec_records) const {
  auto restore_one = [&](Record &r, const Aggregate &entry) {
    for (auto &fc_name : entry.friend_classes) {
      auto it = ctx.names.find(scope.prefix + "::" + fc_name);
      if (it == ctx.names.end() || !it->second->object())
        fail(entry.location, "unknown friend class in module interface",
             "E.module.image");
      r.friend_classes.insert(it->second->record);
    }
    for (auto &ff : entry.friend_functions) {
      auto ov = ctx.overloads.find(scope.prefix + "::" + ff.name);
      if (ov == ctx.overloads.end())
        fail(entry.location, "unknown friend function in module interface",
             "E.module.image");
      Types params;
      params.reserve(ff.parameters.size());
      for (auto &p : ff.parameters)
        params.push_back(p.intern(ctx, scope, entry.location)->plain);
      Function *matched = nullptr;
      for (auto *cand : ov->second) {
        if (cand->owner || cand->variadic != ff.variadic ||
            cand->vector_call != ff.vector_call ||
            cand->params.size() != params.size())
          continue;
        bool ok = true;
        for (size_t i = 0; i < params.size(); ++i)
          if (cand->params[i]->type->plain != params[i]) {
            ok = false;
            break;
          }
        if (ok) {
          if (matched)
            fail(entry.location,
                 "ambiguous friend function in module interface",
                 "E.module.image");
          matched = cand;
        }
      }
      if (!matched)
        fail(entry.location, "unmatched friend function in module interface",
             "E.module.image");
      r.friend_functions.insert(matched);
    }
  };
  for (auto &[name, entry] : records)
    if (!entry.friend_classes.empty() || !entry.friend_functions.empty())
      restore_one(*ctx.names.at(scope.prefix + "::" + name)->record, entry);
  for (size_t i = 0; i < specializations.size(); ++i)
    if (!specializations[i].body.friend_classes.empty() ||
        !specializations[i].body.friend_functions.empty())
      restore_one(*spec_records[i], specializations[i].body);
}

bool ModuleDeclarations::capture_default(Context &ctx, const ModuleScope &scope,
                                         const Variable &v, string &bytes,
                                         ValuePattern &expr_out) {
  if (!v.init || v.pending_default || v.type->is_volatile ||
      v.type->incomplete())
    return false;
  const Record empty_record{"", {}};
  const FileSet empty_fields;
  if (v.type->ref()) {
    Expr source = v.init;
    // A default argument materializes a fresh temporary at each call.
    if (source->kind == N::Construct && source->text == "temporary" &&
        source->children.size() == 1)
      source = source->arg();
    if (source->kind == N::Init && source->type &&
        source->type->plain != v.type->elem->plain)
      return false;
    expr_out = extract_field_expr(ctx, scope, source, nullptr, empty_record,
                                  empty_fields);
    return bool(expr_out);
  }
  if (v.type->scalar()) {
    auto c = try_constant(ctx, v.init);
    // An address constant carries a symbol separately from its bits.
    // Preserve the expression so the importer binds the same entity.
    if (c && c->address.empty() && v.type->size() <= 8) {
      auto encoded = encode_bits(c->bits, v.type->size());
      if (Object::valid_value(v.type, encoded)) {
        bytes = std::move(encoded);
        return true;
      }
    }
    auto ex = extract_field_expr(ctx, scope, v.init, nullptr, empty_record,
                                 empty_fields);
    if (!ex)
      return false;
    expr_out = std::move(ex);
    return true;
  }
  if (size_t(v.type->size()) <= Object::max_bytes && no_bit_fields(v.type)) {
    Variable temp{v.name, ctx.types.qualify(v.type, true), v.loc,
                  Storage::Global};
    temp.constant = true;
    temp.inline_storage = true;
    temp.init = v.init;
    bool ok = false;
    try {
      static_initialize(ctx, temp, false);
      ok = temp.image && temp.image->fixups.empty() &&
           temp.image->active.empty() && temp.image->inactive.empty() &&
           Object::valid_value(v.type, temp.image->bytes);
    } catch (const Error &) {
      ok = false;
    }
    if (ok) {
      bytes = std::move(temp.image->bytes);
      return true;
    }
  }
  if (v.type->array() || (v.type->object() && !v.type->record->is_union &&
                          v.type->record->aggregate())) {
    if (auto ex = extract_field_expr(ctx, scope, v.init, nullptr, empty_record,
                                     empty_fields)) {
      expr_out = std::move(ex);
      return true;
    }
  }
  return false;
}

Expr ModuleDeclarations::restore_default(Context &ctx, Parser &parser,
                                         const ModuleScope &scope, Ty target,
                                         const string &bytes,
                                         const ValuePattern &expr,
                                         const Loc &loc) {
  Record empty_record{scope.prefix + "::", loc};
  if (expr && expr->is_init && target->ref()) {
    auto value = reconstruct_field_init(ctx, parser, scope, target->elem, expr,
                                        nullptr, empty_record, loc);
    try {
      return parser.initialize(target, value);
    } catch (const Error &e) {
      fail(loc, string(e.what()) + " in module interface", "E.module.image");
    }
  }
  if (expr)
    return reconstruct_field_init(ctx, parser, scope, target, expr, nullptr,
                                  empty_record, loc);
  if (bytes.size() > Object::max_bytes || !Object::valid_value(target, bytes) ||
      !no_bit_fields(target))
    fail(loc, "invalid default argument in module interface", "E.module.image");
  return reconstruct_constant(ctx, target, bytes, loc);
}

void ModuleDeclarations::restore_record_initializers(
    Context &ctx, const ModuleScope &scope,
    const vector<Record *> &spec_records) const {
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
    if (pattern->is_member_call)
      fail(loc, "member call is not allowed in template member initializer",
           "E.module.image");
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
      self_fn(self_fn, el.value, loc);
    self_fn(self_fn, pattern->left, loc);
    self_fn(self_fn, pattern->right, loc);
    self_fn(self_fn, pattern->third, loc);
  };
  auto refresh_record = [&](Record &r, const Aggregate &entry) {
    bool updated = false;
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
    if (updated) {
      parser.complete_special_members(r);
      for (auto *m : r.methods)
        if (m->ctor && m->defaulted && !m->is_deleted && m->params.empty())
          build_defaulted_ctor(
              ctx,
              [&](Ty type, const Loc &loc) {
                return parser.default_initialize(type, loc);
              },
              r, *m);
    }
  };
  for (auto &[name, entry] : records)
    refresh_record(*ctx.names.at(scope.prefix + "::" + name)->record, entry);
  for (size_t i = 0; i < specializations.size(); ++i)
    refresh_record(*spec_records[i], specializations[i].body);
  for (auto &def : templates) {
    if (!def.record)
      continue;
    for (auto &f : def.record->fields)
      if (f.default_value)
        validate_pattern(validate_pattern, f.default_value, f.init_location);
  }
  for (auto &sig : functions) {
    // Restoring an inline body may instantiate another function of the
    // same name. Iterate a snapshot of the actual ordinary declarations.
    auto overloads =
        ModuleVisibility::local_functions(ctx, scope.prefix + "::" + sig.name);
    for (auto *f : overloads) {
      if (f->variadic != sig.variadic || f->vector_call != sig.vector_call ||
          f->params.size() != sig.parameters.size())
        continue;
      bool match = true;
      for (size_t i = 0; i < f->params.size(); ++i)
        if (f->params[i]->type != sig.parameters[i].type.intern(
                                      ctx, scope, sig.parameters[i].location)) {
          match = false;
          break;
        }
      if (!match)
        continue;
      for (size_t i = 0; i < sig.parameters.size(); ++i)
        if (sig.parameters[i].has_default)
          f->params[i]->init = restore_default(
              ctx, parser, scope, f->params[i]->type,
              sig.parameters[i].default_bytes, sig.parameters[i].default_expr,
              sig.parameters[i].location);
      if (sig.return_expr) {
        if (!f->result || f->result->ref() || f->result->is_volatile ||
            f->result->incomplete() ||
            !(f->result->scalar() ||
              (f->result->object() && !f->result->record->is_union &&
               f->result->record->aggregate())))
          fail(f->loc,
               "invalid return type for inline function in module interface",
               "E.module.image");
        vector<TemplateArgument> param_bindings;
        param_bindings.reserve(f->params.size());
        for (auto *p : f->params)
          param_bindings.push_back({nullptr, ctx.use(p, f->loc)});
        Record empty_record{scope.prefix + "::", f->loc};
        auto emit_ret = [&](auto &&self_fn, const ValuePattern &expr) -> Expr {
          if ((expr->op == "let" || expr->op == "let_constexpr") &&
              expr->left && expr->right && !expr->field_name.empty()) {
            Ty var_type = expr->cast_kind ? ctx.types[*expr->cast_kind]
                                          : ctx.types[K::Int];
            Expr init_expr = reconstruct_field_init(
                ctx, parser, scope, var_type, expr->left, nullptr, empty_record,
                expr->loc, 0, &param_bindings);
            if (!expr->cast_kind)
              var_type = init_expr->type->plain;
            bool is_ce = expr->op == "let_constexpr";
            if (is_ce)
              var_type = ctx.types.qualify(var_type, true, false);
            auto *lv = ctx.variable(expr->field_name, var_type, expr->loc,
                                    Storage::Local);
            lv->constant = is_ce;
            lv->init = init_expr;
            if (is_ce) {
              if (auto c = try_constant(ctx, init_expr, true);
                  c && c->address.empty())
                lv->folded = ctx.literal(expr->loc, var_type->plain, c->bits);
            }
            Expr decl = ctx.make(N::Decl, expr->loc, nullptr, {init_expr});
            decl->var = lv;
            param_bindings.push_back({nullptr, ctx.use(lv, expr->loc)});
            Expr rest = self_fn(self_fn, expr->right);
            param_bindings.pop_back();
            return ctx.make(N::Block, expr->loc, nullptr, {decl, rest});
          }
          if (expr->op == "if" && expr->left && expr->right && expr->third) {
            Expr cond = reconstruct_field_init(
                ctx, parser, scope, ctx.types[K::Bool], expr->left, nullptr,
                empty_record, expr->loc, 0, &param_bindings);
            Expr yes = self_fn(self_fn, expr->right);
            Expr no = self_fn(self_fn, expr->third);
            return ctx.make(N::If, expr->loc, nullptr,
                            {parser.boolean(cond), yes, no});
          }
          Expr val = reconstruct_field_init(ctx, parser, scope, f->result, expr,
                                            nullptr, empty_record, f->loc, 0,
                                            &param_bindings);
          return ctx.make(N::Return, expr->loc, nullptr, {val});
        };
        f->body = ctx.make(N::Block, f->loc, nullptr,
                           {emit_ret(emit_ret, sig.return_expr)});
      }
      break;
    }
  }
  auto restore_methods = [&](Record &r, const Aggregate &entry) {
    for (size_t mi = 0; mi < entry.methods.size(); ++mi) {
      auto &msig = entry.methods[mi];
      if (mi >= r.methods.size())
        invalid(msig.location, "mismatched method table");
      auto *m = r.methods[mi];
      if (m->params.size() != msig.parameters.size())
        invalid(msig.location, "mismatched method parameter count");
      if (m->ctor && m->constant && !m->defaulted && !m->is_deleted && !m->body)
        restore_constructor(ctx, parser, scope, msig, *m);
      for (size_t i = 0; i < msig.parameters.size(); ++i)
        if (msig.parameters[i].has_default)
          m->params[i]->init = restore_default(
              ctx, parser, scope, m->params[i]->type,
              msig.parameters[i].default_bytes, msig.parameters[i].default_expr,
              msig.parameters[i].location);
      if (msig.return_expr) {
        if (!m->result || m->result->ref() || m->result->is_volatile ||
            m->result->incomplete() ||
            !(m->result->scalar() ||
              (m->result->object() && !m->result->record->is_union &&
               m->result->record->aggregate())))
          fail(m->loc,
               "invalid return type for inline member function in module "
               "interface",
               "E.module.image");
        vector<TemplateArgument> param_bindings;
        param_bindings.reserve(m->params.size());
        for (auto *p : m->params)
          param_bindings.push_back({nullptr, ctx.use(p, m->loc)});
        auto emit_ret = [&](auto &&self_fn, const ValuePattern &expr) -> Expr {
          if ((expr->op == "let" || expr->op == "let_constexpr") &&
              expr->left && expr->right && !expr->field_name.empty()) {
            Ty var_type = expr->cast_kind ? ctx.types[*expr->cast_kind]
                                          : ctx.types[K::Int];
            Expr init_expr = reconstruct_field_init(
                ctx, parser, scope, var_type, expr->left, m->self, r, expr->loc,
                0, &param_bindings);
            if (!expr->cast_kind)
              var_type = init_expr->type->plain;
            bool is_ce = expr->op == "let_constexpr";
            if (is_ce)
              var_type = ctx.types.qualify(var_type, true, false);
            auto *lv = ctx.variable(expr->field_name, var_type, expr->loc,
                                    Storage::Local);
            lv->constant = is_ce;
            lv->init = init_expr;
            if (is_ce) {
              if (auto c = try_constant(ctx, init_expr, true);
                  c && c->address.empty())
                lv->folded = ctx.literal(expr->loc, var_type->plain, c->bits);
            }
            Expr decl = ctx.make(N::Decl, expr->loc, nullptr, {init_expr});
            decl->var = lv;
            param_bindings.push_back({nullptr, ctx.use(lv, expr->loc)});
            Expr rest = self_fn(self_fn, expr->right);
            param_bindings.pop_back();
            return ctx.make(N::Block, expr->loc, nullptr, {decl, rest});
          }
          if (expr->op == "if" && expr->left && expr->right && expr->third) {
            Expr cond = reconstruct_field_init(
                ctx, parser, scope, ctx.types[K::Bool], expr->left, m->self, r,
                expr->loc, 0, &param_bindings);
            Expr yes = self_fn(self_fn, expr->right);
            Expr no = self_fn(self_fn, expr->third);
            return ctx.make(N::If, expr->loc, nullptr,
                            {parser.boolean(cond), yes, no});
          }
          Expr val =
              reconstruct_field_init(ctx, parser, scope, m->result, expr,
                                     m->self, r, m->loc, 0, &param_bindings);
          return ctx.make(N::Return, expr->loc, nullptr, {val});
        };
        m->body = ctx.make(N::Block, m->loc, nullptr,
                           {emit_ret(emit_ret, msig.return_expr)});
      }
    }
  };
  for (auto &[name, entry] : records)
    restore_methods(*ctx.names.at(scope.prefix + "::" + name)->record, entry);
  for (size_t i = 0; i < specializations.size(); ++i)
    restore_methods(*spec_records[i], specializations[i].body);
}
} // namespace cf::front
