#pragma once
#include "front/ast.hpp"

namespace cf::front {
struct DependentAlias;
// A type-id starts with a fixed type, a positional parameter or a bound
// alias application. Each declarator operator retains its own source site.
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
  std::shared_ptr<const DependentAlias> nested;
  Cv cv;
  vector<Layer> layers;
  static std::optional<DependentType> parse(Context &ctx, const Template &def,
                                            std::span<const Token> tokens,
                                            unsigned depth = 0);
  Result<Ty> apply(TypeSystem &types, Ty argument) const;
  Result<Ty> substitute(TypeSystem &types, const Template &def,
                        const Scope &scope) const;
  bool equivalent(const DependentType &other) const;
};

// Retain the alias entity selected by definition-time lookup, even when
// deduction only sees the type to which the alias expands.
struct DependentAlias {
  const Template *pattern;
  Loc loc;
  vector<DependentType> arguments;
  static std::optional<DependentAlias> bind(Context &ctx, const Template &def,
                                            const Template &alias, Loc loc,
                                            const vector<Tokens> &args,
                                            unsigned depth = 0);
  Result<Ty> substitute(TypeSystem &types, const Template &def,
                        const Scope &scope, Json *trace = nullptr) const;
};
} // namespace cf::front
