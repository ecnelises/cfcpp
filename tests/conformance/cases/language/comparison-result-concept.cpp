/* cf-test
purpose = "Both int and double satisfy the three-way comparable concept."
clauses = ["expr.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
static_assert(std::three_way_comparable<int>);
static_assert(std::three_way_comparable<double>);
int main() { return 42; }
