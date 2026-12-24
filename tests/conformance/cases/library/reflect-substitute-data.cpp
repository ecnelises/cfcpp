/* cf-test
purpose = "Use the value of a structural parameter after substitution"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S {
  int n;
};
template <S V> struct X {
  static constexpr int n = V.n;
};
constexpr auto ty = substitute(^^X, {reflect_constant(S{42})});
int main() { return [:ty:] ::n; }
