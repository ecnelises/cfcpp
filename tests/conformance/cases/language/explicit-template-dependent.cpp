/* cf-test
purpose = "Determine constructor explicitness after substituting the parameter type."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor"]
mode = "run"
result = 42
*/
#include <type_traits>
struct C {
  int x;
  template <class T> explicit(sizeof(T) == 1) constexpr C(T i) : x(i) {}
};
static_assert(!std::is_convertible_v<char, C> && std::is_convertible_v<int, C>);
static_assert(std::is_constructible_v<C, char>);
int main() {
  C a(char(21));
  C b = 21;
  return a.x + b.x;
}
