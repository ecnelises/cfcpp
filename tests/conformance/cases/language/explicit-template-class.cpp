/* cf-test
purpose = "Read the explicit condition from the enclosing class template."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor"]
mode = "run"
result = 42
*/
#include <type_traits>
template <bool B> struct C {
  int x;
  template <class T> explicit(B) C(T n) : x(n) {}
};
static_assert(!std::is_convertible_v<int, C<true>> &&
              std::is_convertible_v<int, C<false>>);
int main() {
  C<true> c(21);
  C<false> k = 21;
  return c.x + k.x;
}
