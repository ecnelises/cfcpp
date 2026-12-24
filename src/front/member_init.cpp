#include "front/diagnostic.hpp"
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

Expr Parser::parameter_default(Variable *v, const Loc &use) {
  if (v->init)
    return v->init;
  auto parse = [&](Parser &parser) {
    auto value = parser.initialize(
        v->type, parser.is("{") ? parser.braced() : parser.expression(2));
    // [dcl.fct.default] sizeof and decltype have already discarded
    // their operands. A remaining use of a parameter is evaluated.
    auto check = [&](auto &&visit, Expr e) -> void {
      if (!e)
        return;
      if (e->kind == N::Name && e->var && e->var->storage == Storage::Parameter)
        diagnostic(e->loc,
                   "parameter '" + e->var->name +
                       "' used in a default argument",
                   "E.param.default");
      for (auto child : e->children)
        visit(visit, child);
    };
    check(check, value);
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
        (!ctor.method->defaulted || ctor.method->explicit_noexcept)) {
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
