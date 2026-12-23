/* cf-test
purpose = "An empty tuple calls a nullary function and retains its throwing specification"
clauses = ["tuple.apply","meta.rel"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <tuple>
int answer() { return 42; }
static_assert(std::is_applicable_v<decltype(answer), std::tuple<>> &&
              !std::is_nothrow_applicable_v<decltype(answer), std::tuple<>>);
int main() { return std::apply(answer, std::tuple<>{}); }
