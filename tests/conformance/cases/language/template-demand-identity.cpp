/* cf-test
purpose = "Type identity can be tested without forming the class definition."
clauses = ["temp.inst","meta.rel"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
template <class T> struct X {
  static_assert(sizeof(T) > 8);
};
using Y = X<int>;
static_assert(std::is_same_v<X<int>, Y>);
int main() { return 42; }
