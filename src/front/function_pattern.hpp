#pragma once
#include "front/ast.hpp"

namespace cf::front {
struct TemplateMatch;
bool pack_query(std::span<const Token> pattern, size_t index);
bool expands_parameter(const Tokens &parameter);
size_t array_declarator(const Tokens &form);
inline bool expands_parameter_list(const vector<Tokens> &parameters) {
  return !parameters.empty() && expands_parameter(parameters.back());
}

struct FunctionQualifiers {
  unsigned cv = 0;
  K reference = K::Void;
  bool variadic = false;
  bool vector_call = false;
  bool operator==(const FunctionQualifiers &) const = default;
};

// [temp.deduct.type] Match the member type and its class separately.
// The first cv entry belongs to the member pointer itself. Later entries
// qualify ordinary pointer layers outside the pointer-to-member.
struct MemberPointerPattern {
  Tokens member, owner;
  vector<unsigned> cv;
  K reference = K::Void;
  bool expansion = false;
  static std::optional<MemberPointerPattern> parse(const Tokens &form);
};

// One decomposition for deduction against a concrete function type and
// for the symbolic comparison of two transformed function types.
struct FunctionPattern {
  Tokens result, owner, exception;
  K indirection = K::Void, pointer_reference = K::Void;
  unsigned pointer_cv = 0;
  bool no_throw = false;
  FunctionQualifiers qualifiers;
  vector<Tokens> parameters;
  static std::optional<FunctionPattern> parse(const Tokens &form);
  bool has_deducible_parameter(const TemplateMatch &match) const;
};
} // namespace cf::front
