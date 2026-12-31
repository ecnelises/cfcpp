#include "front/dependent.hpp"
#include "front/match.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
using View = std::span<const Token>;

// The opening delimiter was consumed by the caller. Leave the reader at
// the first token after the matching close, including for an empty group.
std::optional<View> contents(View &input, string_view open, string_view close) {
  int depth = 1;
  for (size_t i = 0; i < input.size(); ++i) {
    if (input[i].is(open))
      ++depth;
    if (input[i].is(close) && !--depth) {
      auto result = input.first(i);
      input = input.subspan(i + 1);
      return result;
    }
  }
  return {};
}
} // namespace

ValuePattern DependentValue::parse_lambda(Context &ctx, const Template &def,
                                          View &input, ValueScope outer,
                                          const Loc &loc) {
  if (outer.lambda_depth >= 16)
    return {};
  auto captures = contents(input, "[", "]");
  if (!captures)
    return {};
  auto node = std::make_shared<DependentValue>();
  node->loc = loc;
  auto spec = std::make_shared<Lambda>();
  auto take = [&](string_view word) {
    if (input.empty() || !input.front().is(word))
      return false;
    input = input.subspan(1);
    return true;
  };

  // The call operator has its own parameter list. Its template parameter
  // positions follow the enclosing head, including for invented parameters.
  Template inner;
  inner.loc = loc;
  inner.name = def.name;
  inner.scope = def.scope;
  inner.params = def.params;
  // Bind these as types, never as copies of the enclosing expressions.
  // For instance, decltype(x) in an alias refers to the outer x even
  // when this lambda also has a first function parameter.
  spec->enclosing_types = outer.block_aliases.size();
  for (auto &alias : outer.block_aliases)
    inner.params.push_back({alias.name});
  auto hide_alias = [&](string_view name) {
    for (size_t i = 0; i < spec->enclosing_types; ++i) {
      auto &slot = inner.params[def.params.size() + i];
      if (slot.name == name)
        slot.name.clear();
    }
  };
  auto add_type = [&](const string &name) {
    hide_alias(name);
    if (spec->template_parameters.size() >= 32 ||
        std::ranges::find(inner.params, name, &TemplateParam::name) !=
            inner.params.end())
      return false;
    spec->template_parameters.push_back(name);
    inner.params.push_back({name});
    return true;
  };
  if (take("<")) {
    auto head = contents(input, "<", ">");
    if (!head || head->empty())
      return {};
    for (auto part : split_argument_views(*head)) {
      if (part.size() != 2 ||
          !(part.front().is("class") || part.front().is("typename")) ||
          !part[1].id() || keyword(part[1].text) || !add_type(part[1].text))
        return {};
    }
  }
  vector<string> params, fields;
  FileSet names;
  auto declare = [&](const Token &id) {
    hide_alias(id.text);
    return id.id() && !keyword(id.text) &&
           std::ranges::find(inner.params, id.text, &TemplateParam::name) ==
               inner.params.end() &&
           names.insert(id.text).second;
  };
  if (take("(")) {
    auto list = contents(input, "(", ")");
    if (!list)
      return {};
    for (auto part : split_argument_views(*list)) {
      if (part.empty() || params.size() >= 32)
        return {};
      Tokens tokens(part.begin(), part.end());
      for (auto &token : tokens) {
        if (token.is("auto")) {
          token.text = "__cf_lambda_type_" + to_string(inner.params.size());
          if (!add_type(token.text))
            return {};
        }
      }
      auto type = LocalType::parse(inner, tokens);
      string name;
      if (!type) {
        if (tokens.size() < 2 || !declare(tokens.back()))
          return {};
        name = tokens.back().text;
        type = LocalType::parse(inner, View(tokens).first(tokens.size() - 1));
      }
      if (!type)
        return {};
      params.push_back(name);
      spec->parameters.push_back({name, part.back().loc, std::move(*type)});
    }
  } else if (ctx.opt.dialect.year < 23 &&
             (input.empty() || !input.front().is("{"))) {
    return {};
  }
  bool constant = false;
  while (!input.empty()) {
    if (take("mutable")) {
      if (spec->is_mutable)
        return {};
      spec->is_mutable = true;
    } else if (take("static")) {
      if (spec->is_static || ctx.opt.dialect.year < 23)
        return {};
      spec->is_static = true;
    } else if (take("constexpr")) {
      if (constant || spec->is_consteval)
        return {};
      constant = true;
    } else if (take("consteval")) {
      if (constant || spec->is_consteval)
        return {};
      spec->is_consteval = true;
    } else {
      break;
    }
  }
  if (spec->is_static && (!captures->empty() || spec->is_mutable))
    return {};
  spec->is_noexcept = take("noexcept");
  if (spec->is_noexcept && take("(")) {
    auto test = contents(input, "(", ")");
    if (!test)
      return {};
    node->right = parse(ctx, inner, *test, ValueForm::Expression,
                        {.method_params = params});
    if (!node->right)
      return {};
  }
  if (take("->")) {
    auto brace = std::ranges::find(input, "{", &Token::text);
    View tokens(input.begin(), brace);
    if (std::ranges::find(tokens, "auto", &Token::text) != tokens.end()) {
      auto result =
          DependentType::parse(ctx, inner, tokens, 0, {}, nullptr, true);
      if (!result || !result->deduced() ||
          std::ranges::any_of(result->layers, [](auto &layer) {
            return layer.kind == K::Array;
          }))
        return {};
      spec->deduced_result = result->placeholder;
      if (result->placeholder == DeducedType::Auto && !result->plain_auto())
        node->type_query =
            bind_type(ctx, {}, std::move(*result), false, nullptr);
    } else {
      spec->result = LocalType::parse(inner, tokens);
      if (!spec->result)
        return {};
      spec->deduced_result = DeducedType::None;
    }
    input = input.subspan(tokens.size());
  }
  if (!take("{"))
    return {};
  auto body = contents(input, "{", "}");
  if (!body)
    return {};
  // Capture initializers are evaluated in the enclosing scope. The body
  // can only reach those objects through fields of this closure.
  ++outer.lambda_depth;
  auto capture = [&](const Token &name, bool by_ref, View init) {
    if (fields.size() >= 32 || !declare(name))
      return false;
    bool initialized = !init.empty();
    if (!initialized) {
      if (std::ranges::find(outer.method_params, name.text) ==
          outer.method_params.end())
        return false;
      init = View(&name, 1);
    }
    auto value = parse(ctx, def, init, ValueForm::Expression, outer);
    if (!value)
      return false;
    fields.push_back(name.text);
    spec->captures.push_back({name.text, name.loc, by_ref, initialized});
    node->call_args.push_back(std::move(value));
    return true;
  };
  bool by_ref_default = false;
  for (auto part : split_argument_views(*captures)) {
    if (part.empty())
      return {};
    if (part.size() == 1 && (part.front().is("=") || part.front().is("&"))) {
      if ((!outer.in_function && !outer.allow_this) || spec->capture_default ||
          !fields.empty() || spec->captures_this)
        return {};
      spec->capture_default = true;
      by_ref_default = part.front().is("&");
      continue;
    }
    if (part.back().is("this") &&
        (part.size() == 1 || (part.size() == 2 && part[0].is("*")))) {
      if (!outer.allow_this || spec->captures_this ||
          (spec->capture_default && by_ref_default && part.size() == 1))
        return {};
      spec->captures_this = true;
      spec->copy_this = part.size() == 2;
      continue;
    }
    bool by_ref = part.front().is("&");
    if (by_ref)
      part = part.subspan(1);
    if (part.empty() ||
        (part.size() > 1 && (part.size() < 3 || !part[1].is("="))) ||
        (part.size() == 1 && spec->capture_default && by_ref == by_ref_default))
      return {};
    if (!capture(part.front(), by_ref,
                 part.size() > 1 ? part.subspan(2) : View{}))
      return {};
  }
  if (spec->capture_default) {
    for (auto &token : *body) {
      if (outer.allow_this &&
          (token.is("this") || (!names.contains(token.text) &&
                                (std::ranges::find(outer.fields, token.text) !=
                                     outer.fields.end() ||
                                 std::ranges::find(outer.methods, token.text) !=
                                     outer.methods.end()))))
        spec->captures_this = true;
      if (!token.id() || names.contains(token.text) ||
          std::ranges::find(outer.method_params, token.text) ==
              outer.method_params.end())
        continue;
      if (!capture(token, by_ref_default, {}))
        return {};
    }
  }
  ValueScope scope{.fields = fields,
                   .method_params = params,
                   .lambda_depth = outer.lambda_depth,
                   .class_lookup = outer.class_lookup};
  auto members = fields;
  if (spec->captures_this) {
    members.insert(members.end(), outer.fields.begin(), outer.fields.end());
    scope.fields = members;
    scope.methods = outer.methods;
    scope.allow_this_fields = outer.allow_this_fields;
    scope.allow_this = true;
    scope.lambda_this = true;
    scope.captures = fields;
  }
  node->left = parse_return_body(
      ctx, inner, *body,
      {.names = scope,
       .allow_deduced = spec->deduced_result != DeducedType::None});
  if (!node->left)
    return {};
  node->lambda = std::move(spec);
  return node;
}

