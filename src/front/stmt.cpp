#include "front/immediate.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// [stmt.select, stmt.iter] The optional init-statement ends in a
// top-level semicolon. A colon can instead introduce an enum base
// or belong to a conditional expression in a template argument.
bool has_init_statement(const Tokens &tokens, size_t pos) {
  int depth = 0;
  for (size_t i = pos; i < tokens.size(); ++i) {
    auto &t = tokens[i];
    if (t.is("(") || t.is("[") || t.is("{"))
      ++depth;
    else if (t.is(")") || t.is("]") || t.is("}")) {
      if (--depth < 0)
        break;
    } else if (!depth && t.is(";"))
      return true;
  }
  return false;
}

// Follow the lexical successor through compound statements and branches.
// Each switch checks its own labels. An iteration boundary never transfers
// directly to a case in the same execution of the loop body.
void check_fallthrough(Expr node, bool next_case = false) {
  if (!node || node->type || node->kind == N::Switch)
    return;
  if (node->kind == N::Empty && node->text == "fallthrough" && !next_case)
    fail(node->loc,
         "fallthrough must be followed by a case or default label of the same "
         "switch",
         "E.attribute.fallthrough");
  if (node->kind == N::Block) {
    for (auto i = node->children.rbegin(); i != node->children.rend(); ++i) {
      check_fallthrough(*i, next_case);
      next_case = *i && (*i)->kind == N::Case;
    }
    return;
  }
  if (node->kind == N::For || node->kind == N::While || node->kind == N::Do)
    next_case = false;
  for (auto child : node->children)
    check_fallthrough(child, next_case);
}

// [stmt.return]/6 (P2748R5): Detect when a return expression binds a
// returned reference directly to a temporary object or its subobject.
bool binds_to_temporary(Expr e) {
  if (!e)
    return false;
  switch (e->kind) {
  case N::Construct:
    return (!e->fn && e->text == "temporary") || !e->lvalue;
  case N::Init:
    return !e->lvalue;
  case N::Call:
  case N::Indirect:
    return !e->lvalue && !e->xvalue;
  case N::Field:
    return e->var && !e->var->type->ref() && binds_to_temporary(e->arg());
  case N::MemberAccess:
    return e->text == ".*" && e->type && e->type->k != K::Fn &&
           !e->type->ref() && binds_to_temporary(e->arg());
  case N::Cast:
    return binds_to_temporary(e->arg());
  case N::Deref: {
    auto ptr = e->arg();
    if (ptr && ptr->kind == N::Binary && ptr->text == "+") {
      for (auto op : ptr->children) {
        if (!op)
          continue;
        if ((op->kind == N::Cast ||
             (op->kind == N::Address && op->text == "decay")) &&
            op->arg() && op->arg()->type && op->arg()->type->array() &&
            binds_to_temporary(op->arg()))
          return true;
        if (op->type && op->type->array() && binds_to_temporary(op))
          return true;
      }
    }
    return false;
  }
  case N::Conditional:
    return (e->lvalue || e->xvalue) &&
           (binds_to_temporary(e->arg(1)) || binds_to_temporary(e->arg(2)));
  case N::Binary:
    return e->text == "," && binds_to_temporary(e->arg(1));
  default:
    return false;
  }
}
} // namespace

void Parser::StatementContext::check_labels() const {
  if (jumps.empty())
    return;
  std::unordered_map<string, size_t> labels;
  for (auto [node, scope] : jumps)
    if (node->kind == N::Label && !labels.emplace(node->text, scope).second)
      fail(node->loc, "duplicate label '" + node->text + "'", "E.jump");
  for (auto [node, scope] : jumps) {
    if (node->kind != N::Goto)
      continue;
    auto label = labels.find(node->text);
    if (label == labels.end())
      fail(node->loc, "undefined label '" + node->text + "'", "E.jump");
    // A jump can leave a control-flow-limited statement, never enter one.
    while (scope && scope != label->second)
      scope = parent[scope - 1];
    if (scope != label->second)
      fail(node->loc, "jump enters a control-flow-limited statement",
           "E.jump.enter");
  }
}

