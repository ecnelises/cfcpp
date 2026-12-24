/* cf-test
purpose = "Exclude a previously instantiated explicit constructor from implicit conversion."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor"]
mode = "run"
result = 42
*/
#include <type_traits>
struct C {
  int x;
  template <class T> explicit C(T x) : x(x) {}
};
static_assert(std::is_constructible_v<C, int> &&
              !std::is_convertible_v<int, C>);
int main() { return C(42).x; }
