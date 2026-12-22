#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
bool substitution_failure(const Error &e) {
  return e.code == "E.sema" || e.code == "E.trait" || e.code == "E.template" ||
         e.code == "E.template.disabled" || e.code.starts_with("E.type.") ||
         e.code.starts_with("E.lookup.") || e.code.starts_with("E.overload.") ||
         e.code == "E.init.aggregate" || e.code == "E.ctor.deleted" ||
         e.code.starts_with("E.dtor.") || e.code.starts_with("E.member.") ||
         e.code == "E.compare.operands" || e.code == "E.compare.equality";
}
} // namespace
Tokens Parser::requires_clause() {
  need("requires");
  size_t start = pos;
  do {
    if (is("("))
      group("(", ")");
    else if (take("requires")) {
      if (is("("))
        group("(", ")");
      group("{", "}");
    } else {
      if (is("true") || is("false"))
        pop();
      else {
        qualified_id();
        if (is("<"))
          template_args();
      }
    }
  } while (take("&&") || take("||"));
  return Tokens(tokens.begin() + start, tokens.begin() + pos);
}
void Parser::add_constraint(Template &def, Tokens predicate) {
  if (!def.constraint.empty())
    def.constraint.push_back({Kind::Punct, "&&", def.loc});
  def.constraint.push_back({Kind::Punct, "(", def.loc});
  def.constraint.insert(def.constraint.end(), predicate.begin(),
                        predicate.end());
  def.constraint.push_back({Kind::Punct, ")", def.loc});
}
bool Parser::satisfies(const Template &def) {
  Parser p(ctx, def.constraint);
  p.scopes = def.environment;
  p.scopes.push_back(scopes.back());
  p.ns = def.scope;
  p.owner = def.friend_class ? def.friend_class : def.owner;
  p.template_depth = template_depth;
  p.expand_packs();
  try {
    auto condition = p.expression();
    if (!p.done())
      p.error("unexpected tokens in constraint");
    if (!condition->type || condition->type->k != K::Bool)
      diagnostic(condition->loc, "constraint expression must be of type bool",
                 "E.constraint.type");
    return constant(ctx, condition);
  } catch (const Error &e) {
    if (substitution_failure(e))
      return false;
    throw;
  }
}
bool Parser::can_throw(Expr e) const {
  if (!e)
    return false;
  if (e->kind == N::Throw || e->kind == N::New ||
      (e->kind == N::Indirect &&
       !(e->arg()->type->k == K::Fn ? e->arg()->type : e->arg()->type->elem)
            ->no_throw) ||
      (e->kind == N::Cast && e->text == "dynamic" && !e->type->ptr()))
    return true;
  if (e->kind == N::Delete && e->text != "storage" &&
      !destruction_of(e->arg()->type->elem).no_throw)
    return true;
  if (e->type && e->type->object() && !e->lvalue && !e->xvalue &&
      !destruction_of(e->type).no_throw)
    return true;
  if ((e->kind == N::Call || e->kind == N::Construct) && e->fn &&
      !e->fn->no_throw)
    return true;
  for (auto child : e->children)
    if (can_throw(child))
      return true;
  return false;
}
bool Parser::requirements() {
  if (take("(")) {
    bool variadic = false;
    for (auto v : parameters(variadic)) {
      if (v->init)
        diagnostic(v->loc,
                   "requirement parameter cannot have a default argument",
                   "E.constraint.param");
      declare(v);
    }
    if (variadic)
      error("ellipsis cannot terminate a requirement parameter list");
  }
  need("{");
  if (is("}"))
    error("empty requirement body");
  while (!take("}")) {
    if (take("typename")) {
      type_id();
    } else if (take("requires")) {
      auto value = expression();
      if (!constant(ctx, boolean(value)))
        return false;
    } else {
      bool compound = take("{");
      ++unevaluated;
      auto e = expression();
      --unevaluated;
      if (compound) {
        need("}");
        if (take("noexcept") && can_throw(e))
          return false;
        if (take("->")) {
          auto loc = peek().loc;
          auto name = qualified_id();
          Ty result =
              e->lvalue || e->xvalue ? ty.ref(e->type, e->xvalue) : e->type;
          string key = "__cf_constraint_" + to_string(ctx.unique++);
          scopes.back().names[key] = result;
          Token first{Kind::Id, key, loc};
          if (is("<"))
            tokens.insert(tokens.begin() + pos + 1,
                          {first, {Kind::Punct, ",", loc}});
          else
            tokens.insert(
                tokens.begin() + pos,
                {{Kind::Punct, "<", loc}, first, {Kind::Punct, ">", loc}});
          auto condition = named(name, loc);
          if (!constant(ctx, boolean(condition)))
            return false;
        }
      }
    }
    need(";");
  }
  return true;
}
Expr Parser::requires_expression() {
  auto loc = need("requires").loc;
  auto begin = pos;
  if (is("("))
    group("(", ")");
  group("{", "}");
  Parser p(ctx, Tokens(tokens.begin() + begin, tokens.begin() + pos));
  p.scopes = scopes;
  p.push();
  p.ns = ns;
  p.fn = fn;
  p.self = self;
  p.owner = friend_class ? friend_class : owner;
  p.template_depth = template_depth;
  try {
    return literal(loc, p.requirements(), K::Bool);
  } catch (const Error &e) {
    if (template_depth && substitution_failure(e))
      return literal(loc, 0, K::Bool);
    throw;
  }
}
} // namespace cf::front
