/* cf-test
purpose = "Class deduction uses the declaring base and explicit arguments can require a derived member pointer."
clauses = ["meta.member","class.prop"]
mode = "constexpr"
*/
#include <type_traits>
struct A {
  int x;
};
struct B {
  int y;
};
struct C : A, B {};
static_assert(std::is_pointer_interconvertible_with_class(&C::y));
static_assert(!std::is_pointer_interconvertible_with_class<C, int>(&C::y));
static_assert(std::is_corresponding_member(&C::x, &C::y));
static_assert(!std::is_corresponding_member<C, C, int, int>(&C::x, &C::y));
