#include "front/immediate.hpp"
#include "front/lower.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// [dcl.contract.func] Parameters and the result binding may be renamed.
// Keep member names and qualified names distinct from local identifiers.
string identity(const Tokens &predicate, const Vars &params,
                const Token &result) {
  string key;
  bool member = false;
  for (auto &t : predicate) {
    string name = t.text;
    if (!member && t.id()) {
      if (result.id() && result.text == t.text)
        name = "$result";
      else
        for (size_t i = 0; i < params.size(); ++i)
          if (params[i]->name == t.text) {
            name = "$" + to_string(i);
            break;
          }
    }
    key += to_string(name.size()) + "#" + name;
    member = t.is(".") || t.is("->") || t.is("::");
  }
  return key;
}
bool nonconst_parameter(Variable *v) {
  return !v->type->ref() && !v->type->is_const;
}

// Equal token sequences can resolve to different declarations. In
// particular, a declaration introduced in a nearer namespace between
// two declarations of the function can hide an earlier global.
bool same_bindings(Expr a, Expr b) {
  if (!a || !b)
    return a == b;
  if (a->kind != b->kind || a->children.size() != b->children.size())
    return false;
  if (a->kind == N::Name &&
      (a->var->storage == Storage::Global ||
       b->var->storage == Storage::Global) &&
      a->var != b->var)
    return false;
  if (a->fn != b->fn)
    return false;
  for (size_t i = 0; i < a->children.size(); ++i)
    if (!same_bindings(a->arg(i), b->arg(i)))
      return false;
  return true;
}
} // namespace

bool Function::has_postconditions() const {
  return contracts && std::ranges::any_of(contracts->list, [](auto &c) {
           return c.assertion->bits == int(ContractKind::Post);
         });
}

// [expr.prim.id.unqual] Add const to the expression, leaving the
// declaration intact for decltype(id). Pointees retain their qualifiers.
Expr Parser::id_expression(Variable *v, const Loc &loc) {
  auto e = ctx.use(v, loc);
  if (v == self)
    e->lvalue = false;
  if (!in_contract && !(owner && owner->contract_scope &&
                        v->storage == Storage::Global && !v->block_static))
    return e;
  if (v == self) {
    auto t = e->type->elem;
    e->type = ty.ptr(ty.qualify(t, true, t->is_volatile));
  } else if (e->type->k != K::Fn)
    e->type = ty.qualify(e->type, true, e->type->is_volatile);
  return e;
}

void Parser::predicate(Expr assertion) {
  in_contract = true;
  if (done())
    diagnostic(assertion->loc, "empty contract predicate",
               "E.contract.predicate");
  // A conditional-expression permits assignments only inside its
  // operands. Parentheses can also enclose the full expression grammar.
  auto value = expression(3);
  if (is("?")) {
    auto loc = pop().loc;
    auto yes = expression();
    need(":");
    value = conditional(value, yes, expression(2), loc);
  }
  if (!done())
    diagnostic(peek().loc,
               "expected a conditional-expression in contract assertion",
               "E.contract.predicate");
  assertion->children = {boolean(value)};
  if (ctx.opt.contracts != ContractMode::Ignore)
    ctx.exceptions = true;
}

Expr Parser::assertion_statement() {
  auto loc = need("contract_assert").loc;
  attributes();
  auto code = group("(", ")");
  need(";");
  auto e = ctx.make(N::Contract, loc, nullptr, {}, render(code, true));
  e->bits = int(ContractKind::Assert);
  Parser p(ctx, std::move(code));
  p.scopes = scopes;
  p.push();
  p.fn = fn;
  p.owner = owner;
  p.friend_class = friend_class;
  p.self = self;
  p.ns = ns;
  p.template_depth = template_depth;
  p.handler_depth = handler_depth;
  p.predicate(e);
  return e;
}

ContractSet *Parser::read_contracts(const Function &f) {
  if (!is("pre") && !is("post"))
    return nullptr;
  since(26, peek().loc, "function contract specifiers");
  auto &set = ctx.contracts.emplace_back();
  set.parameters = f.params;
  set.self = f.implicit_object() ? self : nullptr;
  for (auto v : f.params)
    set.mutable_parameter.push_back(nonconst_parameter(v));
  set.scope = {
      {}, scopes, ns, f.owner ? f.owner : friend_class, template_depth};
  if (!f.owner && !friend_class && f.name.contains("::")) {
    auto declared = scope_of(f.name);
    if (ctx.namespaces.contains(declared))
      set.scope.ns = declared;
  }
  while (is("pre") || is("post")) {
    auto kind = pop();
    attributes();
    auto code = group("(", ")");
    Token result;
    if (kind.is("post") && !code.empty() && code.front().id() &&
        code.size() > 1 &&
        (code[1].is(":") ||
         (code.size() > 2 && code[1].is("[") && code[2].is("[")))) {
      Parser p(ctx, code);
      result = p.identifier();
      p.attributes();
      p.need(":");
      if (result.text != "_" &&
          (scopes.back().vars.contains(result.text) ||
           (f.owner && f.owner->lambda && f.owner->field(result.text))))
        diagnostic(result.loc,
                   "result binding conflicts with '" + result.text + "'",
                   "E.contract.result");
      code.erase(code.begin(), code.begin() + p.pos);
    }
    auto node =
        ctx.make(N::Contract, kind.loc, nullptr, {}, render(code, true));
    node->bits = int(kind.is("post") ? ContractKind::Post : ContractKind::Pre);
    auto key = identity(code, set.parameters, result);
    set.list.push_back(
        {node, std::move(code), std::move(result), std::move(key)});
  }
  return &set;
}

