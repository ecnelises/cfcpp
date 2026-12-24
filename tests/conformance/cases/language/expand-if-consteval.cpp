/* cf-test
purpose = "Calculate the distance at translation and produce the actual elements at runtime"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
constexpr std::array<int, 2> distance() {
  if consteval {
    return {10, 30};
  } else {
    return {20, 22};
  }
}
int main() {
  int n = 0;
  template for (int v : distance()) { n += v; }
  return n;
}
