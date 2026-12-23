#pragma once
#include "front/ast.hpp"

namespace cf::front {
// Implicit special members have no body in the overload table. Their
// signatures participate in resolution alongside user-declared operators,
// then the selected implicit operation is lowered by transfer_for.
class AssignmentCandidates {
  Variable copy_source{}, move_source{};
  Function copy, move;
  Overloads candidates;

public:
  AssignmentCandidates(TypeSystem &types, Ty type, Overloads declared);
  AssignmentCandidates(const AssignmentCandidates &) = delete;
  AssignmentCandidates &operator=(const AssignmentCandidates &) = delete;
  const Overloads &all() const { return candidates; }
  bool implicit(const Function *fn) const { return fn == &copy || fn == &move; }
};
} // namespace cf::front
