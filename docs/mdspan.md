# Multidimensional views

The [mdspan header](../lib/c++/include/mdspan) provides the
[C++23 multidimensional view](https://timsong-cpp.github.io/cppwp/n4950/mdspan)
and [C++26 slicing facilities](https://timsong-cpp.github.io/cppwp/n5050/mdspan.sub).
A view stores a handle, a mapping and an accessor. The caller manages the
storage lifetime. An element access maps the indices to a single offset
and passes that offset and the handle to the accessor.

## Extents and layouts

[Extents](../lib/c++/include/__cf/mdspan_extents) store only the dynamic
bounds as index values. A compile-time table maps each dynamic axis to
its slot. Rank zero denotes one scalar. A positive rank with a zero bound
denotes an empty view. The product of the bounds gives the logical size.
The mapping's required span size counts storage through its last reachable
offset, including any gaps and excluding trailing padding.

| Layout | Offset calculation |
|---|---|
| [layout_left and layout_right](../lib/c++/include/__cf/mdspan_layout) | The first or last axis has unit stride. Each slower stride multiplies the faster bounds. |
| [layout_stride](../lib/c++/include/__cf/mdspan_stride) | Sum the products of indices and explicit strides. |
| [Padded layouts](../lib/c++/include/__cf/mdspan_padded) in C++26 | Round the fastest bound up to a multiple of the padding value to get the next stride. |

The [view](../lib/c++/include/__cf/mdspan_view) accepts an index pack,
a fixed span, or an array. C++26 `at` checks for negative and oversized
indices before conversion to the index type. The
[aligned accessor](../lib/c++/include/__cf/mdspan_accessor) hands off to a
default accessor when a slice starts at an interior pointer.

## Slicing in C++26

```cpp
#include <mdspan>

int main() {
  int data[60]{};
  std::mdspan<int, std::extents<int, 3, 4, 5>> cube(data);
  auto plane = std::submdspan(cube, std::full_extent, 2, std::full_extent);
  auto odds = std::submdspan(plane, 1, std::range_slice{1, 5, 2});
  odds[1] = 42;  // cube[1, 2, 3], which is data[33]
  return data[33] == 42 ? 0 : 1;
}
```

[Canonicalization](../lib/c++/include/__cf/mdspan_slices) converts scalar
indices and the components of a slice to the source index type. Constant
indices keep their values in the type. A `range_slice` uses a half-open
interval, while an `extent_slice` gives a count. For a nonempty interval
the count is one plus the quotient of the interval length minus one and
the stride. This also works when the upper endpoint is the largest
representable index.

[Subextents](../lib/c++/include/__cf/mdspan_subextents) discard collapsed
axes and retain full static bounds and constant counts. The
[mapping function](../lib/c++/include/__cf/mdspan_submap) checks whether
the selected axes remain contiguous in storage order. It keeps a dense
layout where possible. If only the second retained stride needs padding,
the new mapping inherits the original pitch. Other selections carry
explicit strides. The example above has a row pitch of 20 in `plane`
and an element stride of 2 in `odds`. A slice starting at an end bound
uses the source's required span size as its offset. A
[custom layout](../tests/conformance/cases/library/mdspan-sub-custom.cpp)
can supply its own `submdspan_mapping` by argument-dependent lookup.

Two draft details affect observable behavior. The implementation follows
the [corrected field order](https://eel.is/c++draft/mdspan.sub.helpers)
for an explicit count, preserving both offset and extent. For a rank-one
padded source with a non-unit selection step, it uses a
[strided view](../tests/conformance/cases/library/mdspan-sub-rank-one.cpp)
to preserve the selected addresses. The unconditional rank-one dense
case in [N5050](https://timsong-cpp.github.io/cppwp/n5050/mdspan.sub.map.rightpad)
cannot represent such a selection.

## Verification and limits

The [native model](../tests/programs/mdspan_slices.cpp) calculates physical
offsets independently for five source layouts. It checks every selected
address and nested selections through planes. Run both optimization levels
and the clause tests with the following commands.

```sh
python3 tests/run.py build/bin -k mdspan
python3 tests/conformance/run.py --bin build/bin --strict --filter /mdspan-
```

Explicit stride inputs must satisfy the layout's uniqueness and ordering
preconditions. The implementation checks positive strides and representable
span sizes but does not search for a valid permutation. For empty selections
that would produce zero explicit strides it uses one for those unobservable
strides. Complete diagnostics for unusual user-defined index conversions,
custom policies, and alignment beyond the target's supported object
alignment still need work.