// [expr.prim.id.unqual] Only the complete operand can be move-eligible.
// Parentheses retain a name node. An access to a captured field or a
// member of a local object does not name the variable itself.
Expr Parser::move_operand(Expr e, bool throwing) const {
  if (!e || !e->lvalue || e->kind != N::Name || !e->var || !e->type ||
      e->type->is_volatile || e->type->k == K::Fn)
    return e;
  auto v = e->var;
  if (v->binding || v->type->k == K::Ref ||
      (v->storage != Storage::Local && v->storage != Storage::Parameter))
    return e;
  if (throwing && try_scope) {
    // A handler can still observe variables from outside the try block.
    bool local = false;
    for (size_t i = try_scope; i < scopes.size(); ++i) {
      auto it = scopes[i].vars.find(v->name);
      if (it != scopes[i].vars.end() && it->second == v) {
        local = true;
        break;
      }
    }
    if (!local)
      return e;
  }
  auto moved = &ctx.nodes.emplace_back(*e);
  moved->lvalue = false;
  moved->xvalue = true;
  return moved;
}

Expr Parser::initialize_result(Ty type, Expr operand, bool throwing) {
  if (operand->kind == N::Init && !operand->type)
    return convert(operand, type);
  if (ctx.opt.dialect.year >= 23 || !type->object())
    return initialize(type, operand);
  // [class.copy.elision] In C++20 deduction sees an lvalue. Only
  // constructor selection tries an rvalue first. A deleted or inaccessible
  // winner is still a successful overload resolution.
  auto moved = move_operand(operand, throwing);
  if (moved == operand)
    return initialize(type, operand);
  if (operand->type->plain == type->plain) {
    auto plan = implicit_transfer(type, true, operand->type->is_const);
    return initialize(type, plan.no_match || plan.ambiguous ? operand : moved);
  }
  try {
    return initialize(type, moved);
  } catch (const Error &e) {
    if (!e.notes.empty() ||
        (e.code != "E.overload.none" && e.code != "E.overload.ambiguous" &&
         e.code != "E.type.conversion"))
      throw;
    return initialize(type, operand);
  }
}

// The parser and semantic template instantiation arrive here with the
// same operand, including an untyped list for a braced return.
Expr Parser::return_statement(Expr e, const Loc &loc) {
  // [dcl.spec.auto] Only non-discarded returns participate in deduction,
  // even when an earlier return has already fixed the placeholder type.
  if (statements && statements->discarded && fn->return_pattern)
    return ctx.make(N::Return, loc, nullptr, e ? Args{e} : Args{});
  if (ctx.opt.dialect.year >= 23)
    e = move_operand(e);
  if (auto pattern = fn->return_pattern) {
    if (e && e->kind == N::Init && !e->type)
      diagnostic(loc, "cannot deduce a return type from a braced list",
                 "E.deduction.return");
    bool empty = !e || (e->type && e->type->k == K::Void);
    if (empty && pattern->k != K::Auto)
      diagnostic(loc, "cannot deduce return type from void",
                 "E.deduction.return");
    auto next = empty ? ty[K::Void] : deduce(pattern, e, loc);
    constrain_deduction(fn->return_constraint, pattern, next, loc);
    if (!fn->result->placeholder() && fn->result != next)
      diagnostic(loc, "inconsistent deduced return types",
                 "E.deduction.return");
    fn->result = next;
  }
  if (fn->result->k == K::Void) {
    if (e && (!e->type || e->type->k != K::Void || fn->ctor || fn->dtor))
      diagnostic(loc, "value returned from a void function", "E.return");
  } else {
    if (!e)
      diagnostic(loc, "missing return value", "E.return");
    e = initialize_result(fn->result, e);
    if (ctx.opt.dialect.year >= 26 && fn->result->ref() &&
        binds_to_temporary(e))
      diagnostic(loc, "cannot bind returned reference to a temporary",
                 "E.return.temporary");
  }
  return ctx.make(N::Return, loc, nullptr, e ? Args{e} : Args{});
}

