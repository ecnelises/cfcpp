/* cf-test
purpose = "The only copy assignment operator of a field is unavailable and prevents the enclosing operation."
clauses = ["class.copy.assign", "special", "temp.constr.order", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T>
concept One = sizeof(T) > 0;
template<class T>
concept Wide = One<T> && (sizeof(T) > 4);
template<class T> struct X {
  int n;
  X() = default;
  X &operator=(const X &)
    requires Wide<T>
  {
    n = 1;
    return *this;
  }
};
struct Field {
  X<int> value;
};
int main() {
  using Y = Field;
  static_assert(!std::is_assignable_v<Y &, const Y &>);
  return 42;
}
