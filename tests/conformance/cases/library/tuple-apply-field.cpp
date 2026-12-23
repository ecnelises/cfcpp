/* cf-test
purpose = "Applying a data member pointer preserves lvalue and xvalue categories"
clauses = ["meta.rel","meta.trans.other","tuple.apply"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <tuple>
struct X {
  int n;
};
using F = decltype(&X::n);
using T = std::tuple<X>;
static_assert(std::is_same_v<std::apply_result_t<F, T &>, int &>);
static_assert(std::is_same_v<std::apply_result_t<F, T>, int &&>);
int main() {
  T a(X{40});
  std::apply(&X::n, a) += 2;
  return std::get<0>(a).n;
}