DependentType DependentValue::LocalType::pattern(Context &ctx,
                                                 const Loc &loc) const {
  DependentType result;
  result.loc = loc;
  result.parameter = type_param;
  result.member_path = member_path;
  if (scalar_type)
    result.fixed = ctx.types[*scalar_type];
  result.cv.constant = is_const;
  if (ref_or_ptr != K::Void)
    result.layers.push_back({ref_or_ptr, loc});
  return result;
}

Expr DependentValue::instantiate_lambda(const ValueSubstitution &env) const {
  auto &ctx = env.ctx;
  Parser parser(ctx, {});
  parser.scopes = {env.scope};
  parser.ns = env.definition.scope;
  parser.fn = env.enclosing_function;
  parser.owner = env.owner;
  parser.self = env.self;
  auto &closure = parser.begin_closure(loc, env.specialization);
  closure.captureless = !lambda->capture_default && lambda->captures.empty() &&
                        !lambda->captures_this;
  Args values;
  if (lambda->captures_this) {
    auto host = parser.lambda_host(loc, lambda->copy_this);
    parser.add_capture(closure, values, {Kind::Id, "__cf_host", loc},
                       host->type->plain, host);
  }
  for (size_t i = 0; i < lambda->captures.size(); ++i) {
    auto &cap = lambda->captures[i];
    auto value = env.expression(*call_args[i]);
    auto type = cap.by_ref        ? ctx.types.ref(value->type)
                : cap.initialized ? ctx.types.decay(value->type)
                                  : value->type;
    if (cap.initialized)
      value = parser.initialize(type, value);
    parser.add_capture(closure, values, {Kind::Id, cap.name, cap.loc}, type,
                       value);
  }
  parser.finish_closure(closure);

  DependentClass methods;
  auto populate = [&](auto &method) {
    method.name = "operator()";
    method.loc = loc;
    method.is_constexpr = true;
    method.is_consteval = lambda->is_consteval;
    method.is_static = lambda->is_static;
    method.is_const = !lambda->is_mutable && !lambda->is_static;
    method.is_noexcept = lambda->is_noexcept;
    method.noexcept_expr = right;
    if (type_query)
      method.result = pattern_type(type_query);
    else if (lambda->result)
      method.result = lambda->result->pattern(ctx, loc);
    else {
      method.result.loc = loc;
      method.result.placeholder = lambda->deduced_result;
    }
    for (auto &p : lambda->parameters)
      method.params.push_back({p.name, p.loc, p.type.pattern(ctx, p.loc)});
    method.return_expr = left;
  };
  if (lambda->template_parameters.empty()) {
    populate(methods.methods.emplace_back());
  } else {
    auto &call = methods.member_templates.emplace_back();
    populate(call);
    for (auto &name : lambda->template_parameters)
      call.template_params.push_back({name});
  }
  parser.owner = &closure;
  const Template *context = &env.definition;
  if (lambda->enclosing_types) {
    if (lambda->enclosing_types > env.block_types.size())
      parser.diagnostic(loc, "missing enclosing alias in lambda", "E.template");
    // A delayed call operator can outlive the block. Keep its augmented
    // head in the context arena without introducing a new declaration.
    auto &head = ctx.templates.emplace_back();
    head.loc = loc;
    head.name = context->name;
    head.scope = context->scope;
    head.params = context->params;
    if (!context->body.empty())
      head.body.push_back(context->body.front());
    for (Ty type : env.block_types.first(lambda->enclosing_types)) {
      string slot = ".block." + to_string(head.params.size());
      parser.scopes.back().names[slot] = type;
      head.params.push_back({std::move(slot)});
    }
    context = &head;
  }
  parser.instantiate_methods(*context, methods, closure);
  auto e = ctx.make(N::Init, loc, closure.type, std::move(values), "lambda");
  e->bits = !closure.captureless;
  return e;
}
} // namespace cf::front
