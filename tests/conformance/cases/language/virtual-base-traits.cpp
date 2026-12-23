/* cf-test
purpose = "A virtual base affects layout and triviality without introducing virtual functions."
clauses = ["class.mi","meta.unary.prop","class.prop"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
struct A {};
struct B : virtual A {};
static_assert(!std::is_empty_v<B> && !std::is_standard_layout_v<B> &&
              !std::is_aggregate_v<B>);
static_assert(!std::is_trivially_copyable_v<B> && !std::is_trivial_v<B>);
static_assert(!std::is_polymorphic_v<B> && !std::has_virtual_destructor_v<B>);
int main() { return 42; }
