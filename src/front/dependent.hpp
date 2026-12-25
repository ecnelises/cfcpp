#pragma once
#include "front/ast.hpp"

namespace cf::front {
// The supported type-id grammar has a fixed type or a parameter as its
// leaf. Apply the declarator operators inside out after deduction. Keep the
// operator's own site for immediate-context diagnostics.
struct DependentType {
  struct Cv {
    bool constant = false, vol = false;
    bool operator==(const Cv &) const = default;
  };
  struct Layer {
    K kind;
    Loc loc;
    Cv cv;
  };
  Loc loc;
  Ty fixed = nullptr;
  std::optional<size_t> parameter;
  Cv cv;
  vector<Layer> layers;
  static std::optional<DependentType>
  parse(TypeSystem &types, const Template &def, std::span<const Token> tokens);
  Ty binding(const Template &def, const Scope &scope) const;
  Result<Ty> substitute(TypeSystem &types, Ty argument) const;
  bool equivalent(const DependentType &other) const;
};

// Retain the alias entity selected by definition-time lookup, even when
// deduction only sees the type to which the alias expands.
struct DependentAlias {
  const Template *pattern;
  Loc loc;
  vector<DependentType> arguments;
  static std::optional<DependentAlias> bind(TypeSystem &types,
                                            const Template &def,
                                            const Template &alias, Loc loc,
                                            const vector<Tokens> &args);
  Result<Ty> substitute(TypeSystem &types, const Template &def,
                        const Scope &scope) const;
};
} // namespace cf::front
