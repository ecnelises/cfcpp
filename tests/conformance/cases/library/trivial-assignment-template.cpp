/* cf-test
purpose = "A forwarding assignment template specialized for the class is not a copy assignment operator."
clauses = ["class.prop","meta.unary.prop","class.default.ctor","class.copy.assign"]
mode = "constexpr"
*/
#include <type_traits>
struct T {
  int x;
  template <class U> T &operator=(U &&) { return *this; }
};
int f() {
  T a{1};
  T b{2};
  a = b;
  return a.x;
}
static_assert(std::is_trivially_copyable_v<T>);
static_assert(std::is_trivial_v<T>);
