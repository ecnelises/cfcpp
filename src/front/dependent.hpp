#pragma once
#include "front/ast.hpp"

namespace cf::front {
struct DependentApplication;
// A type-id starts with a fixed type, a positional parameter or a bound
// template-id. Each declarator operator retains its own source site.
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
  std::shared_ptr<const DependentApplication> nested;
  Cv cv;
  vector<Layer> layers;
  static std::optional<DependentType> parse(Context &ctx, const Template &def,
                                            std::span<const Token> tokens,
                                            unsigned depth = 0);
  Result<Ty> apply(TypeSystem &types, Ty argument) const;
  Result<Ty> substitute(Context &ctx, const Template &def,
                        const Scope &scope) const;
  bool equivalent(const DependentType &other) const;
};

// Retain the entity selected by definition-time lookup even if deduction
// only sees the type to which an alias expands.
struct DependentApplication {
  const Template *pattern;
  Loc loc;
  // Only the explicit arguments belong to the enclosing template. Refer to
  // each omitted argument through its parameter, preserving a shared graph.
  vector<DependentType> arguments;
  size_t arity() const;
  const DependentType &argument(size_t index) const;
  static std::optional<DependentApplication>
  bind(Context &ctx, const Template &def, const Template &alias, Loc loc,
       const vector<Tokens> &args, unsigned depth = 0);
  Result<Ty> substitute(Context &ctx, const Template &def, const Scope &scope,
                        Json *trace = nullptr) const;
};
} // namespace cf::front