Expr Parser::compound(bool scope) {
  auto loc = need("{").loc;
  if (scope)
    push();
  Args children;
  while (!take("}")) {
    if (done())
      error("expected '}'");
    children.push_back(statement());
  }
  if (scope)
    leave();
  return ctx.make(N::Block, loc, nullptr, std::move(children));
}
Expr Parser::condition(Expr &trial, bool integral) {
  auto loc = peek().loc;
  Expr operand;
  if (decl_start() && !(is("(", 1) && peek(2).id() && is(")", 3) &&
                        (is(")", 4) || is(";", 4)))) {
    trial = declaration(false, false, true);
    auto holder = trial->kind == N::Block ? trial->arg() : trial;
    if (holder->kind != N::Decl)
      diagnostic(loc, "a condition must declare a variable",
                 "E.condition.variable");
    operand = ctx.use(holder->var, loc);
    if (operand->type->array())
      diagnostic(loc, "a condition cannot declare an array",
                 "E.condition.variable");
  } else
    operand = expression();
  auto value = integral ? operand : boolean(operand);
  if (integral && value->type->object())
    if (auto method =
            conversion_function(value, nullptr, false, IntegralContext::Switch))
      value = invoke(method, {}, value, loc);
  if (integral && !value->type->integral() && value->type->k != K::Enum)
    diagnostic(loc, "switch condition must be integral or enum",
               "E.condition.switch");
  if (trial && trial->kind == N::Block) {
    // [dcl.struct.bind] Conversion of the hidden decision variable must
    // happen before the first tuple accessor, including on the false path.
    auto var = ctx.variable(".decision", value->type, loc, Storage::Local);
    var->init = value;
    auto node = ctx.make(N::Decl, loc, nullptr, {value});
    node->var = var;
    trial->children.insert(trial->children.begin() + 1, node);
    value = ctx.use(var, loc);
  }
  return value;
}
Expr Parser::selection(Args &setup, bool integral) {
  if (has_init_statement(tokens, pos)) {
    if (is("using")) {
      since(23, peek().loc, "alias declaration in an init-statement");
      using_decl();
    } else if (decl_start())
      setup.push_back(declaration(false));
    else if (!take(";")) {
      setup.push_back(expression());
      need(";");
    }
  }
  Expr trial = nullptr;
  auto result = condition(trial, integral);
  if (trial)
    setup.push_back(trial);
  return result;
}
Expr Parser::statement(bool scoped) {
  Depth guard(*this);
  DeclarationAttributes prefix;
  StatementAttributes attrs;
  attributes(&prefix, &attrs);
  bool attributed =
      prefix.indeterminate || prefix.no_return || prefix.no_unique_address;
  // [stmt.label] A keyword before ':' can start a declaration, for
  // example an anonymous enum with a fixed underlying type.
  bool identifier_label = is(":", 1) && peek().id() && !keyword(peek().text);
  if (attrs.likelihood &&
      (attributed || is("using") || is("namespace") || is("static_assert") ||
       (!identifier_label && decl_start())))
    diagnostic(attrs.likelihood, "likelihood cannot apply to a declaration",
               "E.attribute.likelihood");
  if (attrs.assume && !is(";"))
    diagnostic(attrs.assume, "assume applies only to a null statement",
               "E.attribute.assume");
  if (attrs.fallthrough) {
    if (!take(";") || attributed)
      diagnostic(attrs.fallthrough,
                 "fallthrough applies only to a null statement",
                 "E.attribute.fallthrough");
    return ctx.make(N::Empty, attrs.fallthrough, nullptr, {}, "fallthrough");
  }
  if (attributed) {
    if (!decl_start())
      prefix.check();
    return declaration(false, false, false, std::move(prefix));
  }
  auto loc = peek().loc;
  if (is("consteval") && is("{", 1)) {
    immediate_block();
    return empty(loc);
  }
  if (ctx.opt.dialect.year >= 26 && is("contract_assert"))
    return assertion_statement();
  if (is("{"))
    return compound(!scoped);
  if (is("namespace")) {
    namespace_decl(false);
    return empty(loc);
  }
  if (is("try"))
    return try_block();
  if (take(";"))
    return empty(loc);
  if (take("co_return")) {
    start_coroutine(loc);
    Expr operand = nullptr;
    if (!is(";"))
      operand = is("{") ? braced() : expression();
    need(";");
    return coroutine_return(operand, loc);
  }
  if (take("return")) {
    if (constructor_handler)
      diagnostic(loc, "return in a constructor function-try-block handler",
                 "E.catch.return");
    if (fn->coroutine)
      diagnostic(loc, "return in a coroutine", "E.coroutine.return");
    fn->ordinary_return = true;
    Expr e = nullptr;
    if (!is(";"))
      e = is("{") ? braced() : expression();
    need(";");
    return return_statement(e, loc);
  }
  auto substatement = [&](bool header = true) {
    push(header);
    auto s = statement(true);
    leave();
    return s->kind == N::Block ? s : ctx.make(N::Block, s->loc, nullptr, {s});
  };
  if (take("if")) {
    bool ce = take("constexpr");
    bool reverse = take("!");
    if (ce && is("consteval"))
      diagnostic(peek().loc,
                 "cannot combine constexpr and consteval on an if statement",
                 "E.if.consteval");
    bool immediate = take("consteval");
    if (reverse && !immediate)
      error("expected consteval");
    push();
    Args setup;
    Expr cond = nullptr;
    if (immediate) {
      since(23, loc, "if consteval");
      cond = ctx.make(N::IsConstant, loc, ty[K::Bool]);
      if (reverse)
        cond = unary("!", cond, loc);
      if (!is("{"))
        error("if consteval requires a compound statement");
    } else {
      need("(");
      cond = selection(setup);
      need(")");
    }
    auto arm = [&](bool keep, bool immediate_arm) {
      if (!ce && !immediate)
        return substatement();
      auto &body = *statements;
      if (!keep && body.templated) {
        skip_statement();
        return empty(loc);
      }
      body.parent.push_back(body.region);
      body.region = body.parent.size();
      auto limit = std::exchange(body.switch_limit, switches);
      auto discarded = std::exchange(body.discarded, body.discarded || !keep);
      auto uses = std::exchange(discarded_use, discarded_use || !keep);
      auto context =
          std::exchange(body.immediate, body.immediate || immediate_arm);
      auto branch = substatement();
      // Immediate invocations normally get checked on the completed body.
      // This subtree won't be there, so check it before dropping it.
      if (!keep && !body.immediate)
        resolve_immediate(ctx, branch, fn);
      body.immediate = context;
      discarded_use = uses;
      body.discarded = discarded;
      body.switch_limit = limit;
      body.region = body.parent[body.region - 1];
      return keep ? branch : empty(loc);
    };
    bool choose = !ce || constant(ctx, cond) != 0;
    if (ce)
      cond = literal(loc, choose, K::Bool);
    auto yes = arm(choose, immediate && !reverse);
    Expr no = nullptr;
    if (take("else")) {
      if (immediate && !is("{"))
        error("else of if consteval requires a compound statement");
      no = arm(!ce || !choose, immediate && reverse);
    }
    leave();
    auto if_node = ctx.make(N::If, loc, nullptr, {cond, yes, no});
    if (immediate) {
      if_node->text = "consteval";
      if_node->bits = reverse;
    }
    if (setup.empty())
      return if_node;
    setup.push_back(if_node);
    return ctx.make(N::Block, loc, nullptr, std::move(setup));
  }
  if (is("template") && is("for", 1)) {
    since(26, loc, "expansion statement");
    pos += 2;
    return for_loop(loc, true);
  }
  if (take("for"))
    return for_loop(loc);
  if (take("while")) {
    need("(");
    push();
    Expr trial = nullptr;
    auto cond = condition(trial);
    need(")");
    ++loops;
    auto body = substatement();
    --loops;
    leave();
    return ctx.make(N::While, loc, nullptr, {cond, body, trial});
  }
  if (take("do")) {
    ++loops;
    auto body = substatement(false);
    --loops;
    need("while");
    need("(");
    auto cond = boolean(expression());
    need(")");
    need(";");
    return ctx.make(N::Do, loc, nullptr, {cond, body});
  }
  if (take("switch")) {
    need("(");
    push();
    Args setup;
    auto value = selection(setup, true);
    need(")");
    ++switches;
    auto body = substatement();
    --switches;
    check_fallthrough(body);
    leave();
    auto node = ctx.make(N::Switch, loc, nullptr, {value, body});
    if (setup.empty())
      return node;
    setup.push_back(node);
    return ctx.make(N::Block, loc, nullptr, std::move(setup));
  }
  if (is("case") || is("default")) {
    bool fallback = pop().is("default");
    if (!switches)
      diagnostic(loc, "case outside a switch");
    if (statements && switches <= statements->switch_limit)
      diagnostic(loc, "case label belongs to an outer switch", "E.jump.enter");
    uint64_t value = fallback ? 0 : constant(ctx, expression(2));
    need(":");
    auto child = is("}") ? empty(loc) : statement();
    auto n =
        ctx.make(N::Case, loc, nullptr, {child}, fallback ? "default" : "case");
    n->bits = value;
    return n;
  }
  if (take("break")) {
    if (!loops && !switches)
      diagnostic(loc, "break outside a loop or switch");
    need(";");
    return ctx.make(N::Break, loc);
  }
  if (take("continue")) {
    if (!loops)
      diagnostic(loc, "continue outside a loop");
    need(";");
    return ctx.make(N::Continue, loc);
  }
  if (take("goto")) {
    auto label = identifier();
    need(";");
    auto node = ctx.make(N::Goto, loc, nullptr, {}, label.text);
    if (statements)
      statements->jumps.emplace_back(node, statements->region);
    return node;
  }
  if (identifier_label) {
    string label = identifier().text;
    need(":");
    auto node = ctx.make(N::Label, loc, nullptr,
                         {is("}") ? empty(loc) : statement()}, label);
    if (statements)
      statements->jumps.emplace_back(node, statements->region);
    return node;
  }
  if (is("static_assert")) {
    parse_static_assert();
    return empty(loc);
  }
  if (is("using")) {
    using_decl();
    return empty(loc);
  }
  if (decl_start())
    return declaration(false);
  auto e = expression();
  need(";");
  if (!e->type)
    diagnostic(loc, "unresolved expression");
  return e;
}
// [stmt.ranged] Ordinary parsing and substitution of an imported body
// must perform the same searches, including for a specialization that
// has so far only appeared behind a reference.
Parser::RangeLoop Parser::range_loop(Expr source, Expr init, const Loc &loc) {
  auto type = source->type;
  if (!type || type->k == K::Void)
    diagnostic(loc, "invalid range initializer");
  complete_class(type, loc);
  if (type->aggregate() && type->incomplete())
    diagnostic(loc, "range has incomplete type '" + type->name + "'",
               "E.type.incomplete");
  Args declarations;
  if (init)
    declarations.push_back(init);
  bool fixed = definition_epoch() && fixed_argument(source);
  auto local = [&](const string &name, Ty t, Expr value) {
    auto *var = ctx.variable(name, t, loc, Storage::Local);
    var->nondependent_type = fixed;
    var->init = copy_initialize(t, value);
    auto decl = ctx.make(N::Decl, loc, nullptr, {var->init});
    decl->var = var;
    declarations.push_back(decl);
    return ctx.use(var, loc);
  };
  auto seq = local(".range", ty.ref(type, !source->lvalue), source);
  Expr begin, end;
  if (type->array()) {
    begin = decay(seq);
    end = binary("+", begin, literal(loc, type->count), loc);
  } else if (type->object() && member_owner(type->record, "begin", loc) &&
             member_owner(type->record, "end", loc)) {
    begin = call(member(seq, "begin", loc, false), {}, loc);
    end = call(member(seq, "end", loc, false), {}, loc);
  } else {
    // Only ADL participates here, also for enumerations and pointers.
    auto find = [&](const string &name) {
      auto set = argument_lookup(name, {seq}, loc);
      auto fn = resolve(set, {seq}, nullptr, loc, name);
      return invoke(fn, {seq}, nullptr, loc);
    };
    begin = find("begin");
    end = find("end");
  }
  auto iterator = local(".begin", ty.decay(begin->type), begin);
  auto stop = local(".end", ty.decay(end->type), end);
  return {
      ctx.make(N::Block, loc, nullptr, std::move(declarations), "declarations"),
      boolean(binary("!=", iterator, stop, loc)), unary("++", iterator, loc),
      unary("*", iterator, loc)};
}
Expr Parser::for_loop(Loc loc, bool expansion) {
  need("(");
  push();
  Expr init = nullptr, cond = nullptr, step = nullptr, binding = nullptr;
  auto range_declaration = [&] {
    return decl_start() && !has_init_statement(tokens, pos);
  };
  bool range = range_declaration();
  if (!range) {
    if (is("using")) {
      since(23, peek().loc, "alias declaration in an init-statement");
      using_decl();
    } else if (decl_start())
      init = declaration(false);
    else if (!take(";")) {
      init = expression();
      need(";");
    }
    range = range_declaration();
  }
  if (expansion && !range)
    diagnostic(loc, "expansion statement requires a range declaration",
               "E.expansion.declaration");
  if (range) {
    Spec spec;
    attributes(&spec.attrs);
    spec.attrs.check(DeclTarget::Automatic);
    auto base = specifiers(spec);
    auto begin_decl = pos;
    Declarator d;
    Tokens names;
    d.type = pointer_ops(base);
    if (is("["))
      names = binding_names();
    else {
      pos = begin_decl;
      d = declarator(base);
      d.attrs.check(DeclTarget::Automatic);
    }
    need(":");
    if (expansion) {
      auto statement = expansion_statement(loc, init, spec, d, names);
      leave();
      return statement;
    }
    auto source = is("{") ? braced() : expression();
    if (source->kind == N::Init && !source->type) {
      auto list = deduce(ty[K::Auto], source, source->loc);
      source = initialize(list, source);
    }
    auto loop = range_loop(source, init, loc);
    init = loop.declarations;
    cond = loop.condition;
    step = loop.step;
    auto element = loop.element;
    if (!names.empty())
      binding = decompose(names, d.type, spec, element, false);
    else {
      Ty deduced = deduce(d.type, element, loc);
      constrain_deduction(spec.type_constraint, d.type, deduced, d.loc);
      auto *var = ctx.variable(d.name, deduced, loc, Storage::Local);
      var->init = initialize(deduced, element);
      binding = ctx.make(N::Decl, loc, nullptr, {var->init});
      binding->var = var;
      binding->var->indeterminate =
          spec.attrs.indeterminate || d.attrs.indeterminate;
      declare(binding->var);
    }
  }
  Expr trial = nullptr;
  if (!range) {
    if (!is(";"))
      cond = condition(trial);
    need(";");
    if (!is(")"))
      step = expression();
  }
  need(")");
  ++loops;
  // [basic.scope.block] The outermost loop body cannot redeclare a
  // name from the header unless the declaration is name-independent.
  push(true);
  auto body = statement(true);
  leave();
  --loops;
  if (binding)
    body = ctx.make(N::Block, body->loc, nullptr, {binding, body});
  else if (body->kind != N::Block)
    body = ctx.make(N::Block, body->loc, nullptr, {body});
  leave();
  return ctx.make(N::For, loc, nullptr, {init, cond, step, body, trial});
}
} // namespace cf::front
