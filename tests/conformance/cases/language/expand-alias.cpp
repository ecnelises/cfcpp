/* cf-test
purpose = "An alias in the init-statement is visible to the declaration and the body"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
int main() {
  std::array<int, 2> xs{20, 22};
  int sum = 0;
  template for (using T = int; T x : xs) {
    T a = x;
    sum += a;
  }
  return sum;
}
