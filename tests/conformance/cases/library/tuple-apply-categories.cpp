/* cf-test
purpose = "The traits preserve both callable and argument value categories"
clauses = ["tuple.apply","meta.rel"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <tuple>
struct F {
  int operator()(int &&a) && noexcept { return a; }
};
using T = std::tuple<int>;
static_assert(std::is_applicable_v<F, T> && !std::is_applicable_v<F &, T> &&
              !std::is_applicable_v<F, T &>);
int main() {
  T t(42);
  return std::apply(F{}, std::move(t));
}
