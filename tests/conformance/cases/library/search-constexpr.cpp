/* cf-test
purpose = "Invoke a default searcher in a constant expression"
clauses = ["alg.search","func.search.default"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <functional>
constexpr int p[] = {2, 3}, a[] = {1, 2, 3};
constexpr std::default_searcher s(p, p + 2);
static_assert(std::search(a, a + 3, s) == a + 1);
int main() { return 42; }
