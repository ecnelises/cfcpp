/* cf-test
purpose = "Accumulate applies a binary operation in input order starting with init."
clauses = ["accumulate"]
mode = "constexpr"
*/
#include <numeric>
constexpr int digits[] = {1, 3, 2};
static_assert(std::accumulate(digits, digits + 3, 0, [](int n, int v){return n * 10 + v;}) == 132);
