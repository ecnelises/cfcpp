#include "front/constraints.hpp"
#include "front/dependent.hpp"
#include "front/diagnostic.hpp"
#include "front/parser.hpp"
#include "front/type_intrinsic.hpp"
#include <algorithm>

namespace cf::front {
namespace {
bool substitution_failure(const Error &e) {
  // The expression in a template argument can fail constant evaluation
  // in a dependent requirement. Its constexpr call trace is diagnostic
  // context, not an error in a separately instantiated function body.
  if (e.code == "E.constexpr" || e.code == "E.template.deduction" ||
      e.code == "E.subscript.arity")
    return true;
  return invalid_signature(e);
}

// [expr.prim.req.compound, temp.param] A type-constraint prepends one
// implicit argument to the explicit list, which can be empty after
// expanding a pack. Only insert a comma before an existing argument.
void insert_constraint_argument(Tokens &tokens, size_t pos, Tokens argument) {
  auto loc = argument.front().loc;
  if (pos < tokens.size() && tokens[pos].is("<")) {
    ++pos;
    if (pos == tokens.size() || !tokens[pos].is(">"))
      argument.push_back({Kind::Punct, ",", loc});
  } else {
    argument.insert(argument.begin(), {Kind::Punct, "<", loc});
    argument.push_back({Kind::Punct, ">", loc});
  }
  tokens.insert(tokens.begin() + pos, argument.begin(), argument.end());
}
} // namespace

// [temp.concept] The prototype parameter must be a type parameter.
// A type parameter pack is allowed here.
bool type_concept_head(std::span<const TemplateParam> head) {
  return !head.empty() && head.front().type && !head.front().template_params;
}

bool Parser::concept_name(const string &spelling) const {
  // The template parameter scanner also passes type-constraints here
  // before qualified_id has resolved their namespace qualifiers.
  string resolved;
  if ((fn || !ctx.namespace_alias.empty() || !ctx.namespace_uses.empty()) &&
      spelling.contains("::") && !spelling.contains('<')) {
    size_t start = spelling.starts_with("::") ? 2 : 0;
    resolved = spelling.substr(0, start);
    for (;;) {
      auto end = spelling.find("::", start);
      resolved.append(spelling, start, end - start);
      if (end == string::npos)
        break;
      if (auto target = namespace_target(resolved))
        resolved = "::" + *target;
      resolved += "::";
      start = end + 2;
    }
  }
  const auto &name = resolved.empty() ? spelling : resolved;
  auto type_concept = [](const Template *def) {
    return def && def->is_concept && type_concept_head(def->params);
  };
  // [basic.lookup.unqual] A closer declaration can hide an outer concept.
  // Respect the same stopping points when parsing a type-constraint as
  // when deciding whether the token starts a type-id.
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
    if (auto t = it->names.find(name); t != it->names.end())
      return type_concept(t->second->deduction);
    if (it->vars.contains(name) || it->block_functions.contains(name) ||
        it->using_functions.contains(name))
      return false;
  }
  if (implicit_field(name, is("<")))
    return false;
  for (auto &path : paths(name, is("<"))) {
    if (ctx.names.contains(path) || ctx.globals.contains(path) ||
        (ctx.overloads.contains(path) && !visible_functions(path).empty()))
      return false;
    if (auto found = ctx.generic.find(path); found != ctx.generic.end())
      for (auto candidate : found->second)
        if (!candidate->hidden_friend() && !later_member(candidate))
          return type_concept(candidate);
  }
  return false;
}

Tokens Parser::applied_constraint(Tokens prefix, Tokens arg, bool pack) {
  auto loc = arg.front().loc;
  auto angle = std::ranges::find(prefix, "<", &Token::text);
  insert_constraint_argument(prefix, size_t(angle - prefix.begin()),
                             std::move(arg));
  if (pack) {
    prefix.insert(prefix.begin(), {Kind::Punct, "(", loc});
    prefix.insert(prefix.end(), {{Kind::Punct, "&&", loc},
                                 {Kind::Punct, "...", loc},
                                 {Kind::Punct, ")", loc}});
  }
  return prefix;
}

Tokens Parser::applied_constraint(Tokens prefix, const Token &param,
                                  bool pack) {
  return applied_constraint(std::move(prefix), Tokens{param}, pack);
}

