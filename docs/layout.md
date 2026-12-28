# Class Layout and Bit-Fields

The project implements the core semantics of standard layout conditions, layout compatibility determination, and bit-fields in accordance with [class.prop](https://timsong-cpp.github.io/cppwp/n5050/class.prop), [class.mem.general](https://timsong-cpp.github.io/cppwp/n5050/class.mem.general), and [class.bit](https://timsong-cpp.github.io/cppwp/n5050/class.bit). Different compilers, platforms, or options may make different choices for implementation-defined behavior.

## Query Layout

~~~sh
printf '%s\n' 'struct Flags { unsigned mode : 3, count : 6; };' |
  cfcpp --emit-ast -
~~~

Each named member has a size in bytes `offset`. Bit-fields additionally have a declared width `bit_width` and an offset `bit_shift` from the least significant bit of the allocation unit. The width does not change the member type. Unnamed bit-fields participate in layout and common initial sequences but do not occupy an element position in aggregate initialization.

* `offsetof(T, a[1].x)` Evaluates based on the target member offset and array stride, and performs member lookup and access control. Bit-fields do not have an addressable value.
* The empty base class subobject of a standard-layout class shares its starting address with the first non-static data member. When checking for type conflicts between the base class and the first member, the check recursively examines nested classes, array elements, and each alternative member of a union.
* `is_standard_layout`, `is_layout_compatible`, `is_pointer_interconvertible_base_of`, `is_corresponding_member`, and `is_pointer_interconvertible_with_class` use the same [layout to compute](../src/front/layout.cpp).

## Declared alignment

The [declarator parser](../src/front/declarator.cpp) distinguishes
a type-id in `alignas` from an integral constant expression, including a
[qualified member](../tests/conformance/cases/templates/alignas-qualified-value.cpp).
A reference denotes its referred-to type. An array with unknown bound
uses the alignment of its complete element type. Expression operands
can use an unambiguous implicit conversion to an integral or unscoped
enumeration type. See [dcl.align](https://timsong-cpp.github.io/cppwp/n4950/dcl.align),
[expr.alignof](https://timsong-cpp.github.io/cppwp/n4950/expr.alignof) and
[expr.const](https://timsong-cpp.github.io/cppwp/n4950/expr.const).

The implemented targets support power-of-two requests up to 4096 bytes.
Zero adds no alignment. The strictest nonzero request must be at
least as strong as the natural alignment. The frontend keeps track
of an explicit zero when checking the declaration site and matching
definitions with [earlier declarations](../tests/conformance/cases/language/alignas-redeclarations.cpp)
in the same translation unit. These checks cover named classes and
ordinary variables. They do not cover all template redeclarations
or declarations compiled in isolation.

A stronger alignment on an object leaves its type unchanged.
[Lowering](../src/front/lower.hpp) passes the requirement on an
automatic object to the CFIR allocation. The [IR regression](../tests/run.py)
checks the emitted requests for the VM, x86-64, AArch64, RISC-V and
WebAssembly.

## Non-virtual bases on Microsoft x64

On `x86_64-windows-msvc`, classes without virtual bases place the
bases with a leading virtual function pointer first, in declaration
order within each group. The first such base supplies the primary
pointer. The [mixed object and DLL test](../tests/abi/msvc_virtual_layout.cpp)
compares pointers, ordinary and bit-field members, array strides and
calls through both dispatch tables. [Construction and destruction](../tests/conformance/cases/language/polymorphic-base-order.cpp)
still follow the order prescribed by [class.base.init](https://timsong-cpp.github.io/cppwp/n5050/class.base.init).

An empty base can share storage with the next member. Consecutive
empty bases can require padding. A [trailing empty base](../tests/conformance/cases/language/empty-base-trailing.cpp)
must have an address inside the complete object. In the single-pointer
example MSVC 19.52 gave the constructor and static conversion byte 7,
but returned byte 8 from an RTTI cross-cast. cfcpp uses byte 7 for all
three operations. Avoid exchanging RTTI for such classes across runtimes.

cfcpp preserves the common address of the bases of a standard-layout
class, and keeps [similar subobjects](../tests/conformance/cases/language/empty-base-distinct-array.cpp)
distinct, including nested array elements. Some MSVC layouts differ
on these boundaries. See [intro.object](https://timsong-cpp.github.io/cppwp/n5050/intro.object)
and [class.mem.general](https://timsong-cpp.github.io/cppwp/n5050/class.mem.general).

## Implementation-defined choice for bit-field

All current targets use little-endian byte order. Allocation units utilize the storage size and alignment of the declared type, with enumerations using their underlying type. Adjacent non-zero-width bit-fields within the same structure share a single unit if their sizes are consistent and sufficient remaining bits are available, placed from least significant to most significant bits. A single field does not span across units. An anonymous zero-width field terminates the current unit and aligns the subsequent starting position to the type of that field. Bits exceeding the capacity of the declared type serve as padding. During writes, the storable low-order bits are preserved, and signed integer fields are read out as two's complement.

This selection is used for code generated by cfcpp. When exchanging binary records with other compilers, particularly for mixed-size fields, bit fields adjacent to ordinary members, and ultra-wide fields, ABI verification on a per-target basis is required. Empty non-static data members marked `[[no_unique_address]]` can overlap offset zero or subsequent non-empty storage, advancing to the next aligned offset only when another subobject of the same type already occupies that offset. Storing a prvalue empty class writes no bytes so overlapping members remain intact.

## Reading and Assignment

`const T&` Binds to a temporary copy of the bit-field. Prefix updates, assignments, comma expressions, structured bindings, and conditional expressions can preserve the bit-field property. A conditional expression can select between fields of different widths or between a field and a regular member. The frontend evaluates the condition only once and preserves the position and width of the selected field.

[Native path](../src/front/lower_bits.cpp) expands accesses into ordinary loads, shifts, masks, and stores. The target's `load_bits` and `store_bits` preserve the value width `imm` and starting bit `extra` in CFIR. The result type of the load or the second operand of the store operation specifies the allocation unit size. The IR verifier checks field ranges and operand types.

[The virtual machine](vm.md) records the initialization state of each bit. Independent tool tests cover JSON round-trips, corrupted bit ranges, execution after optimization, and common initial sequences of unions. Language positive examples are found in [conditional expressions](../tests/conformance/cases/language/bit-field-conditional-once.cpp) and [constant evaluation](../tests/conformance/cases/language/bit-field-image.cpp), while examples executed only by the VM are in [partial initialization](../tests/conformance/cases/vm/bit-field-partial.cpp).

## Virtual base class

[The inheritance graph](../src/front/inheritance.cpp) preserves the
order, access and virtual inheritance markers of direct bases. The
most derived class contains one subobject for each virtual base type
in depth-first, left-to-right initialization order. The last virtual
edge and the ordinary path below it identify a subobject. An ordinary
base and a virtual base of the same type can coexist.

On `x86_64-windows-msvc`, the [layout pass](../src/front/layout.cpp) reuses
the first available non-virtual base's vbptr or inserts one after the
ordinary bases. Inherited slots keep their indices even if a new
virtual base is initialized first. [Lowering](../src/front/dispatch.cpp)
emits one read-only table per physical vbptr of the complete object.
Entry zero points back to the subobject that introduced the vbptr.
The other entries are signed 32-bit byte displacements from the
address of that pointer. A [shared root](../tests/conformance/cases/language/virtual-base-outer-address.cpp)
can precede both arms in memory.

An empty virtual base may share its byte offset with a different
base. The [conversion](../tests/conformance/cases/language/virtual-base-empty-path.cpp)
follows the last virtual edge on the selected inheritance path.
A second most-derived class can put the same two bases at distinct
offsets, including displacements of opposite signs. On Microsoft x64
a terminal empty virtual base can have a vbtable offset equal to the
complete size. No storage is accessible there. The [Windows checks](windows.md)
describe the limits of this ABI choice.

A [polymorphic arm](../tests/abi/msvc_virtual_polymorphic.cpp) can
have its first vfptr in shared storage. Overriding a virtual function
there can reuse its slot. Introducing a new virtual function requires
a primary vfptr in the non-virtual part. The selected slot can require
a second adjustment inside the virtual base. A covariant override
can add a slot for calls with the new return type.

For the default Microsoft construction displacement policy, the
[dispatch pass](../src/front/inheritance.cpp) tracks which shared bases
need a signed displacement immediately before the subobject. The
constructor stores the difference between the actual and standalone
positions. cfcpp also puts private construction-table addresses
*before* the vbtable address point. The public displacements retain
their indices. Cross-compiler calls in the tests use fully constructed
objects. The constructor and destructor still belong to the provider.

Other targets retain private links. A conversion of a null pointer
skips the load in both representations. The constant evaluator bounds
a base by its embedded extent and resolves a virtual adjustment against
the actual containing object. This also applies while constructing a
[static result](../tests/conformance/cases/language/constant-result-virtual-phase.cpp).
Independent definition indexes compare vbtable indices as well as
member and link offsets.

* [Construction and destruction](../src/front/lower_stmt.cpp) distinguish complete objects from base class subobjects. Only the most derived class executes virtual base class initializers, and even the side effects of arguments are subject to this restriction. When a constructor throws an exception, cleanup is performed in the reverse order of the constructed subobjects.
* [Virtual calls](../src/front/dispatch.cpp) select the final overrider based on the subobject and adjust `this`. During construction and destruction, the dispatch table switches to the one corresponding to the current phase. Copying and moving re-establish the target's links. Covariant pointer and reference return types are supported, emitting local return-adjusting thunks for nonzero or virtual base offsets (preserving `nullptr` and propagating exceptions before adjustment). Support for complex member name dominance rules, cross-translation-unit ABI, and over-aligned types still needs to be extended.
* In C++26, the `std::is_virtual_base_of` and `std::is_virtual_base_of_v` queries inspect the inheritance graph without requiring the base class to be publicly accessible. `__cpp_lib_is_virtual_base_of` is `202406L`. The construction and destruction restrictions for `constexpr` in C++20 and C++23 are evaluated according to the respective version's [dcl.constexpr], while C++26 handles them in accordance with N5050.
