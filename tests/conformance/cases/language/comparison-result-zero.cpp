/* cf-test
purpose = "Negative zero and positive zero are equivalent."
clauses = ["expr.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
static_assert((0.0 <=> -0.0) == std::partial_ordering::equivalent);
int main() { return (0.0 <=> 0.0) == 0 ? 42 : 0; }