// The replacement for auto excludes the explicit declarator. Only an
// unqualified forwarding reference can deduce an lvalue reference here.
Ty Parser::placeholder_argument(Ty pattern, Ty type) {
  if (!pattern->placeholder() || pattern == ty.decltype_auto ||
      (pattern->k == K::RRef && pattern->elem == ty[K::Auto] &&
       type->k == K::Ref))
    return type;
  while (pattern->k != K::Auto) {
    pattern = pattern->elem;
    type = type->elem;
  }
  return ty.qualify(type->plain, type->is_const && !pattern->is_const,
                    type->is_volatile && !pattern->is_volatile);
}

void Parser::check_placeholder(Ty &replacement, Ty pattern, Ty type,
                               const Loc &loc) {
  auto argument = placeholder_argument(pattern, type);
  if (replacement && replacement != argument)
    diagnostic(loc, "inconsistent placeholder deduction in declaration",
               "E.deduction.declaration");
  replacement = argument;
}

void Parser::constrain_deduction(const Tokens &prefix, Ty pattern, Ty type,
                                 Loc loc) {
  if (prefix.empty())
    return;
  type = placeholder_argument(pattern, type);
  Token param{Kind::Id, "__cf_placeholder_" + to_string(ctx.unique++), loc};
  auto predicate = applied_constraint(prefix, param, false);
  push();
  scopes.back().names[param.text] = type;
  bool satisfied = constraint_expression(predicate);
  leave();
  if (!satisfied)
    diagnostic(loc,
               "deduced type '" + type->name + "' does not satisfy '" +
                   render(prefix, true) + "'",
               "E.constraint.placeholder");
}

// [over.match.viable] Check in the declaration context, with the
// parameter and implicit object bindings saved before leaving that scope.
bool Parser::eligible(Function *method) {
  if (!method->constrained || !method->owner)
    return true;
  if (method->constraint_satisfied)
    return *method->constraint_satisfied;
  auto pos = ctx.member_constraints.find(method);
  if (pos == ctx.member_constraints.end())
    return true;
  auto &entry = pos->second;
  auto &saved = entry.clause;
  if (saved.evaluating)
    diagnostic(method->loc, "satisfaction of constraint depends on itself",
               "E.constraint.recursive");
  Parser p(ctx, saved.tokens);
  p.ns = saved.ns;
  p.owner = saved.owner;
  p.scopes = saved.scopes;
  p.self = entry.self;
  p.template_depth = std::max(saved.depth, template_depth);
  saved.evaluating = true;
  try {
    if (!saved.semantic_body)
      p.expand_packs();
    method->constraint_satisfied =
        saved.semantic_body
            ? p.satisfies_pattern(*saved.semantic_def, *saved.semantic_body,
                                  saved.owner)
            : p.constraint_expression(p.tokens);
  } catch (const Error &error) {
    saved.evaluating = false;
    if (error.code == "E.template.pack" && p.template_depth) {
      method->constraint_satisfied = false;
      return false;
    }
    throw;
  }
  saved.evaluating = false;
  return *method->constraint_satisfied;
}

