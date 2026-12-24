#pragma once

namespace cf::ir::byte_state {
// The byte tag separates lack of a value from lack of a live object.
// InactiveMember is storage for an inactive field of a live class.
// Unlike an inactive array element, an ordinary class field is still
// a constituent of that class for [basic.memobj].
enum State : char {
  Uninitialized = 0,
  Initialized = 1,
  // [basic.indet] Representation copies preserve the category of
  // each byte, even when the destination has different storage.
  Erroneous = 2,
  Inactive = 3,
  InactiveMember = 4,
  // A destructor ends the lifetime without clearing the storage.
  // [obj.lifetime] may later determine a new value from those bytes.
  Retained = 5
};

// For live storage, known and indeterminate bits form disjoint masks.
// A bit in neither mask is erroneous. Keep these operations independent
// of the sparse representation so the same code can be checked in CFIR.
using Mask = unsigned char;

static constexpr Mask deposit(Mask before, Mask incoming, Mask selected) {
  return (before & ~selected) | (incoming & selected);
}
static constexpr Mask update(Mask before, Mask selected, State incoming,
                             State category) {
  return deposit(before, incoming == category ? 0xff : 0, selected);
}
static constexpr bool mixed(Mask known, Mask indeterminate) {
  return known != 0xff && indeterminate != 0xff && (known || indeterminate);
}
static constexpr State observe(Mask known, Mask indeterminate, Mask selected,
                               State prior = Initialized) {
  if (indeterminate & selected)
    return Uninitialized;
  if (prior == Initialized && (known & selected) != selected)
    return Erroneous;
  return prior;
}
} // namespace cf::ir::byte_state
