#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
// [class.mem.general] Keep the brace-or-equal-initializer until the
// surrounding class is complete. Skip balanced subexpressions, including
// lambda bodies, without instantiating names in their operands.
void Parser::save_member_default(Variable *field, bool equal) {
  auto start = pos - size_t(equal);
  if (is("{"))
    group("{", "}");
  else {
    int angles = 0;
    auto expression_start = pos;
    while (!done() && !is(";") && !is("}") && (angles || !is(","))) {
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
    if (pos == expression_start)
      diagnostic(field->loc, "expected member initializer", "E.init.member");
  }
  field->pending_default = true;
  ctx.member_initializers.emplace(
      field, DelayedBody{Tokens(tokens.begin() + start, tokens.begin() + pos),
                         {},
                         ns,
                         owner,
                         template_depth});
}

Expr Parser::member_default(Variable *field) {
  if (!field->pending_default)
    return field->init;
  auto &saved = ctx.member_initializers.at(field);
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
         (ctor.method->defaulted && !ctor.method->explicit_noexcept)) &&
        can_throw(field->init)) {
      ctor.no_throw = false;
      if (ctor.method)
        ctor.method->no_throw = false;
    }
  } catch (const Error &) {
    saved.evaluating = false;
    throw;
  }
  ctx.member_initializers.erase(field);
  return field->init;
}

// [except.spec] A query for the implicit exception specification can
// require an initializer even in the absence of an object definition.
void Parser::default_exceptions(Record &record) {
  std::unordered_set<Record *> seen;
  auto check = [&](auto &recurse, Record &r) -> void {
    auto &ctor = r.default_ctor;
    if (!seen.insert(&r).second || ctor.deleted || !ctor.no_throw ||
        (ctor.method &&
         (!ctor.method->defaulted || ctor.method->explicit_noexcept)))
      return;
    for (auto field : r.fields) {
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