bool Parser::is_noexcept(Function *method) {
  // An unevaluated call can query a defaulted constructor before any
  // trait or object definition has requested its subobject initializers.
  if (method->ctor && method->defaulted_first() && !method->explicit_noexcept &&
      method->owner->complete && method->owner->default_ctor.method == method)
    default_exceptions(*method->owner);
  // A defaulted transfer can inherit a pending exception condition
  // through one or more subobjects. Resolve those calls in an unevaluated
  // context and refresh the result without instantiating their bodies.
  if (method->defaulted_first() && !method->explicit_noexcept &&
      !method->no_throw && !method->is_deleted && transfer_member(*method) &&
      method->owner->complete) {
    auto plan = declared_transfer(*method);
    if (!plan.no_throw && !plan.deleted) {
      Parser probe(ctx, {});
      probe.unevaluated = 1;
      probe.template_depth = template_depth;
      probe.require_transfer_parts(method->owner->type, !method->ctor, plan,
                                   method->loc, nullptr);
      plan = declared_transfer(*method);
    }
    method->no_throw = plan.no_throw;
  }
  auto pos = ctx.exception_conditions.find(method);
  if (pos == ctx.exception_conditions.end())
    return method->no_throw;
  auto &entry = pos->second;
  auto &saved = entry.expression;
  if (saved.evaluating)
    diagnostic(method->loc, "exception specification depends on itself",
               "E.noexcept.recursive");
  Parser condition(ctx, saved.tokens);
  condition.ns = saved.ns;
  condition.owner = saved.owner;
  condition.friend_class = entry.friend_class;
  condition.scopes = saved.scopes;
  condition.self = entry.self;
  condition.template_depth = std::max(saved.depth, template_depth);
  saved.evaluating = true;
  try {
    auto evaluate = [&] {
      if (!saved.semantic_body)
        return condition.expression();
      ValueSubstitution env{ctx, *saved.semantic_def, condition.scopes.back(),
                            entry.self, saved.owner};
      // Parameter scope includes the noexcept-specifier. Use the same
      // positional bindings and packs as a trailing constraint.
      FunctionBindings args(ctx, *method, env.definition, env.scope);
      env.parameters = &args.parameters;
      env.arguments = &args;
      return env.expression(*saved.semantic_body);
    };
    auto expr = evaluate();
    method->no_throw = condition.constant_condition(expr);
    if (!condition.done())
      condition.error("trailing tokens in exception specification");
  } catch (const Error &) {
    saved.evaluating = false;
    throw;
  }
  if (method->owner && method->owner->default_ctor.method == method)
    method->owner->default_ctor.no_throw = method->no_throw;
  ctx.exception_conditions.erase(method);
  return method->no_throw;
}

