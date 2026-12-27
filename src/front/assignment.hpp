#pragma once
#include "front/ast.hpp"

namespace cf::front {
// Implicit special members have no body in the overload table. Their
// signatures participate in resolution alongside user-declared overloads,
// then the selected implicit operation is lowered by transfer_for.
enum class SpecialOperation { Construct, Assign };
class SpecialMemberCandidates {
  Variable copy_source{}, move_source{};
  Function copy, move;
  Overloads candidates;

public:
  SpecialMemberCandidates(TypeSystem &types, Ty type,
                          SpecialOperation operation, Overloads declared);
  SpecialMemberCandidates(const SpecialMemberCandidates &) = delete;
  SpecialMemberCandidates &operator=(const SpecialMemberCandidates &) = delete;
  const Overloads &all() const { return candidates; }
  bool implicit(const Function *fn) const { return fn == &copy || fn == &move; }
};
} // namespace cf::front
