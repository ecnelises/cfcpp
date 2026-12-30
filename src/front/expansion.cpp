#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// [stmt.label] A label in a control-flow-limited statement belongs
// to that instantiation. A jump out can still name an enclosing label.
void local_labels(Context &ctx, Expr block) {
  std::unordered_set<string> names;
  Args jumps;
  auto visit = [&](auto &&walk, Expr e, bool in_switch) -> void {
    if (!e || e->type)
      return;
    if (e->kind == N::Label) {
      names.insert(e->text);
      jumps.push_back(e);
    } else if (e->kind == N::Goto)
      jumps.push_back(e);
    else if (e->kind == N::Empty && e->text == "fallthrough" && !in_switch)
      fail(e->loc, "fallthrough in an expansion requires an inner switch",
           "E.attribute.fallthrough");
    else if (e->kind == N::Case && !in_switch)
      fail(e->loc, "case label in expansion belongs to an outer switch",
           "E.expansion.label");
    for (auto child : e->children)
      walk(walk, child, in_switch || e->kind == N::Switch);
  };
  visit(visit, block, false);
  if (!names.empty()) {
    string prefix = ".expand." + to_string(ctx.unique++) + ".";
    for (auto e : jumps)
      if (names.contains(e->text))
        e->text = prefix + e->text;
  }
}
} // namespace

