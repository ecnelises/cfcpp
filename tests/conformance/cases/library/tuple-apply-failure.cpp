/* cf-test
purpose = "The traits reject non-tuple-like inputs and invalid arities without naming a result type"
clauses = ["meta.rel","meta.trans.other"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <tuple>
int plus(int, int);
using F = decltype(&plus);
static_assert(!std::is_applicable_v<F, int> &&
              !std::is_applicable_v<F, std::tuple<int>> &&
              !std::is_applicable_v<F, void>);
template <class T>
concept Call = requires { typename std::apply_result_t<F, T>; };
static_assert(!Call<std::tuple<int *>> && Call<std::pair<int, int>>);
int main() { return 42; }
