/* cf-test
purpose = "Declare a fresh constexpr binding for each list element"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
#include <type_traits>
int main() {
  template for (constexpr auto [a, b] : {std::array<int, 2>{21, 21}}) {
    static_assert(a + b == 42);
    return a + b;
  }
}
