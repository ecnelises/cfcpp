/* cf-test
purpose = "Derived-from requires a public unambiguous base and permits cv-qualified types"
clauses = ["concept.derived"]
mode = "constexpr"
*/
#include <concepts>
struct A {};
struct B : A {};
struct C : private A {};
struct D : A {};
struct E : B, D {};
static_assert(std::derived_from<const B, volatile A> &&
              !std::derived_from<C, A> && !std::derived_from<E, A>);
