#include "front/dependent.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
// Form parameter types without demanding the definitions of classes
// passed by value. Only the selected function body needs those definitions.
void Parser::instantiate_parameters(
    Function &f, const Template &def,
    std::span<const DependentParameter> params) {
  const auto &scope = scopes.back();
  auto self_type = f.owner ? f.owner->type : nullptr;
  vector<std::pair<Variable *, ValuePattern>> defaults;
  for (auto &tp : params) {
    auto add = [&](const Scope &binding, string name) {
      auto pt =
          require_input(tp.type.substitute(ctx, def, binding, self_type, this));
      if (!pt || pt->k == K::Void)
        diagnostic(tp.loc,
                   f.ctor ? "invalid parameter type in template constructor"
                          : "invalid parameter type in function template");
      // [dcl.fct] Substitute first. An alias or a type parameter can
      // itself denote an array or a function.
      if (pt->array() || pt->k == K::Fn)
        pt = ty.decay(pt);
      auto *param =
          ctx.variable(std::move(name), pt, tp.loc, Storage::Parameter);
      param->object_parameter = tp.is_object_param;
      param->nondependent_type =
          !f.owner && tp.expansion.empty() && !tp.type.dependent(def);
      if (tp.default_value)
        defaults.emplace_back(param, tp.default_value);
      f.params.push_back(param);
    };
    if (tp.expansion.empty()) {
      add(scope, tp.name);
      continue;
    }
    auto length = tp.expansion.width(def, scope, tp.loc);
    Scope element = scope;
    for (size_t index = 0; index < length; ++index) {
      tp.expansion.select(def, element, index, tp.loc);
      add(element,
          tp.name.empty() ? string{} : tp.name + "_" + to_string(index));
    }
  }
  if (!defaults.empty()) {
    ValueSubstitution signature{ctx, def, scope, nullptr, f.owner};
    auto bindings = std::make_shared<FunctionBindings>(ctx, f, def, scope);
    for (auto &[param, value] : defaults) {
      auto saved = signature.defer(value, template_depth);
      saved.default_bindings = bindings;
      save_default(param, std::move(saved));
    }
  }
  if (f.implicit_object())
    f.self = ctx.variable(
        "this", ty.ptr(ty.qualify(self_type, f.is_const, f.is_volatile)), f.loc,
        Storage::Parameter);
}

FunctionBindings::FunctionBindings(Context &ctx, const Function &f,
                                   const Template &def, const Scope &scope) {
  const auto *pattern = f.pattern ? f.pattern->func_pattern.get() : nullptr;
  size_t count = pattern ? pattern->params.size() : f.params.size();
  parameters.resize(count);
  size_t next = 0;
  auto take = [&]() {
    auto param = f.params.at(next++);
    return ctx.use(param, param->loc);
  };
  for (size_t i = 0; i < count; ++i) {
    if (pattern && !pattern->params[i].expansion.empty()) {
      auto &param = pattern->params[i];
      auto length = param.expansion.width(def, scope, param.loc);
      auto &pack = packs.emplace_back(Expansion{i}).elements;
      pack.reserve(length);
      for (size_t j = 0; j < length; ++j)
        pack.push_back(take());
    } else
      parameters[i] = {nullptr, take()};
  }
}

const vector<Expr> *FunctionBindings::expansion(size_t slot) const {
  auto it = std::ranges::find(packs, slot, &Expansion::slot);
  return it == packs.end() ? nullptr : &it->elements;
}

