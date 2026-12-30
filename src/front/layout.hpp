#pragma once
#include "front/ast.hpp"

namespace cf::front {
bool empty_class(Ty type);
// Storage occupied by an embedded base, independent of sizeof(Base).
int base_extent(Ty type, const Target &target);
bool standard_layout(Ty type);
bool layout_compatible(Ty a, Ty b, const Dialect &dialect);
int64_t common_bits(Ty a, Ty b, const Dialect &dialect);
vector<int> member_relation_offsets(Ty first, Ty second,
                                    const Dialect &dialect);
// [intro.memory] Maximal run of adjacent nonzero-width bit-fields.
struct BitGroup {
  Variable *first, *last;
};
BitGroup bit_group(Variable *field);
int field_alignment(Ty type, int packing);
int access_packing(const Variable &field);
void align_base(Record &record, Variable &base);
// Place non-virtual bases, members and an optional vbptr.
// Returns true if a base supplies the primary vfptr.
bool place_microsoft_bases(Record &record, const Target &target);
void place_virtual_bases(Record &record, const Target &target);
void place_field(Record &record, Variable &field, const Target &target);
void finish_layout(Record &record, const Target &target);
void observe_layout(Context &ctx, const Record &r, string_view origin);
} // namespace cf::front
