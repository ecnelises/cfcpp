/* cf-test
purpose = "A reference element disables default construction."
clauses = ["tuple.cnstr"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
using T = std::tuple<int &>;
static_assert(!std::is_default_constructible_v<T>);
int main() { return 42; }
