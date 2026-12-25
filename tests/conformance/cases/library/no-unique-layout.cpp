/* cf-test
purpose = "A mismatch in no_unique_address ends the common initial sequence"
reference_requires = {__cpp_lib_is_layout_compatible = 201907}
clauses = ["class.mem", "dcl.attr.nouniqueaddr", "meta.rel", "meta.member"]
mode = "constexpr"
*/
#include <type_traits>
struct A { int x; [[no_unique_address]] int y; int z; };
struct B { int i, j, k; };
static_assert(!std::is_layout_compatible_v<A, B>);
static_assert(std::is_corresponding_member(&A::x, &B::i));
static_assert(!std::is_corresponding_member(&A::y, &B::j));
static_assert(!std::is_corresponding_member(&A::z, &B::k));