void Parser::merge_contracts(Function &declaration, const Function &previous) {
  auto first = previous.contracts;
  if (auto current = declaration.contracts) {
    if (first && !declaration.instantiated &&
        (!current->scope.owner || current->scope.owner->complete))
      check_contracts(declaration);
    auto same = [](const Contract &a, const Contract &b) {
      return a.assertion->bits == b.assertion->bits &&
             a.result.id() == b.result.id() && a.identity == b.identity &&
             (a.assertion->children.empty() || b.assertion->children.empty() ||
              same_bindings(a.assertion, b.assertion));
    };
    if (!first || !std::ranges::equal(first->list, current->list, same))
      diagnostic(current->list.front().assertion->loc,
                 "contract specifiers differ from the first declaration of '" +
                     declaration.name + "'",
                 "E.contract.redeclaration");
  }
  declaration.contracts = first;
  if (!first)
    return;
  for (size_t i = 0; i < declaration.params.size(); ++i)
    if (nonconst_parameter(declaration.params[i]))
      first->mutable_parameter[i] = true;
  check_post_parameters(declaration);
}

void Parser::check_post_parameters(const Function &f) {
  auto &set = *f.contracts;
  auto check = [&](auto &&visit, Expr e, bool discard = false) -> void {
    if (!e)
      return;
    if (e->kind == N::Name && (!discard || discarded_read(e))) {
      auto it = std::ranges::find(set.parameters, e->var);
      if (it != set.parameters.end() && f.coroutine && !e->var->type->ref())
        diagnostic(e->loc,
                   "coroutine postcondition uses a non-reference parameter",
                   "E.contract.parameter");
      if (it != set.parameters.end() &&
          set.mutable_parameter[it - set.parameters.begin()])
        diagnostic(e->loc,
                   "postcondition requires parameter '" + e->var->name +
                       "' to be const on every declaration",
                   "E.contract.parameter");
    }
    if (e->kind == N::Cast && e->type->k == K::Void)
      return visit(visit, e->arg(), true);
    if (e->kind == N::Binary && e->text == ",") {
      visit(visit, e->arg(), true);
      return visit(visit, e->arg(1), discard);
    }
    if (discard && e->kind == N::Conditional && (e->lvalue || e->xvalue)) {
      visit(visit, e->arg());
      visit(visit, e->arg(1), true);
      return visit(visit, e->arg(2), true);
    }
    for (auto child : e->children)
      visit(visit, child, discard && e->kind == N::Field);
  };
  for (auto &c : set.list)
    if (c.assertion->bits == int(ContractKind::Post))
      check(check, c.assertion);
}

void Parser::check_contracts(Function &f) {
  if (!f.contracts)
    return;
  auto &set = *f.contracts;
  auto &saved = set.scope;
  if (saved.evaluating || (saved.owner && !saved.owner->complete))
    return;
  saved.evaluating = true;
  try {
    for (auto &c : set.list) {
      auto e = c.assertion;
      if (!e->children.empty())
        continue;
      Parser p(ctx, c.predicate);
      p.scopes = saved.scopes;
      p.push();
      p.ns = saved.ns;
      p.owner = saved.owner;
      p.template_depth = std::max(saved.depth, template_depth);
      p.fn = &f;
      p.self = set.self;
      if (c.result.id()) {
        if (f.result->placeholder())
          continue;
        if (f.result->k == K::Void)
          diagnostic(c.result.loc, "cannot bind the result of a void function",
                     "E.contract.result");
        e->var =
            ctx.variable(c.result.text, f.result, c.result.loc, Storage::Local);
        p.declare(e->var);
      }
      if (f.pattern &&
          std::ranges::any_of(f.pattern->params, &TemplateParam::pack))
        p.expand_packs();
      p.predicate(e);
      resolve_immediate(ctx, e, &f);
    }
    check_post_parameters(f);
  } catch (...) {
    saved.evaluating = false;
    throw;
  }
  saved.evaluating = false;
}
} // namespace cf::front
