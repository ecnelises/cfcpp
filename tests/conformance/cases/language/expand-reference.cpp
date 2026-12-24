/* cf-test
purpose = "Keep a temporary range alive for constexpr element references"
clauses = ["stmt.expand", "class.temporary"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
int main() {
  int sum = 0;
  template for (constexpr auto const &n : std::array{20, 22}) {
    static_assert(n > 0);
    sum += n;
  }
  return sum;
}
