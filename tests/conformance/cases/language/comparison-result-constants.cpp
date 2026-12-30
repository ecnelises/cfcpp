/* cf-test
purpose = "A comparison category's named values compare against a literal zero."
clauses = ["expr.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
static_assert(std::strong_ordering::less < 0 &&
              std::strong_ordering::equal == 0);
int main() { return std::strong_ordering::greater > 0 ? 42 : 1; }
