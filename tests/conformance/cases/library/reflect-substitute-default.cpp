/* cf-test
purpose = "Complete a class with a defaulted constant argument"
clauses = ["meta.reflection.substitute", "dcl.type.splice"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T, int N = 42> struct A {
  T value = N;
};
constexpr auto r = substitute(^^A, {^^int});
static_assert(r == ^^A<int, 42>);
int main() {
  typename[:r:] x{};
  return x.value;
}
