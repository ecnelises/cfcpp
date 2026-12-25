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
    result.nested = TemplateMatch::nested_application(ctx, def, tokens, depth);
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

using PatternArgs = vector<DependentType>;

std::optional<DependentType> canonical(const DependentType &type,
                                       const PatternArgs *bindings,
                                       unsigned &remaining) {
  if (!remaining)
    return {};
  --remaining;
  DependentType result;
  if (type.nested) {
    const auto &call = *type.nested;
    PatternArgs args;
    for (const auto &arg : call.arguments) {
      auto value = canonical(arg, bindings, remaining);
      if (!value)
        return {};
      args.push_back(std::move(*value));
    }
    if (call.pattern->record) {
      result.nested = std::make_shared<DependentApplication>(
          DependentApplication{call.pattern, call.loc, std::move(args)});
    } else {
      auto value = canonical(*call.pattern->alias_type, &args, remaining);
      if (!value)
        return {};
      result = std::move(*value);
    }
  } else if (type.parameter && bindings) {
    if (*type.parameter >= bindings->size())
      return {};
    result = (*bindings)[*type.parameter];
  } else {
    return type;
  }
  append(result, type);
  return result;
}

// Class template arguments can share entire subtrees after substitution.
// Compare a shared pair once, even if the alias duplicates it many times.
using Visited =
    std::unordered_map<const DependentApplication *,
                       std::unordered_set<const DependentApplication *>>;
bool same(const DependentType &a, const DependentType &b, Visited &seen) {
  if (a.parameter != b.parameter || a.fixed != b.fixed || a.cv != b.cv ||
      !std::ranges::equal(a.layers, b.layers, [](auto &x, auto &y) {
        return x.kind == y.kind && x.cv == y.cv;
      }))
    return false;
  if (!a.nested || !b.nested)
    return !a.nested && !b.nested;
  if (a.nested->pattern != b.nested->pattern ||
      a.nested->arguments.size() != b.nested->arguments.size())
    return false;
  if (!seen[a.nested.get()].insert(b.nested.get()).second)
    return true;
  for (size_t i = 0; i < a.nested->arguments.size(); ++i)
    if (!same(a.nested->arguments[i], b.nested->arguments[i], seen))
      return false;
  return true;
}

struct Substitution {
  Context &ctx;
  const Template &def;
  const Scope &scope;
  Json *trace = nullptr;
  Json::Array expansions;
  size_t remaining = 100000;

  Result<Ty> type(const DependentType &node, const vector<Ty> *arguments,
                  unsigned depth) {
    Ty input = nullptr;
    if (node.nested) {
      auto result = call(*node.nested, arguments, depth);
      if (!result)
        return result;
      input = *result;
    } else if (node.parameter) {
      auto index = *node.parameter;
      if (!arguments) {
        auto it = scope.names.find(def.params[index].name);
        if (it != scope.names.end())
          input = it->second;
      } else if (index < arguments->size())
        input = (*arguments)[index];
    }
    return node.apply(ctx.types, input);
  }

  Result<Ty> call(const DependentApplication &use, const vector<Ty> *bindings,
                  unsigned depth) {
    if (!remaining || depth >= 96)
      fail(use.loc, "template substitution limit exceeded", "E.template");
    --remaining;
    size_t entry = expansions.size();
    if (trace && entry < 64)
      expansions.emplace_back(
          Json{{use.pattern->record ? "class" : "alias", use.pattern->name},
               {"definition", use.pattern->loc.json()},
               {"location", use.loc.json()},
               {"arguments", int(use.arguments.size())}});
    else if (trace)
      (*trace)["expansions_truncated"] = true;
    vector<Ty> values;
    values.reserve(use.arguments.size());
    for (const auto &arg : use.arguments) {
      auto value = type(arg, bindings, depth + 1);
      if (!value)
        return value;
      values.push_back(*value);
    }
    auto value =
        use.pattern->record
            ? TemplateMatch::name_record(ctx, *use.pattern, values, use.loc)
            : type(*use.pattern->alias_type, &values, depth + 1);
    if (value && trace && entry < expansions.size())
      expansions[entry]["type"] = (*value)->name;
    return value;
  }
};
} // namespace

Result<Ty> DependentType::substitute(Context &ctx, const Template &def,
                                     const Scope &scope) const {
  return Substitution{ctx, def, scope}.type(*this, nullptr, 0);
}

bool DependentType::equivalent(const DependentType &other) const {
  unsigned remaining = 4096;
  auto a = canonical(*this, nullptr, remaining);
  auto b = canonical(other, nullptr, remaining);
  // A comparison that exceeds its structural budget cannot establish
  // that two declarations conflict.
  if (!a || !b)
    return true;
  Visited seen;
  return same(*a, *b, seen);
}

std::optional<DependentApplication>
DependentApplication::bind(Context &ctx, const Template &def,
                           const Template &alias, Loc loc,
                           const vector<Tokens> &args, unsigned depth) {
  if ((!alias.record && !alias.alias_type) ||
      !TemplateMatch::type_arguments(alias, args.size()))
    return {};
  DependentApplication result{&alias, std::move(loc)};
  for (auto &arg : args) {
    auto type = DependentType::parse(ctx, def, arg, depth);
    if (!type)
      return {};
    result.arguments.push_back(std::move(*type));
  }
  return result;
}

Result<Ty> DependentApplication::substitute(Context &ctx, const Template &def,
                                            const Scope &scope,
                                            Json *trace) const {
  Substitution substitution{ctx, def, scope, trace};
  auto result = substitution.call(*this, nullptr, 0);
  if (trace && substitution.expansions.size() > 1)
    (*trace)["expansions"] = std::move(substitution.expansions);
  return result;
}
} // namespace cf::front