void Parser::instantiate_semantic_body(Function &f, const DelayedBody &saved) {
  complete_signature(&f);
  const auto &def = *saved.semantic_def;
  // Implicit calls from a statement (e.g. range access) use this
  // parser, not the one created by expression substitution.
  if (!def.body.empty())
    semantic_epoch = def.body.front().lookup_epoch;
  FunctionBindings arguments(ctx, f, def, scopes.back());
  auto &parameters = arguments.parameters;
  // A structured binding can push a scope and invalidate scopes.back().
  Scope binding = scopes.back();
  struct Restore {
    Parser &parser;
    Function *function;
    Record *owner;
    Variable *self;
    size_t depth;
    ~Restore() {
      parser.fn = function;
      parser.owner = owner;
      parser.self = self;
      parser.scopes.resize(depth);
    }
  } restore{*this, fn, owner, self, scopes.size()};
  fn = &f;
  owner = f.owner;
  self = f.self;
  ValueSubstitution subst{ctx,   def,         binding,   self,
                          owner, &parameters, &arguments};
  subst.enclosing_function = &f;
  vector<Ty> block_types;

  Map<Expr> init;
  Expr delegate = nullptr;
  Loc delegate_loc;
  for (const auto &ci : saved.semantic_initializers) {
    Variable *field = nullptr;
    if (!ci.delegating) {
      field = ci.base_index ? owner->bases.at(*ci.base_index)
                            : owner->field(ci.target);
      if (!field || init.contains(field->name))
        diagnostic(ci.loc, "unknown or duplicate member initializer '" +
                               ci.target + "'");
    }
    auto target = field ? field->type : owner->type;
    initializing_base = field && field->is_base ? target->record : nullptr;
    Expr value;
    if (ci.args.size() == 1 && ci.args.front()->direct_init) {
      value = direct_list(target, subst.initializer(*ci.args.front()));
    } else {
      Args args;
      for (auto &arg : ci.args)
        args.push_back(subst.initializer(*arg));
      value = direct_paren(target, std::move(args), ci.loc);
    }
    initializing_base = nullptr;
    if (ci.delegating) {
      delegate = value;
      delegate_loc = ci.loc;
    } else {
      init.emplace(field->name, value);
    }
  }
  auto prelude = member_prelude(&f, init, delegate, delegate_loc);

  // Both local declarations and range declarations introduce positional
  // bindings for the remainder of a block. Keep the initializer unconverted
  // until the declared type and the initialization form have been resolved.
  auto local = [&](const DependentValue &node, Expr value, Vars &vars) -> Expr {
    bool is_ce = node.op == "let_constexpr" || node.op == "bind_constexpr";
    if (!node.bind_names.empty()) {
      Ty pattern = ty[K::Auto];
      if (node.let_const)
        pattern = ty.qualify(pattern, true);
      if (node.let_decl == K::Ref || node.let_decl == K::RRef)
        pattern = ty.ref(pattern, node.let_decl == K::RRef);
      Spec spec;
      spec.constant = is_ce;
      Tokens names;
      for (auto &name : node.bind_names)
        names.push_back({Kind::Id, name, node.loc});
      return decompose(names, pattern, spec, value, false, &vars);
    }
    bool is_auto = !node.cast_param && !node.cast_kind && !node.let_self &&
                   !node.type_query;
    Ty type = nullptr;
    if (node.let_self) {
      if (!f.owner)
        diagnostic(node.loc, "invalid class-local type in free function");
      type = f.owner->type;
    } else if (node.cast_param) {
      const auto &name = def.params[*node.cast_param].name;
      type = lookup_type(name, false, &node.loc);
      if (!type)
        diagnostic(node.loc, "unbound type template parameter",
                   "E.lookup.type");
    } else if (node.cast_kind) {
      type = ty[*node.cast_kind];
    } else if (node.type_query) {
      type = require_input(DependentValue::pattern_type(node.type_query)
                               .substitute(subst, *this));
    } else {
      if (!value || !value->type)
        diagnostic(node.loc, "cannot deduce local variable type");
      type = value->type->plain;
      if (node.let_decl == K::Ptr) {
        if (!type->ptr())
          diagnostic(node.loc, "pointer local requires a pointer initializer");
        type = type->elem->plain;
      }
    }
    bool deduced_const =
        is_auto && node.let_decl != K::Void &&
        (node.let_decl == K::Ptr ? value->type->plain->elem->is_const
         : value->type->ref()    ? value->type->elem->is_const
                                 : value->type->is_const);
    if (node.let_const || deduced_const || (is_ce && node.let_decl == K::Void))
      type = ty.qualify(type, true, false);
    if (node.let_decl == K::Ptr) {
      type = ty.ptr(type);
      if (is_ce)
        type = ty.qualify(type, true, false);
    } else if (node.let_decl == K::Ref || node.let_decl == K::RRef) {
      type =
          ty.ref(type, node.let_decl == K::RRef && !(is_auto && value->lvalue));
    }
    if (!type->ref())
      complete_class(type, node.loc);
    if (type->object() && type->record->abstract)
      diagnostic(node.loc, "object of abstract class type '" + type->name + "'",
                 "E.class.abstract");
    if (type->incomplete())
      diagnostic(node.loc, "incomplete object type '" + type->name + "'");
    require_destructor(type, node.loc);
    auto *v = ctx.variable(node.field_name, type, node.loc, Storage::Local);
    v->nondependent_type =
        node.cast_kind || (is_auto && fixed_argument(value)) ||
        (node.type_query &&
         !DependentValue::pattern_type(node.type_query).dependent(def));
    v->constant = is_ce;
    if (value)
      v->init = node.left->direct_init ? direct_list(type, value)
                                       : copy_initialize(type, value);
    else if (node.call_args.empty()) {
      if (type->ref())
        diagnostic(node.loc, "reference must have an initializer");
      if (is_ce && !type->aggregate())
        diagnostic(node.loc, "constexpr object requires an initializer",
                   "E.init.const");
      v->init = default_initialize(type, node.loc);
      v->vacuous_initialization = default_construction_of(type).trivial;
    } else {
      Args args;
      for (auto &arg : node.call_args) {
        if (arg->op == "pack-expansion") {
          auto result = subst.expand(*arg, args);
          if (!result)
            throw result.error();
        } else
          args.push_back(subst.initializer(*arg));
      }
      v->init = direct_paren(type, std::move(args), node.loc);
    }
    if (v->init && is_ce && type->scalar() && !type->member_function()) {
      if (auto c = try_constant(ctx, v->init, true); c && c->address.empty())
        v->folded = ctx.literal(node.loc, type->plain, c->bits);
    }
    auto decl =
        ctx.make(N::Decl, node.loc, nullptr, v->init ? Args{v->init} : Args{});
    decl->var = v;
    vars.push_back(v);
    return decl;
  };
  auto emit = [&](auto &&recur, const DependentValue &node,
                  bool discarded = false) -> Expr {
    auto with_local = [&](Expr value) {
      Vars vars;
      push();
      auto decl = local(node, value, vars);
      auto start = parameters.size();
      for (auto *v : vars)
        parameters.push_back({nullptr, ctx.use(v, node.loc)});
      auto rest = recur(recur, *node.right);
      parameters.resize(start);
      leave();
      return ctx.make(N::Block, node.loc, nullptr, {decl, rest});
    };
    if (node.op == "bind" || node.op == "bind_constexpr")
      return with_local(subst.expression(*node.left));
    if (node.op == "let" || node.op == "let_constexpr")
      return with_local(node.left ? subst.initializer(*node.left) : nullptr);
    if (node.op == "local-alias") {
      // Even an unused alias must form a type. A closure needs that type
      // after the value bindings of this block have gone out of scope.
      auto type = require_input(DependentValue::pattern_type(node.type_query)
                                    .substitute(subst, *this));
      block_types.push_back(type);
      subst.block_types = block_types;
      auto rest = recur(recur, *node.right);
      block_types.pop_back();
      subst.block_types = block_types;
      return rest;
    }
    if (node.op == "void_empty")
      return ctx.make(N::Block, node.loc);
    if (node.op == "void_return")
      return return_statement(nullptr, node.loc);
    if (node.op == "break")
      return ctx.make(N::Break, node.loc);
    if (node.op == "continue")
      return ctx.make(N::Continue, node.loc);
    if (node.op == "while" && node.left && node.right) {
      Expr cond = subst.expression(*node.left);
      Expr body = recur(recur, *node.right);
      return ctx.make(N::While, node.loc, nullptr, {boolean(cond), body});
    }
    if (node.op == "do_while" && node.left && node.right) {
      Expr cond = subst.expression(*node.left);
      Expr body = recur(recur, *node.right);
      return ctx.make(N::Do, node.loc, nullptr, {boolean(cond), body});
    }
    if (node.op == "switch" && node.left && node.right) {
      Expr cond = subst.expression(*node.left);
      Expr body = recur(recur, *node.right);
      return ctx.make(N::Switch, node.loc, nullptr, {cond, body});
    }
    if (node.op == "case" && node.left) {
      Expr val = subst.expression(*node.left);
      uint64_t bits = constant(ctx, val);
      Expr child =
          node.right ? recur(recur, *node.right) : ctx.make(N::Empty, node.loc);
      auto n = ctx.make(N::Case, node.loc, nullptr, {child}, "case");
      n->bits = bits;
      return n;
    }
    if (node.op == "default") {
      Expr child =
          node.right ? recur(recur, *node.right) : ctx.make(N::Empty, node.loc);
      return ctx.make(N::Case, node.loc, nullptr, {child}, "default");
    }
    if (node.op == "range_for" && node.left && node.right &&
        (!node.field_name.empty() || !node.bind_names.empty())) {
      if (node.let_self && !f.owner)
        diagnostic(node.loc, "invalid class-local type in free function");
      auto loop = range_loop(subst.expression(*node.left), nullptr, node.loc);
      auto body = with_local(loop.element);
      return ctx.make(N::For, node.loc, nullptr,
                      {loop.declarations, loop.condition, loop.step, body});
    }
    if (node.op == "for" && node.third) {
      Expr cond = node.left ? boolean(subst.expression(*node.left)) : nullptr;
      Expr step = node.right ? subst.expression(*node.right) : nullptr;
      Expr body = recur(recur, *node.third);
      return ctx.make(N::For, node.loc, nullptr, {nullptr, cond, step, body});
    }
    if (node.op == "void_stmt" && node.left)
      return subst.expression(*node.left);
    if (node.op == "seq" && node.left && node.right) {
      Expr first = recur(recur, *node.left, true);
      Expr rest = recur(recur, *node.right);
      return ctx.make(N::Block, node.loc, nullptr, {first, rest});
    }
    if (node.op == "if_constexpr" && node.left && node.right) {
      Expr cond = subst.expression(*node.left);
      bool taken = constant(ctx, boolean(cond)) != 0;
      if (!node.third)
        return taken ? recur(recur, *node.right)
                     : ctx.make(N::Block, node.loc, nullptr, {});
      return recur(recur, taken ? *node.right : *node.third);
    }
    if ((node.op == "if_consteval" || node.op == "if_not_consteval") &&
        node.right) {
      bool reverse = node.op == "if_not_consteval";
      Expr cond = ctx.make(N::IsConstant, node.loc, ty[K::Bool]);
      if (reverse)
        cond = unary("!", cond, node.loc);
      Expr yes = recur(recur, *node.right);
      Expr no = node.third ? recur(recur, *node.third) : nullptr;
      auto if_node = ctx.make(N::If, node.loc, nullptr, {cond, yes, no});
      if_node->text = "consteval";
      if_node->bits = reverse;
      return if_node;
    }
    if (node.op == "if" && node.left && node.right) {
      Expr cond = subst.expression(*node.left);
      Expr yes = recur(recur, *node.right);
      Expr no = node.third ? recur(recur, *node.third) : nullptr;
      return ctx.make(N::If, node.loc, nullptr, {boolean(cond), yes, no});
    }
    if (discarded)
      return subst.expression(node);
    auto operand = subst.initializer(node);
    if (node.direct_init) {
      if (!f.owner || f.result->plain != f.owner->type->plain)
        diagnostic(node.loc,
                   "invalid injected-class-name in return initializer");
      operand = direct_list(f.result, operand);
    }
    return return_statement(operand, node.loc);
  };
  if (saved.semantic_body)
    prelude.push_back(emit(emit, *saved.semantic_body));
  f.body = ctx.make(N::Block, f.loc, nullptr, std::move(prelude));
  finish_function_body(&f, f.pattern ? f.pattern : saved.semantic_def);
}
} // namespace cf::front
