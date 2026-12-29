#pragma once
#include "front/ast.hpp"

namespace cf::front {
// The biased 32-bit member displacement occupies 33 bits including
// its carry. Preserve a one-based anonymous union selector above it.
// Neither member pointer equality nor base adjustment observes that tag.
inline constexpr int anonymous_shift = 33;
inline constexpr int64_t displacement_mask =
    (int64_t{1} << anonymous_shift) - 1;

// Injected names in a Windows nameless struct can be separated from
// their enclosing class by more than one union or struct subobject.
struct MemberProjection {
  Vars path;
  int offset;
  unsigned selector;
};
vector<MemberProjection> member_projections(Record &record);
uint64_t data_member_bits(Ty type, Variable *field);

// Similarity ignores cv-qualifiers throughout a pointer chain.
// Record possible same-address subobjects for checked lifetime queries.
string similar_type_id(Ty type);
bool loses_array_bound(Ty source, Ty target);
string describe_type(ir::Module &module, Ty type);

// Record the layout once for both fixed member accesses and dynamically
// selected data members denoted by a pointer to member.
void describe_union(ir::Module &module, Record &record);
} // namespace cf::front
