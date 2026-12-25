#include "front/dependent.hpp"
#include "front/diagnostic.hpp"
#include "front/lower.hpp"
#include "front/odr.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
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
      // evaluated, independently of template substitution. Leave
      // unevaluated operands to the full expression parser.
      size_t first = expression_start;
      while (first < pos && tokens[first].is("("))
        ++first;
      if (first < pos && tokens[first].id() &&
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
void Parser::save_default(Variable *field, bool equal) {
  bool parameter = field->storage == Storage::Parameter;
  auto code = capture_initializer(field->loc, parameter, equal);
  field->pending_default = true;
  auto record = owner ? owner : friend_class;
  if (record && !record->complete)
    class_defaults.push_back(field);
  ctx.default_initializers.emplace(
      field, DelayedBody{std::move(code), parameter ? scopes : vector<Scope>{},
                         ns, record, template_depth});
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
    if (e->var->storage == Storage::Parameter)
      fail(e->loc,
           "parameter '" + e->var->name + "' used in a default argument",
           "E.param.default");
    if (local_use(ctx, e->var, use))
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

Expr Parser::parameter_default(Variable *v, const Loc &use) {
  if (v->init)
    return v->init;
  auto parse = [&](Parser &parser) {
    auto start = parser.pos;
    auto value = parser.initialize(
        v->type, parser.is("{") ? parser.braced() : parser.expression(2));
    // [dcl.fct.default] sizeof and decltype have already discarded
    // their operands. A remaining use of a parameter is evaluated.
    DefaultWalk walk{ctx};
    check_default(walk, value, parameter_use(v->type));
    if (ctx.opt.track_definitions())
      DefinitionIndex::remember_default(
          ctx, value,
          std::span(parser.tokens).subspan(start, parser.pos - start));
    return value;
  };
  if (!v->pending_default)
    return v->init = parse(*this);
  auto &saved = ctx.default_initializers.at(v);
  if (saved.evaluating)
    diagnostic(use, "recursive instantiation of a default argument",
               "E.param.default");
  Parser p(ctx, saved.tokens);
  p.ns = saved.ns;
  p.owner = saved.owner;
  p.scopes = saved.scopes;
  p.template_depth = std::max(saved.depth, template_depth);
  saved.evaluating = true;
  try {
    p.need("=");
    v->init = parse(p);
    if (!p.done())
      p.error("trailing tokens after default argument");
  } catch (Error &e) {
    saved.evaluating = false;
    v->init = nullptr;
    note_instantiation(e, ctx.opt, use, "default argument for " + v->name);
    throw;
  }
  v->pending_default = false;
  ctx.default_initializers.erase(v);
  return v->init;
}

Expr Parser::member_default(Variable *field, const Loc &use) {
  if (use)
    return default_at(member_default(field), use,
                      fn ? string_view(fn->name) : string_view{});
  if (!field->pending_default)
    return field->init;
  if (auto dep = ctx.dependent_defaults.find(field);
      dep != ctx.dependent_defaults.end()) {
    auto &saved = dep->second;
    if (saved.evaluating || !saved.owner->complete)
      diagnostic(field->loc,
                 "default member initializer requires its enclosing class to "
                 "be complete",
                 "E.init.member");
    if (template_depth > 96)
      diagnostic(field->loc, "template instantiation depth exceeded",
                 "E.template");
    Parser p(ctx, {});
    p.ns = scope_of(saved.owner->name);
    p.owner = saved.owner;
    p.template_depth = std::max(saved.depth, template_depth);
    p.self = ctx.variable("this", ty.ptr(p.owner->type), field->loc,
                          Storage::Parameter);
    saved.evaluating = true;
    try {
      if (saved.value_init) {
        auto empty = ctx.make(N::Init, saved.loc);
        field->init = saved.brace_init ? p.direct_list(field->type, empty)
                                       : p.convert(empty, field->type);
      } else if (saved.value->is_init) {
        auto substitute_init = [&](auto &&self_fn,
                                   const DependentValue &node) -> Expr {
          if (node.is_init) {
            auto list = ctx.make(N::Init, node.loc);
            for (auto &el : node.elements)
              list->children.push_back(self_fn(self_fn, *el));
            return list;
          }
          return require_input(node.substitute(
              ctx, *saved.pattern, saved.binding, nullptr, p.self, p.owner));
        };
        auto list = substitute_init(substitute_init, *saved.value);
        field->init = saved.brace_init ? p.direct_list(field->type, list)
                                       : p.initialize(field->type, list, true);
      } else {
        auto expr = require_input(saved.value->substitute(
            ctx, *saved.pattern, saved.binding, nullptr, p.self, p.owner));
        if (saved.brace_init) {
          auto list = ctx.make(N::Init, saved.loc, nullptr, {expr});
          field->init = p.direct_list(field->type, list);
        } else
          field->init = p.initialize(field->type, expr);
      }
      field->initializer_self = p.self;
      field->pending_default = false;
      auto &ctor = p.owner->default_ctor;
      if ((!ctor.method || (ctor.method->defaulted_first() &&
                            !ctor.method->explicit_noexcept)) &&
          can_throw(field->init)) {
        ctor.no_throw = false;
        if (ctor.method)
          ctor.method->no_throw = false;
      }
    } catch (const Error &) {
      saved.evaluating = false;
      throw;
    }
    ctx.dependent_defaults.erase(field);
    return field->init;
  }
  auto &saved = ctx.default_initializers.at(field);
  if (saved.evaluating || !saved.owner->complete)
    diagnostic(field->loc,
               "default member initializer requires its enclosing class to be "
               "complete",
               "E.init.member");
  if (template_depth > 96)
    diagnostic(field->loc, "template instantiation depth exceeded",
               "E.template");
  Parser p(ctx, saved.tokens);
  p.ns = saved.ns;
  p.owner = saved.owner;
  p.scopes = saved.scopes;
  p.template_depth = std::max(saved.depth, template_depth);
  p.self = ctx.variable("this", ty.ptr(p.owner->type), field->loc,
                        Storage::Parameter);
  saved.evaluating = true;
  try {
    auto equal = p.take("=");
    auto value = p.is("{") ? p.braced() : p.expression(2);
    if (!p.done())
      p.error("trailing tokens after member initializer");
    auto list = value->kind == N::Init && value->text != "direct";
    if (list && !equal)
      field->init = p.direct_list(field->type, value);
    else if (list)
      field->init = p.convert(value, field->type);
    else
      field->init = p.initialize(field->type, value);
    field->initializer_self = p.self;
    field->pending_default = false;
    auto &ctor = p.owner->default_ctor;
    if ((!ctor.method ||
         (ctor.method->defaulted_first() && !ctor.method->explicit_noexcept)) &&
        can_throw(field->init)) {
      ctor.no_throw = false;
      if (ctor.method)
        ctor.method->no_throw = false;
    }
  } catch (const Error &) {
    saved.evaluating = false;
    throw;
  }
  ctx.default_initializers.erase(field);
  return field->init;
}

// [except.spec] A query for the implicit exception specification can
// require an initializer even in the absence of an object definition.
void Parser::default_exceptions(Record &record) {
  std::unordered_set<Record *> seen;
  auto check = [&](auto &recurse, Record &r) -> void {
    auto &ctor = r.default_ctor;
    if (!seen.insert(&r).second || ctor.deleted)
      return;
    if (ctor.method &&
        (!ctor.method->defaulted_first() || ctor.method->explicit_noexcept)) {
      ctor.no_throw = is_noexcept(ctor.method);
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
