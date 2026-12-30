#include "front/parser.hpp"
#include "front/reflection.hpp"
#include <algorithm>

namespace cf::front {
Expr Parser::reflect_expression(Loc loc) {
  auto &store = reflections(ctx);
  store.active = true;
  auto result = [&](uint64_t id) { return ctx.literal(loc, ty[K::Info], id); };
  if (is("::") && !peek(1).id()) {
    pop();
    return result(store.space(""));
  }
  auto start = pos;
  auto reflect_type = [&] {
    pos = start;
    auto t = type_id(true);
    if (t->placeholder() || t->k == K::Deduced)
      diagnostic(loc, "a reflection cannot designate a placeholder type",
                 "E.reflect.placeholder");
    return t;
  };
  if (is("const") || is("volatile") || is("signed") || is("unsigned") ||
      is("short") || is("long") || is("typename") || is("decltype") ||
      is("struct") || is("class") || is("enum") || is("union") ||
      ty.builtins.contains(peek().text))
    return result(store.type(reflect_type()));

  Qualifier qualifier;
  auto name = qualified_id(true, nullptr, nullptr, &qualifier);
  auto end = pos;
  auto paths_found = paths(name, is("<"));
  auto type = lookup_type(name, true);
  // [expr.reflect]/5.1 applies to a reflection-name. Do not reject a
  // larger type-id or an explicit specialization using the same spelling.
  auto reject_using = [&] {
    diagnostic(loc, "reflection names a using-declaration", "E.reflect.using");
  };
  auto check_path = [&](const string &path) {
    if (ctx.declarations.using_names.contains(path))
      reject_using();
  };
  auto check_member = [&](Record *declaring) {
    auto lookup = qualifier.type && qualifier.type->object()
                      ? qualifier.type->record
                  : name.contains("::") ? nullptr
                                        : owner;
    if (member_introduction(lookup, declaring, unqualified(name)))
      reject_using();
  };
  auto local_binding = [&] {
    if (!name.contains("::"))
      for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
        if (it->using_names.contains(name))
          reject_using();
        if (it->vars.contains(name) || it->names.contains(name) ||
            it->block_functions.contains(name))
          return true;
      }
    return false;
  };
  auto bound = type ? type->deduction : nullptr;
  if (bound) {
    if (!is("<"))
      return result(store.pattern(bound));
    paths_found = {bound->name};
    type = nullptr;
  }
  // A qualified injected template-name may denote one primary through
  // several base specializations. Do not repeat ordinary object lookup.
  bool template_id = is("<") && name.contains("::") &&
                     std::ranges::any_of(paths_found, [&](auto &path) {
                       return ctx.generic.contains(path);
                     });
  auto var = bound || template_id
                 ? nullptr
                 : lookup(name, &loc,
                          qualifier.type && qualifier.type->object()
                              ? qualifier.type->record
                              : nullptr);
  if (!var && !is("<") && !type)
    if (auto target = namespace_target(name, loc)) {
      for (auto &p : paths_found)
        if (ctx.namespace_alias.contains(p))
          return result(store.namespace_alias(p, *target));
      if (!name.contains("::"))
        for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
          if (it->namespace_alias.contains(name)) {
            auto alias = it->alias_reflections.find(name);
            if (alias != it->alias_reflections.end())
              return result(alias->second);
            return result(store.namespace_alias(name, *target));
          }
      return result(store.space(*target));
    }