Tokens Parser::requires_clause() {
  need("requires");
  size_t start = pos;
  do {
    if (is("("))
      group("(", ")");
    else if ((type_predicate(peek().text) || is("__builtin_cfcpp_trait")) &&
             is("(", 1)) {
      // This primary expression has type-id operands. Save the entire
      // query without resolving a dependent type before substitution.
      pop();
      group("(", ")");
    } else if (take("requires")) {
      if (is("("))
        group("(", ")");
      group("{", "}");
    } else {
      if (is("true") || is("false"))
        pop();
      else {
        // Record the syntax only. Resolving a qualifier such as
        // Predicate<T>::value would instantiate it before T is bound.
        take("::");
        do {
          take("template");
          if (take("decltype"))
            group("(", ")");
          else if (is("[:"))
            group("[:", ":]");
          else
            identifier();
          if (is("<"))
            template_args();
        } while (take("::"));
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
// [temp.constr.atomic] A cycle in satisfaction is an error, even when
// discovered while substituting a requirement. Include the template
// identity so overloads and distinct specializations can call each other.
bool Parser::check_constraint(const Template *pattern, string_view key) {
  SemanticEvent decision(ctx, "constraint.check", "temp.constr.decl",
                         peek().loc, pattern, true);
  auto &stack = ctx.active_constraints;
  auto item = std::pair{pattern, key};
  // add_constraint groups each part with synthetic parentheses.
  size_t first = 0;
  while (is("(", first))
    ++first;
  if (auto cycle = std::ranges::find(stack, item, &ActiveConstraint::identity);
      cycle != stack.end()) {
    Error e{peek(first).loc, "satisfaction of constraint depends on itself",
            "E.constraint.recursive"};
    for (auto it = cycle; it != stack.end(); ++it) {
      auto [decl, name] = it->identity;
      if (!decl)
        name = name.substr(0, name.find('@'));
      e.notes.emplace_back(it->loc, "while checking constraints of '" +
                                        string(name) + "'");
    }
    decision.reject(e);
    throw e;
  }
  stack.push_back({item, peek(first).loc});
  struct Leave {
    Context &ctx;
    ~Leave() { ctx.active_constraints.pop_back(); }
  } leave{ctx};
  try {
    return decision.satisfied(constraint_expression(tokens));
  } catch (const Error &error) {
    decision.reject(error);
    throw;
  }
}
bool Parser::satisfies_pattern(const Template &def,
                               const DependentValue &constraint,
                               Record *member_owner) {
  auto eval = [&](auto &&visit, const DependentValue &v,
                  const Scope &scope) -> bool {
    bool fold = ctx.opt.dialect.year >= 26 && v.op == "fold" && v.expansion &&
                (v.fold_op == "&&" || v.fold_op == "||");
    bool is_all = fold ? v.fold_op == "&&" : v.op == "&&" && v.left && v.right;
    bool is_any = fold ? v.fold_op == "||" : v.op == "||" && v.left && v.right;
    bool atom = !is_all && !is_any;
    SemanticEvent part(ctx,
                       atom     ? "constraint.atom"
                       : is_all ? "constraint.all"
                                : "constraint.any",
                       fold   ? "temp.constr.fold"
                       : atom ? "temp.constr.atomic"
                              : "temp.constr.op",
                       v.loc);
    if (!atom && !fold) {
      if (part)
        part.row()["operands"] = 2u;
      if (visit(visit, *v.left, scope) != is_all) {
        if (part)
          part.row()["skipped"] = 1u;
        return part.satisfied(!is_all);
      }
      return part.satisfied(visit(visit, *v.right, scope));
    }
    if (fold) {
      // [temp.constr.normal] A binary fold has a separate constraint
      // before or after the pack. Its source position determines which
      // part, if any, is skipped.
      if (v.right && !v.fold_right && visit(visit, *v.right, scope) != is_all)
        return part.satisfied(!is_all);
      auto expanded = [&]() -> bool {
        auto &packs = *v.expansion;
        size_t count;
        try {
          count = packs.width(def, scope, v.loc);
        } catch (const Error &e) {
          if (e.code == "E.template.pack")
            return false;
          throw;
        }
        if (part)
          part.row()["operands"] = unsigned(count) + unsigned(bool(v.right));
        // [temp.constr.fold] Substitute one element at a time, in
        // increasing order. A failed substitution affects only its atom.
        Scope element = scope;
        for (size_t i = 0; i < count; ++i) {
          packs.select(def, element, i, v.loc);
          if (visit(visit, *v.left, element) != is_all) {
            if (part)
              part.row()["skipped"] =
                  unsigned(count - i - 1) + unsigned(v.right && v.fold_right);
            return !is_all;
          }
        }
        return is_all;
      };
      bool result = expanded();
      if (result == is_all && v.right && v.fold_right)
        result = visit(visit, *v.right, scope);
      return part.satisfied(result);
    }
    try {
      // A constraint defined in a class can use an earlier static member.
      // Substitute in that specialization, independent of the call site.
      auto value = require_input(v.substitute(
          ValueSubstitution{ctx, def, scope, nullptr, member_owner}));
      if (!value->type || value->type->k != K::Bool)
        diagnostic(value->loc, "constraint expression must be of type bool",
                   "E.constraint.type");
      return part.satisfied(constant(ctx, value) != 0);
    } catch (const Error &e) {
      if (template_depth && substitution_failure(e)) {
        part.reject(e, "substitution-failed");
        return false;
      }
      part.reject(e);
      throw;
    }
  };
  return eval(eval, constraint, scopes.back());
}

bool Parser::satisfies(const Template &def, string_view key) {
  if (def.constraint_expr && (def.constraint.empty() || def.semantic_constraint)) {
    SemanticEvent decision(ctx, "constraint.check", "temp.constr.decl",
                           def.constraint_expr->loc, &def, true);
    auto &stack = ctx.active_constraints;
    auto item = std::pair{&def, key};
    if (auto cycle =
            std::ranges::find(stack, item, &ActiveConstraint::identity);
        cycle != stack.end()) {
      Error e{def.constraint_expr->loc,
              "satisfaction of constraint depends on itself",
              "E.constraint.recursive"};
      for (auto it = cycle; it != stack.end(); ++it) {
        auto [decl, name] = it->identity;
        if (!decl)
          name = name.substr(0, name.find('@'));
        e.notes.emplace_back(it->loc, "while checking constraints of '" +
                                          string(name) + "'");
      }
      decision.reject(e);
      throw e;
    }
    stack.push_back({item, def.constraint_expr->loc});
    struct Leave {
      Context &ctx;
      ~Leave() { ctx.active_constraints.pop_back(); }
    } leave{ctx};
    try {
      const auto &context =
          def.constraint_context ? *def.constraint_context : def;
      return decision.satisfied(
          satisfies_pattern(context, *def.constraint_expr));
    } catch (const Error &error) {
      decision.reject(error);
      throw;
    }
  }
  Parser p(ctx, def.constraint);
  p.scopes = def.environment;
  p.scopes.push_back(scopes.back());
  p.ns = def.scope;
  p.owner = def.friend_class ? def.friend_class : def.owner;
  p.template_depth = template_depth;
  try {
    p.expand_packs();
  } catch (const Error &e) {
    if (substitution_failure(e))
      return false;
    throw;
  }
  return p.check_constraint(&def, key);
}

ConstraintForm ConstraintForm::parse(std::span<const Token> source, int year,
                                     int depth) {
  if (depth > 256 && !source.empty())
    fail(source.front().loc, "constraint nesting limit exceeded",
         "E.constraint.depth");
  // [temp.constr.op] A relational '<' before a disjunction or conjunction
  // must not consume the closing bracket of a later template-id. Match
  // nested angle brackets first, ignoring parenthesized expressions.
  vector<size_t> pending, conjunction, disjunction;
  vector<bool> opens(source.size());
  int group = 0, angles = 0;
  for (size_t i = 0; i < source.size(); ++i) {
    auto &t = source[i];
    if (t.is("(") || t.is("[") || t.is("{"))
      ++group;
    else if (t.is(")") || t.is("]") || t.is("}"))
      --group;
    else if (!group && t.is("<") && i && source[i - 1].id())
      pending.push_back(i);
    else if (!group && (t.is(">") || t.is(">>"))) {
      // A value immediately following '>' is an operand of a
      // comparison or shift and cannot follow a template-id here.
      if (i + 1 < source.size() &&
          (source[i + 1].kind == front::Kind::Number || source[i + 1].id()))
        continue;
      for (int n = t.is(">>") ? 2 : 1; n && !pending.empty(); --n) {
        opens[pending.back()] = true;
        pending.pop_back();
      }
    }
  }
  group = 0;
  bool enclosed = !source.empty() && source.front().is("(");
  for (size_t i = 0; i < source.size(); ++i) {
    auto &t = source[i];
    if (t.is("(") || t.is("[") || t.is("{")) {
      ++group;
      continue;
    }
    if (t.is(")") || t.is("]") || t.is("}")) {
      if (--group == 0 && i + 1 < source.size())
        enclosed = false;
      continue;
    }
    if (group)
      continue;
    if (opens[i])
      ++angles;
    else if (angles && (t.is(">") || t.is(">>")))
      angles = std::max(0, angles - (t.is(">>") ? 2 : 1));
    if (angles)
      continue;
    if (t.is("&&") || t.is("||")) {
      if (i == 1 && source.front().is("..."))
        return {Atom, source, {}, 0};
      if (i + 1 < source.size() && source[i + 1].is("...") &&
          (i + 2 == source.size() ||
           (i + 3 < source.size() && source[i + 2].text == t.text)))
        return {Atom, source, {}, i + 1};
    }
    if (t.is("?") || t.is(","))
      return {Atom, source};
    if (t.is("&&"))
      conjunction.push_back(i);
    if (t.is("||"))
      disjunction.push_back(i);
  }
  if (enclosed && !group && source.back().is(")")) {
    // Before C++26 a fold expression forms a single atomic constraint.
    // Parentheses generated by pack substitution must not turn its
    // operators into separately substitutable constraints.
    if (year < 26 && source.front().expanded_pack)
      return {Atom, source};
    return parse(source.subspan(1, source.size() - 2), year, depth + 1);
  }
  if (disjunction.empty() && conjunction.empty())
    return {Atom, source};
  ConstraintForm result{disjunction.empty() ? All : Any, source};
  size_t start = 0;
  for (size_t split : disjunction.empty() ? conjunction : disjunction) {
    result.operands.push_back(
        parse(source.subspan(start, split - start), year, depth + 1));
    start = split + 1;
  }
  result.operands.push_back(parse(source.subspan(start), year, depth + 1));
  return result;
}

// [temp.constr.op] A failed substitution makes that atom false. It
// need not make an enclosing disjunction false. Do not instantiate
// tokens in a branch whose satisfaction cannot affect the result.
bool Parser::constraint_expression(const Tokens &source) {
  auto evaluate = [&](auto &&visit, const ConstraintForm &form) -> bool {
    bool all = form.kind == ConstraintForm::All;
    bool atom = form.kind == ConstraintForm::Atom;
    SemanticEvent part(ctx,
                       atom  ? "constraint.atom"
                       : all ? "constraint.all"
                             : "constraint.any",
                       atom ? "temp.constr.atomic" : "temp.constr.op",
                       form.tokens.empty() ? peek().loc
                                           : form.tokens.front().loc);
    if (!atom) {
      if (part)
        part.row()["operands"] = unsigned(form.operands.size());
      unsigned skipped = unsigned(form.operands.size());
      for (auto &child : form.operands) {
        --skipped;
        if (visit(visit, child) != all) {
          if (part && skipped)
            part.row()["skipped"] = skipped;
          return part.satisfied(!all);
        }
      }
      return part.satisfied(all);
    }
    Parser p(ctx, Tokens(form.tokens.begin(), form.tokens.end()));
    p.scopes = scopes;
    p.ns = ns;
    p.owner = owner;
    p.self = self;
    p.in_contract = in_contract;
    p.fn = fn;
    p.template_depth = template_depth;
    p.unrelated_access = unrelated_access;
    try {
      auto value = p.expression();
      if (!p.done())
        p.error("unexpected tokens in constraint");
      if (!value->type || value->type->k != K::Bool)
        diagnostic(value->loc, "constraint expression must be of type bool",
                   "E.constraint.type");
      return part.satisfied(constant(ctx, value));
    } catch (const Error &e) {
      if (template_depth && substitution_failure(e)) {
        part.reject(e, "substitution-failed");
        return false;
      }
      part.reject(e);
      throw;
    }
  };
  return evaluate(evaluate,
                  ConstraintForm::parse(source, ctx.opt.dialect.year));
}
namespace {
template <class Complete>
bool potentially_throwing(Expr e, const Complete &complete) {
  if (!e)
    return false;
  if (!e->lvalue && !e->xvalue)
    complete(e);
  if (implicit_operation_throws(e) || e->kind == N::Throw ||
      (e->kind == N::New && !e->arg(2)) ||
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
    if (potentially_throwing(child, complete))
      return true;
  return false;
}
} // namespace

bool Parser::can_throw(Expr e) const {
  return potentially_throwing(
      e, [this](Expr node) { complete_class(node->type, node->loc); });
}

bool default_argument_throws(Expr e) {
  // Transfer selection is also used outside the parser. Do not instantiate
  // a deferred default just to classify an unused member.
  return !e || potentially_throwing(e, [](Expr) {});
}

bool Parser::requirements() {
  if (take("(")) {
    bool variadic = false;
    for (auto v : parameters(variadic)) {
      if (v->has_initializer())
        diagnostic(v->loc,
                   "requirement parameter cannot have a default argument",
                   "E.constraint.param");
      v->requirement_parameter = true;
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
      type_id(true);
    } else if (take("requires")) {
      auto start = pos;
      while (!is(";")) {
        if (is("("))
          group("(", ")");
        else if (is("{"))
          group("{", "}");
        else
          pop();
      }
      if (!constraint_expression(
              Tokens(tokens.begin() + start, tokens.begin() + pos)))
        return false;
    } else {
      bool compound = take("{");
      ++unevaluated;
      auto e = expression();
      --unevaluated;
      if (!e->lvalue && !e->xvalue)
        complete_class(e->type, e->loc);
      if (compound) {
        need("}");
        if (take("noexcept") && can_throw(e))
          return false;
        if (take("->")) {
          auto loc = peek().loc;
          auto name = qualified_id();
          if (!concept_name(name))
            diagnostic(loc, "return-type-requirement must name a type concept",
                       "E.constraint.concept");
          Ty result =
              e->lvalue || e->xvalue ? ty.ref(e->type, e->xvalue) : e->type;
          string key = "__cf_constraint_" + to_string(ctx.unique++);
          scopes.back().names[key] = result;
          insert_constraint_argument(tokens, pos, {{Kind::Id, key, loc}});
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
  SemanticEvent query(ctx, "constraint.requires", "expr.prim.req", loc, nullptr,
                      true);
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
  p.in_contract = in_contract;
  p.owner = friend_class ? friend_class : owner;
  p.template_depth = template_depth;
  try {
    return literal(loc, query.satisfied(p.requirements()), K::Bool);
  } catch (const Error &e) {
    if (template_depth && substitution_failure(e)) {
      query.reject(e, "substitution-failed");
      return literal(loc, 0, K::Bool);
    }
    query.reject(e);
    throw;
  }
}
} // namespace cf::front
