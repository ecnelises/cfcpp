/* cf-test
purpose = "A NaN on the left yields the unordered category."
clauses = ["expr.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
#include <bit>
int main() {
  double x = std::bit_cast<double>(0x7ff8000000000000ULL);
  return (x <=> 1.) == std::partial_ordering::unordered ? 42 : 1;
}