  if (!var && (!type || is("<"))) {
    for (auto &path : paths_found) {
      auto it = ctx.generic.find(path);
      if (it == ctx.generic.end())
        continue;
      const Template *pattern = nullptr;
      for (auto t : it->second) {
        if (t->partial || t->guide || t->hidden_friend() || later_member(t))
          continue;
        if (pattern && !is("<"))
          diagnostic(loc, "ambiguous template reflection",
                     "E.reflect.overload");
        pattern = t;
      }
      if (!pattern)
        continue;
      if (!is("<")) {
        if (!local_binding())
          check_path(path);
        check_member(pattern->owner);
        auto set = visible_functions(path);
        if (std::ranges::any_of(set,
                                [](auto f) { return !f->function_template; }))
          diagnostic(loc, "ambiguous template reflection",
                     "E.reflect.overload");
        return result(store.pattern(pattern));
      }
      if (pattern->record || pattern->alias) {
        auto t = reflect_type();
        if (pattern->alias && pos > start && tokens[pos - 1].is(">")) {
          auto last = pos;
          pos = end;
          auto args = template_args();
          if (pos == last) {
            auto use = bound ? parameter_arguments(name, args, loc) : nullptr;
            return result(store.application(use ? *use : *this, *pattern, args,
                                            loc, 0, t));
          }
          pos = last;
        }
        return result(store.type(t));
      }
      if (pattern->is_concept)
        diagnostic(loc, "a concept-id is not a reflection-name",
                   "E.reflect.name");
      if (pattern->variable) {
        auto v = named(name, loc);
        if (!v->var)
          diagnostic(loc, "expected a variable specialization",
                     "E.reflect.name");
        pos = end;
        auto args = template_args();
        auto use = bound ? parameter_arguments(name, args, loc) : nullptr;
        return result(store.application(use ? *use : *this, *pattern, args, loc,
                                        store.variable(v->var)));
      }
      break;
    }
  }
  if (!var && type) {
    auto t = reflect_type();
    // The simple spelling of a type alias represents the declaration.
    // In a larger type-id only its denoted type participates.
    if (pos == end && t == type) {
      for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
        if (it->names.contains(name)) {
          if (it->using_names.contains(name))
            reject_using();
          if (auto alias = it->alias_reflections.find(name);
              alias != it->alias_reflections.end())
            return result(alias->second);
          return result(store.type(t));
        }
      for (auto &p : paths_found)
        if (ctx.names.contains(p) && ctx.names.at(p) == t) {
          check_path(p);
          if (auto entity = store.named_alias(p, t))
            return result(entity);
          break;
        }
    }
    return result(store.type(t));
  }
  if (!var && name.contains("::")) {
    auto enclosing = lookup_type(scope_of(name));
    if (enclosing && enclosing->object()) {
      auto id = unqualified(name);
      auto declaring = member_owner(enclosing->record, id, loc);
      if (declaring) {
        var = lookup_field(declaring, id, loc);
      }
    }
  }
  if (var) {
    if (!local_binding()) {
      check_member(var->owner);
      for (auto &path : paths_found)
        if (auto it = ctx.globals.find(path);
            it != ctx.globals.end() && it->second == var) {
          check_path(path);
          break;
        }
    }
    require_access(*var, loc);
    if (var->requirement_parameter)
      diagnostic(loc, "cannot reflect a requires-expression parameter",
                 "E.reflect.parameter");
    if (var->storage == Storage::Enumerator) {
      auto it = ctx.enumerators.find(var->type);
      if (it == ctx.enumerators.end() ||
          std::ranges::find(it->second, var) == it->second.end())
        diagnostic(loc, "cannot reflect a constant template parameter",
                   "E.reflect.parameter");
    }
    if (owner && owner->lambda && var->storage == Storage::Field &&
        owner->field(var->name) == var)
      diagnostic(loc, "cannot reflect a capture", "E.reflect.capture");
    return result(store.variable(var, fn));
  }

  if (is("<")) {
    auto arguments = template_args();
    for (auto &path : paths_found)
      if (ctx.generic.contains(path))
        return result(reflect_template_function(path, arguments, loc));
    diagnostic(loc, "cannot reflect '" + name + "'", "E.reflect.name");
  }
  bool local = local_binding();
  auto functions = candidates(name);
  for (auto *f : functions)
    check_member(f->owner);
  if (!local)
    for (auto &path : function_paths(name))
      if (ctx.overloads.contains(path) && !visible_functions(path).empty())
        check_path(path);
  std::erase_if(functions, [](auto f) { return f->function_template; });
  auto f = reflect_function(name, std::move(functions), loc);
  if (f->pattern)
    return result(
        store.application(*this, *f->pattern, {}, loc, store.function(f)));
  return result(store.function(f));
}

Function *Parser::reflect_function(const string &name, Overloads functions,
                                   const Loc &loc) {
  std::erase_if(functions, [&](auto f) { return !eligible(f); });
  if (functions.empty())
    diagnostic(loc, "cannot reflect '" + name + "'", "E.reflect.name");
  if (functions.size() != 1)
    diagnostic(loc, "reflection requires a unique function",
               "E.reflect.overload");
  auto f = functions.front();
  require_access(*f, loc);
  is_noexcept(f);
  if (f->result->placeholder())
    require_body(f, loc);
  if (f->result->placeholder())
    diagnostic(loc, "undeduced function result", "E.reflect.placeholder");
  return f;
}

uint64_t Parser::reflect_template_function(const string &name,
                                           TemplateArguments arguments,
                                           const Loc &loc,
                                           const Template *target,
                                           SemanticEvent *event) {
  ReflectedFunctions selected{target};
  auto functions =
      specialize(name, arguments, {}, loc, nullptr, nullptr, nullptr, false, 0,
                 nullptr, TemplateLookup::Reference, nullptr, &selected);
  auto f = reflect_function(name, std::move(functions), loc);
  if (event)
    event->entity(f);
  auto &store = reflections(ctx);
  auto id = store.function(f);
  store.arguments.try_emplace(id, std::move(selected.instances.at(f)));
  return id;
}

void Parser::immediate_block() {
  auto loc = need("consteval").loc;
  since(26, loc, "consteval block");
  // A consteval block has the function parameter scope of an imaginary
  // immediate function. In particular, a return does not exit its host.
  Parser p(ctx, group("{", "}", true));
  p.scopes = scopes;
  p.ns = ns;
  p.owner = owner;
  p.friend_class = friend_class;
  p.template_depth = template_depth;
  p.depth = depth;
  auto &function = ctx.functions.emplace_back();
  function.name = function.symbol = ".Lcf.consteval." + to_string(ctx.unique++);
  function.loc = loc;
  function.result = ty[K::Void];
  function.constant = function.immediate = function.defined = true;
  p.fn = &function;
  StatementContext block{p.statements};
  block.templated = statements ? statements->templated : template_depth != 0;
  function.body = p.compound();
  block.check_labels(function);
  auto call = ctx.make(N::Call, loc, ty[K::Void], {}, function.name);
  call->fn = &function;
  evaluate_block(ctx, call, owner, fn, definitions != nullptr);
}
} // namespace cf::front
