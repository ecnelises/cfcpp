#include "front/match.hpp"
#include <algorithm>

namespace cf::front {
std::optional<DependentType> DependentType::parse(Context &ctx,
                                                  const Template &def,
                                                  std::span<const Token> tokens,
                                                  unsigned depth) {
  DependentType result;
  auto qualifiers = [&](Cv &cv) {
    while (!tokens.empty() &&
           (tokens.front().is("const") || tokens.front().is("volatile"))) {
      auto &flag = tokens.front().is("const") ? cv.constant : cv.vol;
      if (flag)
        return false;
      flag = true;
      tokens = tokens.subspan(1);
    }
    return true;
  };
  if (!qualifiers(result.cv) || tokens.empty() ||
      !(tokens.front().id() || tokens.front().is("::")))
    return {};
  auto &leaf = tokens.front();
  result.loc = leaf.loc;
  auto param = std::ranges::find(def.params, leaf.text, &TemplateParam::name);
  if (param != def.params.end()) {
    if (!param->type || param->pack || param->template_params)
      return {};
    result.parameter = param - def.params.begin();
    tokens = tokens.subspan(1);
  } else if (auto it = ctx.types.builtins.find(leaf.text);
             it != ctx.types.builtins.end() && !it->second->placeholder()) {
    result.fixed = it->second;
    tokens = tokens.subspan(1);
  } else {
    result.nested = TemplateMatch::nested_alias(ctx, def, tokens, depth);
    if (!result.nested)
      return {};
  }
  if (!qualifiers(result.cv))
    return {};
  while (!tokens.empty()) {
    auto &op = tokens.front();
    tokens = tokens.subspan(1);
    if (op.is("*")) {
      auto &layer = result.layers.emplace_back(Layer{K::Ptr, op.loc});
      if (!qualifiers(layer.cv))
        return {};
    } else if ((op.is("&") || op.is("&&")) && tokens.empty())
      result.layers.push_back({op.is("&") ? K::Ref : K::RRef, op.loc});
    else
      return {};
  }
  return result;
}

Result<Ty> DependentType::apply(TypeSystem &types, Ty argument) const {
  auto type = fixed ? fixed : argument;
  if (!type)
    return failure("unbound template type parameter", "E.template", loc);
  type = types.qualify(type, cv.constant, cv.vol);
  for (auto &layer : layers) {
    auto formed = types.indirect(type, layer.kind, layer.loc);
    if (!formed)
      return formed;
    type = types.qualify(*formed, layer.cv.constant, layer.cv.vol);
  }
  return type;
}

namespace {
// For redeclarations, compare the resulting declarator after replacing each
// alias by its selected argument. This does not discharge any substitution
// obligations held by the original tree.
void append(DependentType &base, const DependentType &outer) {
  auto &cv = base.layers.empty() ? base.cv : base.layers.back().cv;
  if (base.layers.empty() || base.layers.back().kind == K::Ptr) {
    cv.constant |= outer.cv.constant;
    cv.vol |= outer.cv.vol;
  }
  for (const auto &layer : outer.layers) {
    if (layer.kind != K::Ptr && !base.layers.empty() &&
        base.layers.back().kind != K::Ptr) {
      if (layer.kind == K::Ref)
        base.layers.back().kind = K::Ref;
    } else
      base.layers.push_back(layer);
  }
}

std::optional<DependentType> canonical(const DependentType &type,
                                       unsigned &remaining) {
  if (!type.nested)
    return type;
  if (!remaining)
    return {};
  --remaining;
  auto &call = *type.nested;
  auto target = canonical(*call.pattern->alias_type, remaining);
  if (!target)
    return {};
  if (target->parameter) {
    auto selected = canonical(call.arguments[*target->parameter], remaining);
    if (!selected)
      return {};
    append(*selected, *target);
    target = std::move(selected);
  }
  append(*target, type);
  return target;
}

struct Substitution {
  TypeSystem &types;
  const Template &def;
  const Scope &scope;
  Json *trace = nullptr;
  Json::Array expansions;
  size_t remaining = 100000;

  Result<Ty> type(const DependentType &node, std::span<Ty const> arguments,
                  unsigned depth) {
    Ty input = nullptr;
    if (node.nested) {
      auto result = call(*node.nested, arguments, depth);
      if (!result)
        return result;
      input = *result;
    } else if (node.parameter) {
      auto index = *node.parameter;
      if (!depth) {
        auto it = scope.names.find(def.params[index].name);
        if (it != scope.names.end())
          input = it->second;
      } else if (index < arguments.size())
        input = arguments[index];
    }
    return node.apply(types, input);
  }

  Result<Ty> call(const DependentAlias &alias, std::span<Ty const> bindings,
                  unsigned depth) {
    if (!remaining-- || depth >= 96)
      fail(alias.loc, "alias substitution limit exceeded", "E.template");
    size_t entry = expansions.size();
    if (trace && entry < 64)
      expansions.emplace_back(Json{{"alias", alias.pattern->name},
                                   {"definition", alias.pattern->loc.json()},
                                   {"location", alias.loc.json()},
                                   {"arguments", int(alias.arguments.size())}});
    else if (trace)
      (*trace)["expansions_truncated"] = true;
    vector<Ty> values;
    values.reserve(alias.arguments.size());
    for (const auto &arg : alias.arguments) {
      auto value = type(arg, bindings, depth);
      if (!value)
        return value;
      values.push_back(*value);
    }
    auto value = type(*alias.pattern->alias_type, values, depth + 1);
    if (value && trace && entry < expansions.size())
      expansions[entry]["type"] = (*value)->name;
    return value;
  }
};
} // namespace

Result<Ty> DependentType::substitute(TypeSystem &types, const Template &def,
                                     const Scope &scope) const {
  return Substitution{types, def, scope}.type(*this, {}, 0);
}

bool DependentType::equivalent(const DependentType &other) const {
  unsigned remaining = 192;
  auto a = canonical(*this, remaining), b = canonical(other, remaining);
  if (!a || !b)
    return true;
  return a->parameter == b->parameter && a->fixed == b->fixed &&
         a->cv == b->cv &&
         std::ranges::equal(a->layers, b->layers, [](auto &x, auto &y) {
           return x.kind == y.kind && x.cv == y.cv;
         });
}

std::optional<DependentAlias>
DependentAlias::bind(Context &ctx, const Template &def, const Template &alias,
                     Loc loc, const vector<Tokens> &args, unsigned depth) {
  // Defaults, transformed packs, member access and constraints still need
  // the full binding path. A trailing unused type pack accepts zero or
  // more individual arguments, each of which must be well-formed.
  if (!alias.alias_type || alias.owner || !alias.constraint.empty() ||
      !alias.trailing.empty())
    return {};
  size_t fixed = alias.params.size();
  bool pack = fixed && alias.params.back().pack;
  if (pack)
    --fixed;
  if (args.size() < fixed || (!pack && args.size() != fixed))
    return {};
  DependentAlias result{&alias, std::move(loc)};
  for (auto &arg : args) {
    auto type = DependentType::parse(ctx, def, arg, depth);
    if (!type)
      return {};
    result.arguments.push_back(std::move(*type));
  }
  return result;
}

Result<Ty> DependentAlias::substitute(TypeSystem &types, const Template &def,
                                      const Scope &scope, Json *trace) const {
  Substitution ctx{types, def, scope, trace};
  auto result = ctx.call(*this, {}, 0);
  if (trace && ctx.expansions.size() > 1)
    (*trace)["expansions"] = std::move(ctx.expansions);
  return result;
}
} // namespace cf::front
