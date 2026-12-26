#include "front/dependent.hpp"
#include <algorithm>

namespace cf::front {
void PackExpansion::add(size_t index, bool method) {
  Slot slot{index, method};
  if (std::ranges::find(slots, slot) == slots.end())
    slots.push_back(slot);
}

// [temp.variadic] Check all lengths before substituting the first element.
// In particular, a zero-length first pack cannot hide a nonempty second one.
size_t PackExpansion::width(const Template &def, const Scope &scope,
                            const Loc &loc,
                            const FunctionBindings *arguments) const {
  std::optional<size_t> count;
  for (auto slot : slots) {
    size_t size;
    if (slot.method) {
      auto pack = arguments ? arguments->expansion(slot.index) : nullptr;
      if (!pack)
        fail(loc, "unbound function parameter pack", "E.template.pack");
      size = pack->size();
    } else {
      auto &param = def.params.at(slot.index);
      auto it = scope.packs.find(param.name);
      if (it == scope.packs.end() || it->second.type != param.type)
        fail(loc, "unbound template parameter pack", "E.template.pack");
      size = it->second.names.size();
    }
    if (count && *count != size)
      fail(loc, "packs in the same expansion have different lengths",
           "E.template.pack");
    count = size;
  }
  return count.value_or(0);
}

void PackExpansion::select(const Template &def, Scope &scope, size_t position,
                           const Loc &loc,
                           vector<TemplateArgument> *bindings) const {
  for (auto slot : slots) {
    if (slot.method)
      continue;
    auto &param = def.params[slot.index];
    auto &name = scope.packs.at(param.name).names[position];
    auto *arg = bindings && slot.index < bindings->size()
                    ? &(*bindings)[slot.index]
                    : nullptr;
    if (param.type) {
      auto it = scope.names.find(name);
      if (it == scope.names.end() || !it->second)
        fail(loc, "unbound type pack element", "E.template.pack");
      scope.names[param.name] = it->second;
      if (arg)
        arg->type = it->second;
    } else {
      auto it = scope.vars.find(name);
      if (it == scope.vars.end() || !it->second || !it->second->folded)
        fail(loc, "unbound value pack element", "E.template.pack");
      scope.vars[param.name] = it->second;
      if (arg)
        arg->value = it->second->folded;
    }
  }
}

// An inner expansion sees the enclosing element bindings. Substituting it
// must leave those bindings intact for the rest of the enclosing pattern.
Result<void> ValueSubstitution::expand(const DependentValue &node,
                                       Args &out) const {
  try {
    auto &packs = *node.expansion;
    auto length = packs.width(definition, scope, node.loc, arguments);
    if (!length)
      return {};
    std::optional<Scope> local;
    vector<TemplateArgument> params, values;
    bool methods = false;
    for (auto slot : packs.slots) {
      if (slot.method)
        methods = true;
      else if (!local)
        local.emplace(scope);
    }
    if (methods && parameters)
      params = *parameters;
    if (bindings && local)
      values = *bindings;
    ValueSubstitution element{ctx, definition, local ? *local : scope,
                              self, owner, methods ? &params : parameters,
                              arguments, bindings && local ? &values : bindings,
                              unevaluated, enclosing_function, specialization};
    for (size_t i = 0; i < length; ++i) {
      if (local)
        packs.select(definition, *local, i, node.loc, &values);
      for (auto slot : packs.slots) {
        if (!slot.method)
          continue;
        if (slot.index >= params.size())
          params.resize(slot.index + 1);
        params[slot.index] = {nullptr, (*arguments->expansion(slot.index))[i]};
      }
      auto result = node.left->substitute(element);
      if (!result)
        return std::unexpected(result.error());
      out.push_back(*result);
    }
    return {};
  } catch (const Error &e) {
    return std::unexpected(e);
  }
}
} // namespace cf::front
