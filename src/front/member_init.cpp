#include "front/dependent.hpp"
#include "front/diagnostic.hpp"
#include "front/lower.hpp"
#include "front/odr.hpp"
#include "front/parser.hpp"
#include "front/temporary.hpp"
#include <algorithm>

namespace cf::front {
// [class.base.init] The parser and the semantic template instantiator
// supply explicit initializers. Visit subobjects in declaration order in
// both cases, checking potential cleanup in the constructor's context.
Args Parser::member_prelude(Function *f, const Map<Expr> &init, Expr delegate,
                            const Loc &delegate_loc) {
  Args prelude;
  auto require_part = [&](Variable *field) {
    if (f->owner->is_union || field->anonymous_union)
      return;
    auto saved_base = initializing_base;
    initializing_base = field->is_base ? field->type->record : nullptr;
    require_destructor(field->type, f->loc);
    initializing_base = saved_base;
  };
  if (f->dtor) {
    // [class.dtor] Calls to base and member destructors belong to this
    // definition, including when nobody constructs a complete object.
    for (auto field : f->owner->fields)
      if (!f->owner->abstract || !field->is_virtual_base)
        require_part(field);
  }
  if (f->ctor) {
    if (delegate) {
      auto target = delegate->fn;
      while (target) {
        if (target == f)
          diagnostic(delegate_loc, "cyclic constructor delegation",
                     "E.class.delegate_cycle");
        auto body = target->body;
        if (!body || body->children.empty() || body->arg()->kind != N::Delegate)
          break;
        target = body->arg()->arg()->fn;
      }
      prelude.push_back(
          ctx.make(N::Delegate, delegate_loc, nullptr, {delegate}));
      require_destructor(f->owner->type, f->loc);
    } else {
      bool set_dynamic = f->owner->polymorphic();
      for (auto field : f->owner->fields) {
        if (f->owner->abstract && field->is_virtual_base)
          continue;
        // [class.base.init] Check potential cleanup in the constructor's
        // access context, omitting the synthetic anonymous union holder.
        require_part(field);
        if (set_dynamic && !field->is_base) {
          prelude.push_back(ctx.make(N::SetDynamic, f->loc));
          set_dynamic = false;
        }
        if (f->owner->is_union && !init.empty() && !init.contains(field->name))
          continue;
        auto value = init.contains(field->name) ? init.at(field->name)
                                                : member_default(field, f->loc);
        if (f->owner->is_union && !value)
          continue;
        // [class.base.init] If no variant is explicitly initialized and
        // none has a default member initializer, the anonymous union has
        // no active member. Its synthetic holder has no ctor to invoke.
        if (!value && field->anonymous_union &&
            std::ranges::none_of(field->type->record->fields, [](auto part) {
              return part->has_initializer();
            }))
          continue;
        if (!value && field->type->aggregate()) {
          auto saved_base = initializing_base;
          if (field->is_base)
            initializing_base = field->type->record;
          // A virtual base can be inherited through an intermediate
          // class. Its omitted initializer belongs to this constructor,
          // even when the first virtual edge is in another file.
          value = default_initialize(
              field->type, field->is_virtual_base ? f->loc : field->loc);
          initializing_base = saved_base;
        }
        if (!value && field->type->ref())
          diagnostic(f->loc, "uninitialized reference member");
        if (value) {
          check_member_binding(
              field, value, init.contains(field->name) ? value->loc : f->loc);
          auto n = ctx.make(N::Decl, value->loc, nullptr, {value});
          n->var = field;
          prelude.push_back(n);
        }
      }
      if (set_dynamic)
        prelude.push_back(ctx.make(N::SetDynamic, f->loc));
    }
  }
  return prelude;
}

// [class.mem.general], [temp.inst] Save a default member initializer
// or default argument without instantiating names in its operands.
// Balanced subexpressions such as lambda bodies can contain commas.
Tokens Parser::capture_initializer(const Loc &loc, bool parameter, bool equal) {
  auto start = pos - size_t(equal);
  if (is("{"))
    group("{", "}");
  else {
    int angles = 0;
    auto expression_start = pos;
    while (!done() && !is(";") && !is("}") && !is(")") &&
           (angles || !is(","))) {
      if (is("("))
        group("(", ")");
      else if (is("["))
        group("[", "]");
      else if (is("{"))
        group("{", "}");
      else {
        if (is("<") && pos > expression_start && tokens[pos - 1].id()) {
          // A relational expression need not have a closing angle.
          int depth = 1;
          for (size_t i = pos + 1; i < tokens.size() && !tokens[i].is(";");
               ++i) {
            if (tokens[i].is("<"))
              ++depth;
            else if (tokens[i].is(">"))
              --depth;
            else if (tokens[i].is(">>"))
              depth -= 2;
            if (depth <= 0) {
              ++angles;
              break;
            }
          }
        }
        if (is(">") && angles)
          --angles;
        if (is(">>"))
          angles = std::max(0, angles - 2);
        pop();
      }
    }
    if (pos == expression_start && parameter)
      diagnostic(loc, "expected default argument", "E.param.default");
    if (parameter) {
      // A direct id-expression in a default argument is potentially
      // evaluated, independently of template substitution. A leading
      // nested-name-specifier instead names a type or namespace, even
      // if a parameter hides that spelling for ordinary lookup. Leave
      // it and unevaluated operands to the full expression parser.
      size_t first = expression_start;
      while (first < pos && tokens[first].is("("))
        ++first;
      if (first < pos && tokens[first].id() &&
          (first + 1 == pos || !tokens[first + 1].is("::")) &&
          scopes.back().vars.contains(tokens[first].text))
        diagnostic(tokens[first].loc,
                   "parameter '" + tokens[first].text +
                       "' used in a default argument",
                   "E.param.default");
    }
    if (pos == expression_start)
      diagnostic(loc, "expected member initializer", "E.init.member");
  }
  return Tokens(tokens.begin() + start, tokens.begin() + pos);
}
void Parser::save_default(Variable *v, DelayedBody saved) {
  v->pending_default = true;
  ctx.default_initializers.emplace(v, std::move(saved));
}

void Parser::save_default(Variable *field, bool equal) {
  bool parameter = field->storage == Storage::Parameter;
  auto code = capture_initializer(field->loc, parameter, equal);
  auto record = owner ? owner : friend_class;
  if (record && !record->complete)
    class_defaults.push_back(field);
  save_default(field, DelayedBody{std::move(code),
                                  parameter ? scopes : vector<Scope>{}, ns,
                                  record, template_depth});
}

namespace {
// [basic.def.odr] Track potential results through the operations which
// can designate a subobject. Binding a reference requires the identity
// of an object even when its value is available at translation time.
enum class Use { Value, Identity, Discard };
Use parameter_use(Ty t) {
  return t->ref() || t->object() ? Use::Identity : Use::Value;
}
bool local_use(Context &ctx, Variable *v, Use use) {
  if (v->storage != Storage::Local || v->block_static)
    return false;
  auto type = v->type;
  if (type->ref()) {
    if (v->constant)
      return false;
    if (!v->init)
      return true;
    auto address =
        ctx.make(N::Address, v->loc, ctx.types.ptr(type->elem), {v->init});
    return !try_constant(ctx, address);
  }
  if (use == Use::Discard)
    return false;
  if (use == Use::Identity || type->is_volatile)
    return true;
  if (v->constant)
    return has_mutable(type);
  return !(type->is_const && (type->integral() || type->k == K::Enum) &&
           v->folded);
}
struct DefaultWalk {
  Context &ctx;
  std::unordered_set<const Record *> visited_lambdas;
  std::unordered_set<const Variable *> inner_locals;
  Use return_use = Use::Value;
  std::unordered_set<const Variable *> enclosing;
};
void check_default(DefaultWalk &walk, Expr e, Use use, bool allocation = false);
void check_lambda(DefaultWalk &walk, const Record *record) {
  if (!record || !record->lambda || !walk.visited_lambdas.insert(record).second)
    return;
  for (auto method : record->methods) {
    if (!method->body || method->ctor || method->dtor)
      continue;
    Vars added;
    for (auto p : method->params)
      if (walk.inner_locals.insert(p).second)
        added.push_back(p);
    if (method->self && walk.inner_locals.insert(method->self).second)
      added.push_back(method->self);
    auto prev_return = walk.return_use;
    walk.return_use = parameter_use(method->result);
    check_default(walk, method->body, Use::Discard);
    walk.return_use = prev_return;
    for (auto v : added)
      walk.inner_locals.erase(v);
  }
}
void check_default(DefaultWalk &walk, Expr e, Use use, bool allocation) {
  if (!e)
    return;
  auto &ctx = walk.ctx;
  if (use == Use::Discard && discarded_read(e))
    use = Use::Value;
  switch (e->kind) {
  case N::Name:
    if (walk.inner_locals.contains(e->var))
      return;
    if (!walk.enclosing.empty()) {
      if (walk.enclosing.contains(e->var) &&
          (e->var->storage == Storage::Parameter ||
           local_use(ctx, e->var, use)))
        fail(e->loc,
             "odr-use of '" + e->var->name +
                 "' from an enclosing function in a local class",
             "E.class.local-use");
    } else if (e->var->storage == Storage::Parameter)
      fail(e->loc,
           "parameter '" + e->var->name + "' used in a default argument",
           "E.param.default");
    else if (local_use(ctx, e->var, use))
      fail(e->loc,
           "local variable '" + e->var->name +
               "' odr-used in a default argument",
           "E.default.local");
    if (!e->children.empty())
      check_default(walk, e->arg(), Use::Discard);
    return;
  case N::Block:
    for (auto child : e->children)
      check_default(walk, child, Use::Discard);
    return;
  case N::Decl:
    if (e->var) {
      walk.inner_locals.insert(e->var);
      for (auto child : e->children)
        check_default(walk, child, parameter_use(e->var->type));
      return;
    }
    break;
  case N::Return:
    for (auto child : e->children)
      check_default(walk, child, walk.return_use);
    return;
  case N::If:
  case N::While:
    for (size_t i = 0; i < e->children.size(); ++i)
      check_default(walk, e->arg(i), i == 0 ? Use::Value : Use::Discard);
    return;
  case N::For:
    for (size_t i = 0; i < e->children.size(); ++i)
      check_default(walk, e->arg(i), i == 1 ? Use::Value : Use::Discard);
    return;
  case N::Address:
  case N::Update:
    return check_default(walk, e->arg(), Use::Identity);
  case N::Assign:
    check_default(walk, e->arg(), Use::Identity);
    return check_default(walk, e->arg(1), Use::Value);
  case N::Cast:
    if (e->type->k == K::Void)
      return check_default(walk, e->arg(), Use::Discard);
    if (e->lvalue || e->xvalue)
      return check_default(walk, e->arg(),
                           e->text == "base" ? use : Use::Identity);
    break;
  case N::Binary:
    if (e->text == ",") {
      check_default(walk, e->arg(), Use::Discard);
      return check_default(walk, e->arg(1), use);
    }
    break;
  case N::Conditional:
    if (e->lvalue || e->xvalue) {
      check_default(walk, e->arg(), Use::Value);
      check_default(walk, e->arg(1), use);
      return check_default(walk, e->arg(2), use);
    }
    break;
  case N::Field:
    return check_default(walk, e->arg(), use);
  case N::MemberAccess:
    check_default(walk, e->arg(), use);
    return check_default(walk, e->arg(1), Use::Value);
  case N::Deref:
    if (e->text == "[]" && e->arg()->kind == N::Binary) {
      auto base = e->arg()->arg();
      if (base->kind == N::Address && base->text == "decay") {
        check_default(walk, base->arg(), use);
        return check_default(walk, e->arg()->arg(1), Use::Value);
      }
    }
    break;
  case N::New:
    // The first argument of the selected allocation function is a
    // compiler-generated size. Visit the bound, the placement arguments
    // and the initializer with their ordinary odr-use rules.
    for (size_t i = 0; i < e->children.size(); ++i)
      check_default(walk, e->arg(i), Use::Value, i == 2 && e->var);
    return;
  case N::Construct:
  case N::Call:
  case N::Indirect: {
    if (e->type && e->type->object() && e->type->record->lambda)
      check_lambda(walk, e->type->record);
    if (e->kind == N::Call && e->fn && e->fn->owner && e->fn->owner->lambda)
      check_lambda(walk, e->fn->owner);
    if (!e->fn && e->kind != N::Indirect)
      break;
    const bool indirect = e->kind == N::Indirect;
    const bool receiver = e->kind == N::Call && e->fn->implicit_object();
    size_t first = indirect || receiver;
    if (first)
      check_default(walk, e->arg(),
                    receiver || e->arg()->kind == N::MemberAccess
                        ? Use::Identity
                        : Use::Value);
    Ty signature = indirect ? e->arg()->type : e->fn->type(ctx.types);
    if (signature->ptr())
      signature = signature->elem;
    for (size_t i = first + allocation; i < e->children.size(); ++i) {
      auto arg = i - first;
      check_default(walk, e->arg(i),
                    arg < signature->params.size()
                        ? parameter_use(signature->params[arg])
                        : Use::Value);
    }
    return;
  }
  case N::Init:
    if (e->type && e->type->object() && e->type->record->lambda)
      check_lambda(walk, e->type->record);
    if (e->type && e->type->object()) {
      auto &fields = e->type->record->fields;
      for (size_t i = 0; i < e->children.size(); ++i) {
        auto field = e->var ? e->var : i < fields.size() ? fields[i] : nullptr;
        check_default(walk, e->arg(i),
                      field ? parameter_use(field->type) : Use::Value);
      }
      return;
    }
    break;
  default:
    break;
  }
  for (auto child : e->children)
    check_default(walk, child, Use::Value);
}
} // namespace

// [basic.def.odr] A local class can see automatic variables from the
// enclosing function but cannot odr-use them. The same class boundary
// cuts off the reaching scope for a lambda's simple captures.
std::unordered_set<const Variable *> Parser::enclosing_locals() const {
  if (!owner || owner->lambda || !owner->enclosing_function)
    return {};
  std::unordered_set<const Variable *> result;
  for (const auto &scope : scopes) {
    if (scope.class_scope == owner)
      return result;
    for (auto &[id, v] : scope.vars)
      if (v->storage == Storage::Parameter ||
          (v->storage == Storage::Local && !v->block_static))
        result.insert(v);
  }
  return {};
}

void Parser::check_local_class_uses(Expr expr, Ty result, bool body) {
  DefaultWalk walk{ctx};
  walk.enclosing = enclosing_locals();
  if (walk.enclosing.empty())
    return;
  walk.return_use = parameter_use(result);
  check_default(walk, expr, body ? Use::Discard : walk.return_use);
}

// [dcl.fct.default], [class.mem.general] Both forms of a delayed
// initializer use the same destination type and definition context. Only
// the source of the expression differs between replay and substitution.
Expr Parser::default_initializer(Variable *v, const DelayedBody *saved) {
  bool parameter = v->storage == Storage::Parameter;
  Context::DefaultBodyUses uses;
  struct Restore {
    Context::DefaultBodyUses *&slot;
    Context::DefaultBodyUses *previous = slot;
    ~Restore() { slot = previous; }
  } restore{checking_default};
  if (parameter)
    checking_default = &uses;
  bool direct = false;
  size_t start = pos;
  Expr init;
  if (saved && saved->semantic_body) {
    ValueSubstitution subst{ctx, *saved->semantic_def, scopes.back(), self,
                            owner};
    if (saved->default_bindings) {
      subst.arguments = saved->default_bindings.get();
      subst.parameters = &subst.arguments->parameters;
    }
    init = subst.initializer(*saved->semantic_body);
    direct = saved->semantic_body->direct_init;
  } else {
    if (saved) {
      if (parameter)
        need("=");
      else
        direct = !take("=");
      start = pos;
    }
    init = is("{") ? braced() : expression(2);
    if (saved && !done())
      error(parameter ? "trailing tokens after default argument"
                      : "trailing tokens after member initializer");
  }
  auto value =
      direct ? direct_list(v->type, init) : copy_initialize(v->type, init);
  if (parameter) {
    // sizeof and decltype have already discarded their operands. A
    // remaining use of a parameter is potentially evaluated.
    DefaultWalk walk{ctx};
    check_default(walk, value, parameter_use(v->type));
    if (!uses.empty())
      ctx.default_body_uses.emplace(value, std::move(uses));
    if (ctx.opt.track_definitions()) {
      if (saved && saved->semantic_body)
        DefinitionIndex::remember_default(
            ctx, value,
            saved->semantic_body->canonical_tokens(*saved->semantic_def));
      else
        DefinitionIndex::remember_default(
            ctx, value, std::span(tokens).subspan(start, pos - start));
    }
  } else if (owner && owner->enclosing_function)
    check_local_class_uses(value, v->type, false);
  return value;
}

Expr Parser::instantiate_default(Variable *v, const Loc &use) {
  auto &saved = ctx.default_initializers.at(v);
  bool parameter = v->storage == Storage::Parameter;
  if (parameter) {
    if (saved.evaluating)
      diagnostic(use, "recursive instantiation of a default argument",
                 "E.param.default");
  } else {
    if (saved.evaluating || !saved.owner->complete)
      diagnostic(
          v->loc,
          "default member initializer requires its enclosing class to be "
          "complete",
          "E.init.member");
    if (template_depth > 96)
      diagnostic(v->loc, "template instantiation depth exceeded", "E.template");
  }
  Parser p(ctx, saved.tokens);
  p.ns = saved.ns;
  p.owner = saved.owner;
  p.scopes = saved.scopes;
  p.template_depth = std::max(saved.depth, template_depth);
  if (!parameter) {
    p.in_default_member_initializer = true;
    p.self =
        ctx.variable("this", ty.ptr(p.owner->type), v->loc, Storage::Parameter);
  }
  saved.evaluating = true;
  try {
    v->init = p.default_initializer(v, &saved);
  } catch (Error &e) {
    saved.evaluating = false;
    if (parameter)
      note_instantiation(e, ctx.opt, use, "default argument for " + v->name);
    throw;
  }
  v->pending_default = false;
  ctx.default_initializers.erase(v);
  if (!parameter) {
    v->initializer_self = p.self;
    auto &ctor = p.owner->default_ctor;
    if ((!ctor.method ||
         (ctor.method->defaulted_first() && !ctor.method->explicit_noexcept)) &&
        can_throw(v->init)) {
      ctor.no_throw = false;
      if (ctor.method)
        ctor.method->no_throw = false;
    }
  }
  return v->init;
}

Expr Parser::parameter_default(Variable *v, const Loc &use) {
  if (v->init)
    return v->init;
  if (v->pending_default)
    return instantiate_default(v, use);
  return v->init = default_initializer(v);
}

Expr Parser::member_default(Variable *field, const Loc &use) {
  auto value =
      field->pending_default ? instantiate_default(field, use) : field->init;
  return use ? default_at(value, use,
                          fn ? string_view(fn->name) : string_view{})
             : value;
}

// [except.spec] A query for the implicit exception specification can
// require an initializer even in the absence of an object definition.
void Parser::default_exceptions(Record &record) {
  complete_default(record);
  std::unordered_set<Record *> seen;
  auto check = [&](auto &recurse, Record &r) -> void {
    auto &ctor = r.default_ctor;
    if (!seen.insert(&r).second || ctor.deleted)
      return;
    if (ctor.method &&
        (!ctor.method->defaulted_first() || ctor.method->explicit_noexcept)) {
      ctor.no_throw = is_noexcept(ctor.method);
      // The exception specification belongs to the function. Omitted
      // arguments belong to a particular call, including an implicit
      // default construction of a base or member subobject.
      if (ctor.no_throw && !ctor.method->params.empty()) {
        Parser probe(ctx, {});
        probe.unevaluated = 1;
        probe.template_depth = template_depth;
        auto call = probe.form_call(ctor.method, {}, nullptr, r.loc);
        for (auto arg : call->children)
          ctor.no_throw &= !probe.can_throw(arg);
        ctor.no_throw &= !implicit_operation_throws(call);
      }
      return;
    }
    if (!ctor.no_throw)
      return;
    for (auto field : r.fields) {
      if (r.abstract && field->is_virtual_base)
        continue;
      if (field->has_initializer()) {
        member_default(field);
      } else if (!r.is_union) {
        auto t = field->type;
        while (t->array())
          t = t->elem;
        if (t->object()) {
          recurse(recurse, *t->record);
          ctor.no_throw &= t->record->default_ctor.no_throw;
        }
      }
    }
    if (ctor.method)
      ctor.method->no_throw = ctor.no_throw;
  };
  check(check, record);
}
} // namespace cf::front
