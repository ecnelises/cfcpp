/* cf-test
purpose = "The mixed equality operator is hidden from ordinary qualified lookup"
clauses = ["tuple.rel","basic.lookup.argdep"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
template <class T, class U>
concept Visible = requires(const T &t, const U &u) { std::operator==(t, u); };
static_assert(!Visible<std::tuple<int, int>, std::pair<int, int>>);
int main() { return 42; }
