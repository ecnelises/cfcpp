/* cf-test
purpose = "A reference member deletes the implicit default constructor while allowing trivial copy construction."
clauses = ["class.prop","meta.unary.prop","class.default.ctor","class.copy.ctor"]
mode = "constexpr"
*/
#include <type_traits>
struct Ref {
  int &r;
};
static_assert(std::is_trivially_copyable_v<Ref>);
static_assert(!std::is_trivial_v<Ref>);
static_assert(!std::is_trivially_copyable_v<int &>);
static_assert(!std::is_trivial_v<int &>);
