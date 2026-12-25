#include "front/dependent.hpp"
#include <algorithm>

namespace cf::front {
std::optional<DependentType>
DependentType::parse(TypeSystem &types, const Template &def,
                     std::span<const Token> tokens) {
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
  if (!qualifiers(result.cv) || tokens.empty() || !tokens.front().id())
    return {};
  auto &leaf = tokens.front();
  result.loc = leaf.loc;
  auto param = std::ranges::find(def.params, leaf.text, &TemplateParam::name);
  if (param != def.params.end()) {
    if (!param->type || param->pack || param->template_params)
      return {};
    result.parameter = param - def.params.begin();
  } else {
    auto it = types.builtins.find(leaf.text);
    if (it == types.builtins.end() || it->second->placeholder())
      return {};
    result.fixed = it->second;
  }
  tokens = tokens.subspan(1);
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

Ty DependentType::binding(const Template &def, const Scope &scope) const {
  if (!parameter)
    return fixed;
  auto it = scope.names.find(def.params[*parameter].name);
  return it == scope.names.end() ? nullptr : it->second;
}

Result<Ty> DependentType::substitute(TypeSystem &types, Ty argument) const {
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

bool DependentType::equivalent(const DependentType &other) const {
  return parameter == other.parameter && fixed == other.fixed &&
         cv == other.cv &&
         std::ranges::equal(layers, other.layers, [](auto &a, auto &b) {
           return a.kind == b.kind && a.cv == b.cv;
         });
}

std::optional<DependentAlias> DependentAlias::bind(TypeSystem &types,
                                                   const Template &def,
                                                   const Template &alias,
                                                   Loc loc,
                                                   const vector<Tokens> &args) {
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
    auto type = DependentType::parse(types, def, arg);
    if (!type)
      return {};
    result.arguments.push_back(std::move(*type));
  }
  return result;
}

Result<Ty> DependentAlias::substitute(TypeSystem &types, const Template &def,
                                      const Scope &scope) const {
  auto &target = *pattern->alias_type;
  Ty selected = nullptr;
  for (size_t i = 0; i < arguments.size(); ++i) {
    auto &arg = arguments[i];
    auto value = arg.substitute(types, arg.binding(def, scope));
    if (!value)
      return value;
    if (target.parameter == i)
      selected = *value;
  }
  return target.substitute(types, selected);
}
} // namespace cf::front