Expr Parser::expansion_statement(Loc loc, Expr init, const Spec &spec,
                                 const Declarator &d, const Tokens &names) {
  if (spec.is_static || spec.thread_storage || spec.external || spec.init ||
      spec.immediate || spec.inline_decl || spec.friend_decl ||
      spec.mutable_field || spec.is_virtual || spec.explicit_ctor || d.function)
    diagnostic(loc, "invalid specifier in expansion declaration",
               "E.expansion.declaration");
  bool enumerating = is("{");
  auto source = enumerating ? braced() : expression();
  need(")");
  if (!is("{"))
    diagnostic(peek().loc, "expansion requires a compound statement",
               "E.expansion.body");
  auto body = group("{", "}", true);
  Args sequence;
  if (init)
    sequence.push_back(init);

  auto local = [&](string name, Ty type, Expr value, bool ce = false) {
    if (ce && !type->ref())
      type = ty.qualify(type, true);
    require_destructor(type, value->loc);
    auto v = ctx.variable(name, type, value->loc, Storage::Local);
    v->init = initialize(type, value);
    v->constant = ce;
    auto result = ctx.make(N::Decl, value->loc, nullptr, {v->init});
    result->var = v;
    return result;
  };

  // Instantiate the declaration and body together, with a fresh scope
  // for each element. Keep independent types and object lifetimes, and
  // let control statements refer to the original enclosing function.
  auto instantiate = [&](Expr element, Expr iter = nullptr) {
    Parser p(ctx, body);
    p.scopes = scopes;
    p.ns = ns;
    p.fn = fn;
    p.self = self;
    p.owner = owner;
    p.friend_class = friend_class;
    p.loops = loops;
    p.switches = switches;
    p.statements = statements;
    p.discarded_use = discarded_use;
    p.handler_depth = handler_depth;
    p.constructor_handler = constructor_handler;
    p.local_static_index = local_static_index;
    p.template_depth = template_depth + 1;
    p.depth = depth;
    Args instance;
    if (iter)
      instance.push_back(iter);
    Expr binding;
    if (!names.empty())
      binding = p.decompose(names, d.type, spec, element, false);
    else {
      auto type = deduce(d.type, element, d.loc);
      constrain_deduction(spec.type_constraint, d.type, type, d.loc);
      binding = local(d.name, type, element, spec.constant);
      binding->var->indeterminate =
          spec.attrs.indeterminate || d.attrs.indeterminate;
      auto v = binding->var;
      v->loc = d.loc;
      if (spec.constant) {
        if (type->scalar() && !type->member_function()) {
          auto c = try_constant(ctx, v->init, true);
          if (c->address.empty())
            v->folded = ctx.literal(d.loc, type->plain, c->bits);
        } else
          static_initialize(ctx, *v, true);
      }
      p.declare(v);
    }
    instance.push_back(binding);
    p.push(true);
    // The body is instantiated per element but labels, including jumps
    // out to an enclosing statement, still belong to the same function.
    auto was_templated = std::exchange(statements->templated, true);
    auto statement = p.compound(false);
    statements->templated = was_templated;
    local_labels(ctx, statement);
    instance.push_back(statement);
    local_static_index = p.local_static_index;
    sequence.push_back(ctx.make(N::Block, loc, nullptr, std::move(instance)));
  };
  auto finish = [&] {
    return ctx.make(N::Block, loc, nullptr, std::move(sequence), "expansion");
  };

  // [stmt.expand] An empty expansion never instantiates its body, so diagnose
  // misplaced switch labels/fallthrough and missing qualified namespace names
  // without touching dependent uses of the expansion variable.
  auto check_empty = [&] {
    if (body.size() < 2 || !body.front().is("{") || !body.back().is("}"))
      return;
    size_t end = body.size() - 1;
    auto match_delim = [&](size_t open, string_view l,
                           string_view r) -> size_t {
      int depth = 1;
      for (size_t k = open + 1; k < end && depth; ++k) {
        if (body[k].is(l))
          ++depth;
        else if (body[k].is(r) && --depth == 0)
          return k;
      }
      return end;
    };
    auto resolve_ns = [&](const string &id) -> string {
      if (id == "::")
        return "::";
      auto check = [&](const string &candidate) -> string {
        if (ctx.namespaces.contains(candidate))
          return candidate;
        if (auto it = ctx.namespace_alias.find(candidate);
            it != ctx.namespace_alias.end())
          return it->second;
        return {};
      };
      if (id.starts_with("::"))
        return check(id.substr(2));
      for (auto &path : paths(id)) {
        if (auto found = check(path); !found.empty())
          return found;
      }
      return {};
    };
    auto exists_qualified = [&](const string &full, const Loc &where) {
      string trimmed = full.starts_with("::") ? full.substr(2) : full;
      if (lookup(full, &where) || lookup_type(full, true, &where) ||
          !function_paths(full).empty() || ctx.namespaces.contains(trimmed) ||
          ctx.namespace_alias.contains(trimmed) ||
          ctx.generic.contains(trimmed) || ctx.globals.contains(trimmed) ||
          ctx.names.contains(trimmed) || ctx.overloads.contains(trimmed))
        return true;
      if (full.starts_with("::"))
        return ctx.generic.contains(full) || ctx.globals.contains(full) ||
               ctx.names.contains(full) || ctx.overloads.contains(full);
      return false;
    };
    auto skip_prev = [&](size_t i) {
      if (i <= 1)
        return false;
      auto &prev = body[i - 1];
      return prev.is(".") || prev.is("->") || prev.is(".*") || prev.is("->*") ||
             prev.is("::") || prev.is("template") || prev.is("~") ||
             prev.is("operator") || prev.is("goto") || prev.is("struct") ||
             prev.is("class") || prev.is("union") || prev.is("enum") ||
             prev.is("namespace");
    };
    vector<bool> switch_scopes(1, false);
    size_t switch_body = end;
    auto in_switch = [&] {
      return std::ranges::any_of(switch_scopes, [](bool b) { return b; });
    };
    for (size_t i = 1; i < end; ++i) {
      auto &tok = body[i];
      if (tok.is("{")) {
        switch_scopes.push_back(i == switch_body);
        continue;
      }
      if (tok.is("}")) {
        if (switch_scopes.size() > 1)
          switch_scopes.pop_back();
        continue;
      }
      if (tok.is("switch") && i + 1 < end && body[i + 1].is("(")) {
        switch_body = match_delim(i + 1, "(", ")") + 1;
        continue;
      }
      if (tok.is("case") && !in_switch())
        diagnostic(tok.loc,
                   "case label in expansion belongs to an outer switch",
                   "E.expansion.label");
      if (tok.is("default") && i + 1 < end && body[i + 1].is(":") &&
          !in_switch())
        diagnostic(tok.loc,
                   "case label in expansion belongs to an outer switch",
                   "E.expansion.label");
      if (tok.is("[") && i + 1 < end && body[i + 1].is("[")) {
        size_t rb = match_delim(i, "[", "]");
        size_t attr_end = rb < end ? rb + 1 : end;
        for (size_t k = i + 2; k < attr_end; ++k)
          if (body[k].is("fallthrough") && !in_switch())
            diagnostic(body[k].loc,
                       "fallthrough in an expansion requires an inner switch",
                       "E.attribute.fallthrough");
        if (attr_end > i)
          i = attr_end - 1;
        continue;
      }
      if (tok.is("requires")) {
        size_t k = i + 1;
        if (k < end && body[k].is("("))
          k = match_delim(k, "(", ")") + 1;
        if (k < end && body[k].is("{"))
          i = match_delim(k, "{", "}");
        continue;
      }
      if (skip_prev(i))
        continue;
      if ((tok.is("::") &&
           !(i > 1 && (body[i - 1].is(">") || body[i - 1].is(">>") ||
                       body[i - 1].is(")") || body[i - 1].is("]") ||
                       body[i - 1].id()))) ||
          (tok.id() && !keyword(tok.text) && !tok.is(d.name) && i + 1 < end &&
           body[i + 1].is("::"))) {
        string ns_path;
        size_t k = i;
        if (tok.is("::")) {
          ns_path = "::";
          k = i + 1;
        } else {
          auto resolved = resolve_ns(tok.text);
          if (resolved.empty()) {
            while (k + 1 < end && body[k + 1].is("::")) {
              k += 2;
              if (k < end && body[k].is("template"))
                ++k;
            }
            i = k;
            continue;
          }
          ns_path = std::move(resolved);
          k = i + 2;
        }
        while (k < end) {
          if (body[k].is("template"))
            ++k;
          if (k >= end || !body[k].id() || keyword(body[k].text))
            break;
          auto &seg = body[k];
          string full =
              ns_path == "::" ? "::" + seg.text : ns_path + "::" + seg.text;
          if (k + 1 < end && body[k + 1].is("::")) {
            auto nested = resolve_ns(full);
            if (!nested.empty()) {
              ns_path = std::move(nested);
              k += 2;
              continue;
            }
            if (!exists_qualified(full, seg.loc))
              diagnostic(seg.loc, "use of undeclared identifier '" + full + "'",
                         "E.lookup.name");
            k += 2;
            while (k < end &&
                   (body[k].id() || body[k].is("::") || body[k].is("template")))
              ++k;
            if (k > i)
              k -= 1;
            break;
          }
          if (!exists_qualified(full, seg.loc))
            diagnostic(seg.loc, "use of undeclared identifier '" + full + "'",
                       "E.lookup.name");
          break;
        }
        i = k;
      }
    }
  };

  // [stmt.expand] The list is heterogeneous. Each expression is
  // evaluated immediately before its own instantiation of the body.
  if (enumerating) {
    if (source->text == "designated")
      diagnostic(loc, "designated expansion initializer", "E.expansion.list");
    if (source->children.empty())
      check_empty();
    for (auto element : source->children)
      instantiate(element);
    return finish();
  }
  auto type = source->type;
  if (!type || type->k == K::Void)
    diagnostic(loc, "expected a range or decomposable object",
               "E.expansion.range");
  complete_class(type, loc);
  Ty range_type =
      source->lvalue || source->xvalue ? ty.ref(type, source->xvalue) : type;
  auto range = local(".expand.range", range_type, source, spec.constant);
  auto seq = ctx.use(range->var, loc);
  bool members = type->object() && member_owner(type->record, "begin", loc) &&
                 member_owner(type->record, "end", loc);
  Overloads begin_set, end_set;
  auto viable = [&](const string &name, Overloads &set) {
    set = argument_lookup(name, {seq}, loc);
    auto result = best_overload(set, {seq}, nullptr);
    return result || result.error().kind != OverloadFailure::NoMatch;
  };
  if (type->array() ||
      (!members && !(viable("begin", begin_set) && viable("end", end_set)))) {
    // An exposition-only structured binding pack supplies the element
    // count and the tuple, array or member access expressions.
    Vars parts;
    Token pack{Kind::Id, "...$expand" + to_string(ctx.unique++), loc};
    Spec holder;
    holder.constant = spec.constant;
    auto bindings = decompose({pack}, ty.ref(ty[K::Auto], true), holder, source,
                              false, &parts);
    sequence.push_back(bindings);
    if (holder.constant)
      constant(ctx, literal(loc, 0), Args{bindings});
    if (parts.empty())
      check_empty();
    for (auto part : parts) {
      auto value = ctx.use(part, loc);
      if (!source->lvalue && part->type->k != K::Ref) {
        value->lvalue = false;
        value->xvalue = true;
      }
      instantiate(value);
    }
    return finish();
  }
  auto endpoint = [&](const string &name, const Overloads &set) {
    if (members)
      return call(member(seq, name, loc, false), {}, loc);
    auto selected = resolve(set, {seq}, nullptr, loc, name);
    return invoke(selected, {seq}, nullptr, loc);
  };
  auto begin = endpoint("begin", begin_set);
  auto end = endpoint("end", end_set);
  auto iterator = ty.decay(begin->type);
  if (spec.constant && range_type->object())
    static_initialize(ctx, *range->var, false);
  // Count using the iterator and sentinel in constant evaluation, even
  // if the runtime range has no size() or the sentinel is a different type.
  auto position = local(".expand.position", iterator, begin);
  auto stop = local(".expand.end", ty.decay(end->type), end);
  auto count = local(".expand.count", ty.diff_type(),
                     ctx.literal(loc, ty.diff_type(), 0));
  auto current = ctx.use(position->var, loc);
  auto cond = boolean(binary("!=", current, ctx.use(stop->var, loc), loc));
  auto step = ctx.make(
      N::Block, loc, nullptr,
      {unary("++", current, loc), unary("++", ctx.use(count->var, loc), loc)});
  auto loop = ctx.make(N::While, loc, nullptr, {cond, step});
  // The distance lambda captures an already initialized range. Taking
  // the address of its elements need not evaluate a runtime initializer.
  // For a non-constant object the evaluator supplies an unknown object,
  // so an iterator which needs to read its state still fails.
  Args setup;
  if (spec.constant || (range_type->ref() && source->kind == N::Name))
    setup.push_back(range);
  setup.insert(setup.end(), {position, stop, count, loop});
  auto n = constant(ctx, ctx.use(count->var, loc), setup);
  if (n > 65536)
    diagnostic(loc, "expansion exceeds 65536 instantiations",
               "E.expansion.size");
  auto first = local(".expand.begin", iterator, begin, spec.constant);
  sequence.push_back(range);
  sequence.push_back(first);
  if (!n)
    check_empty();
  if (n) {
    auto start = ctx.use(first->var, loc);
    // [stmt.expand] begin + decltype(begin - begin){i} uses the
    // subtraction only for its type. Direct-list-initialization admits
    // explicit constructors and diagnoses narrowing for each index.
    ++unevaluated;
    auto difference = binary("-", start, start, loc);
    --unevaluated;
    auto diff = difference->type;
    if (difference->lvalue || difference->xvalue)
      diff = ty.ref(diff, difference->xvalue);
    for (uint64_t i = 0; i < n; ++i) {
      auto value = ctx.literal(loc, ty.diff_type(), i);
      auto index = direct_list(diff, ctx.make(N::Init, loc, nullptr, {value}));
      auto advance = binary("+", start, index, loc);
      auto iter = local(".expand.iter", ty.decay(advance->type), advance,
                        spec.constant);
      instantiate(unary("*", ctx.use(iter->var, loc), loc), iter);
    }
  }
  return finish();
}
} // namespace cf::front
