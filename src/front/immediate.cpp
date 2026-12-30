#include "front/immediate.hpp"
#include "front/reflection.hpp"
#include <algorithm>

namespace cf::front {
namespace {
[[noreturn]] void address_error(const Loc &loc) {
  fail(loc, "address of an immediate function escapes an immediate context",
       "E.immediate.address");
}

void check_address(const Context &ctx, string_view symbol, const Loc &loc) {
  if (symbol.empty())
    return;
  for (auto &f : ctx.functions)
    if (f.immediate && f.symbol == symbol)
      address_error(loc);
}

bool may_escalate(const Context &ctx, const Function *f) {
  if (!f || ctx.opt.dialect.year < 23)
    return false;
  return (f->owner && f->owner->lambda && f->name.ends_with("::operator()")) ||
         (f->defaulted_first() &&
          (ctx.opt.dialect.year >= 26 || f->ctor || f->dtor ||
           f->name.ends_with("::operator="))) ||
         (f->constant && f->instantiated && !f->dtor);
}

// [expr.const.imm] A default member initializer can make the aggregate
// itself an immediate invocation. Only the complete initialization has a
// destination object against which earlier members can be read.
bool escalating_initializers(Context &ctx, Expr e,
                             std::unordered_set<Expr> &visited) {
  if (ctx.opt.dialect.year < 23 || e->kind != N::Init || !e->type ||
      !e->type->object() || e->text == "initializer_list")
    return false;
  auto &fields = e->type->record->fields;
  for (size_t i = 0; i < e->children.size() && i < fields.size(); ++i) {
    auto field = e->var ? e->var : fields[i];
    auto child = e->arg(i);
    if (!child || child != field->init)
      continue;
    try {
      resolve_immediate(ctx, child);
      visited.insert(child);
    } catch (const Error &error) {
      if (error.code != "E.constexpr" && error.code != "E.immediate.address")
        throw;
      return true;
    }
  }
  return false;
}

// The backing data supplies an initial value. It never creates an
// additional object whose destructor must be run at program exit.
Expr publish(Context &ctx, Variable value) {
  const auto loc = value.loc;
  check_immediate_result(ctx, value);
  value.image->readonly = true;
  value.init = nullptr;
  auto result = ctx.use(&ctx.variables.emplace_back(std::move(value)), loc);
  result->lvalue = false;
  return result;
}

Expr evaluate(Context &ctx, Expr e) {
  auto type = e->type;
  const auto &loc = e->loc;
  bool glvalue = e->lvalue || e->xvalue;
  auto result = [&](Expr address) {
    if (!glvalue)
      return address;
    auto object = ctx.make(N::Deref, loc, type, {address}, "*");
    object->lvalue = e->lvalue;
    object->xvalue = e->xvalue;
    return object;
  };

  // Evaluate the identity of a glvalue without reading its referent.
  // A symbol and a byte offset cannot distinguish a member's one-past
  // pointer from its neighbor or preserve an active union alternative.
  auto source =
      glvalue ? ctx.make(N::Address, loc, ctx.types.ptr(type), {e}) : e;
  auto stored = source->type;
  if (stored->object() || stored->member_function() ||
      (stored->ptr() && stored->elem->k != K::Fn)) {
    // Only publish a backing image once evaluation succeeds. A failed
    // trial in a template may instead promote the enclosing function.
    Variable value{"<immediate>", stored, loc, Storage::Global};
    value.symbol = ".Lcf.immediate." + to_string(ctx.unique++);
    value.constant = value.is_static = true;
    value.init = source;
    static_initialize(ctx, value, true, ConstantPurpose::Value);
    if (stored->ptr() && value.image->fixups.empty()) {
      if (glvalue)
        fail(loc, "invalid constant reference", "E.constexpr");
      return ctx.literal(loc, stored, 0);
    }
    return result(publish(ctx, std::move(value)));
  }

  auto c = *try_constant(ctx, source, true);
  if (type->k == K::Void)
    return ctx.make(N::Cast, loc, type,
                    {ctx.literal(loc, ctx.types[K::Int], 0)});
  if (c.address.empty()) {
    if (glvalue)
      fail(loc, "invalid constant reference", "E.constexpr");
    return ctx.literal(loc, type, c.bits);
  }
  check_address(ctx, c.address, loc);
  auto address = ctx.make(N::ConstantAddress, loc, stored, {}, c.address);
  address->bits = uint64_t(c.offset);
  address->address_packing = c.packing;
  return result(address);
}
} // namespace

// [basic.types.general], [expr.const.imm] This applies to the declared
// signature, even when the function is deleted or its body is never used.
void check_immediate_signature(const Context &ctx, Function &f,
                               bool defaulted) {
  if (f.immediate || !ctx.reflections || !ctx.reflections->active ||
      (!consteval_only(f.result) && std::ranges::none_of(f.params, [](auto v) {
        return consteval_only(v->type);
      })))
    return;
  if (!defaulted && !may_escalate(ctx, &f))
    fail(f.loc, "a function of consteval-only type must be immediate",
         "E.reflect.function");
  f.immediate = f.constant = true;
}

// Forward declarations can mention an incomplete class that later
// acquires a consteval-only data member, including through another class.
void finish_immediate_signatures(Context &ctx) {
  if (ctx.reflections && ctx.reflections->active)
    for (auto &f : ctx.functions)
      check_immediate_signature(ctx, f);
}

void check_immediate_result(const Context &ctx, const Variable &value) {
  if (value.image)
    for (auto &fixup : value.image->fixups)
      check_address(ctx, fixup.symbol,
                    value.init ? value.init->loc : value.loc);
}

void resolve_immediate(Context &ctx, Expr root, Function *owner) {
  if (!root || (owner && owner->immediate))
    return;

  // Walk from the outside in. Parsing arguments left-to-right cannot tell
  // whether a function id or a nested call belongs to an immediate invocation
  // until overload resolution has selected the enclosing function.
  Args work{root};
  std::unordered_set<Expr> visited;
  while (!work.empty()) {
    auto e = work.back();
    work.pop_back();
    if (!e || !visited.insert(e).second)
      continue;
    if (e->kind == N::If && e->text == "consteval") {
      work.push_back(e->arg(e->bits ? 1 : 2));
      continue;
    }
    if (ctx.reflections && ctx.reflections->active) {
      // A constexpr declaration and the initializers of its hidden
      // bindings are already manifestly constant-evaluated.
      if (e->kind == N::Decl && e->var && e->var->constant &&
          consteval_only(e->var->type))
        continue;
      bool local = e->kind == N::Decl && e->var && !e->var->constant &&
                   e->var->storage == Storage::Local &&
                   consteval_only(e->var->type);
      if (local || (e->type && consteval_only(e->type))) {
        if (!may_escalate(ctx, owner))
          fail(e->loc, "consteval-only type outside an immediate context",
               "E.reflect.runtime");
        owner->constant = owner->immediate = true;
        return;
      }
    }
    if (e->kind == N::Decl && e->var) {
      if (e->var->storage == Storage::Global)
        continue;
      if (e->var->folded && (e->var->constant || e->var->type->integral()) &&
          !e->var->type->is_volatile) {
        e->var->init = e->var->folded;
        e->children = {e->var->init};
        continue;
      }
      auto v = e->var;
      if (v->constant && v->type->ref() && v->init &&
          v->init->kind == N::Construct && v->init->text == "temporary") {
        auto init = v->init->arg();
        if (!init->lvalue && !init->xvalue) {
          v->init->children[0] = evaluate(ctx, init);
          continue;
        }
      }
      if (v->constant && v->image && (v->type->ptr() || v->type->ref())) {
        v->init = evaluate(ctx, v->init);
        e->children = {v->init};
        continue;
      }
      if (v->constant && v->image &&
          (v->type->aggregate() || v->type->member_function())) {
        // A constexpr initializer may choose a different branch from
        // a runtime call. Copy its representation into each fresh local.
        Variable value{"<immediate>", v->type, v->loc, Storage::Global};
        value.symbol = ".Lcf.constant." + to_string(ctx.unique++);
        value.constant = value.is_static = true;
        value.image = std::move(*v->image);
        value.image->name = value.symbol;
        value.image->local = true;
        v->image.reset();
        v->init = publish(ctx, std::move(value));
        e->children = {v->init};
        continue;
      }
    }
    auto aggregate = escalating_initializers(ctx, e, visited);
    if (aggregate || (e->fn && e->fn->immediate)) {
      try {
        if (e->kind == N::Function || e->kind == N::MemberAddress)
          address_error(e->loc);
        if (aggregate || e->kind == N::Call || e->kind == N::Construct) {
          auto result = evaluate(ctx, e);
          *e = *result;
          continue;
        }
      } catch (const Error &error) {
        if (error.code != "E.constexpr" && error.code != "E.immediate.address")
          throw;
        if (!may_escalate(ctx, owner))
          fail(e->loc, error.what(), error.code);
        owner->constant = owner->immediate = true;
        return;
      }
    }
    work.insert(work.end(), e->children.rbegin(), e->children.rend());
  }
}
} // namespace cf::front
