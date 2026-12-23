# Numeric arrays

The [valarray header](../lib/c++/include/valarray) implements the
[numeric array operations](https://timsong-cpp.github.io/cppwp/n4950/valarray.syn)
in each language mode. All specializations store contiguous objects, including
`valarray<bool>`. Equal-length copy assignment updates existing elements.
Move construction transfers their storage. C++20 and C++23 provide free
`begin` and `end` overloads. C++26 provides member iterators and the generic
range access functions use them.

The arithmetic, logical, comparison and math functions produce concrete
arrays. Scalar arguments are converted to the element type. Math calls
participate in argument-dependent lookup, including for [user-defined
elements](../tests/conformance/cases/library/valarray-adl.cpp).
Intermediate arrays can allocate, and chained expressions can require
multiple passes over the data.

## Selection order and ownership

A const selection copies its elements. A mutable selection holds a pointer
into the source and writes through to it. The source must remain alive and
retain its storage. A regular slice stores its start, length and stride.
Mask and indirect selections record the selected indices in order.
A [generalized slice](https://eel.is/c++draft/class.gslice) enumerates the
Cartesian product with the last dimension varying fastest. These three
selectors use additional storage proportional to the number of selected
elements. Copying values between two proxies first saves the source
elements.

The [regression program](../tests/programs/valarray_selections.cpp) compares
three-dimensional selection against explicit nested loops, reverses the
indices for indirect updates, applies a mask and checks circular shifts
against the original index arithmetic. Run it after building with

```sh
python3 tests/run.py build/bin Source.test_valarray_selections
```

The implementation checks element bounds and sizes for paired arithmetic.
It assumes valid selector indices and does not diagnose all invalid
aliasing or repeated destinations in a selection.
