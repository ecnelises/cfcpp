/* cf-test
purpose = "Determine conversion explicitness from the destination type."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.fct"]
mode = "run"
result = 42
*/
#include <type_traits>
struct S {
  template <class T> explicit(sizeof(T) == 1) constexpr operator T() const {
    return 21;
  }
};
static_assert(!std::is_convertible_v<S, char> && std::is_convertible_v<S, int>);
int main() {
  S s;
  char a = static_cast<char>(s);
  int b = s;
  return a + b;
}
