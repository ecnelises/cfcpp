/* cf-test
purpose = "Local constexpr bindings retain references to the tuple's elements and copy array values."
clauses = ["dcl.struct.bind", "dcl.constexpr"]
mode = "run"
result = 42
years = [26]
*/
#include <tuple>
int main() {
  constexpr auto [x, y] = std::tuple{17, 25};
  constexpr int data[] = {x, y};
  constexpr auto [a, b] = data;
  static_assert(a == x && b == y);
  return a + b;
}
