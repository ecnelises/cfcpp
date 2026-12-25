/* cf-test
purpose = "Expand C++26 template for over enclosing constexpr local/static arrays and std::array."
clauses = ["stmt.expand"]
years = [26]
mode = "run"
result = 42
*/
#include <array>

constexpr int test_enclosing() {
  constexpr int arr[] = {10, 12, 20};
  constexpr std::array<int, 2> pair = {15, 27};
  int sum = 0;
  template for (constexpr auto x : arr) {
    sum += x;
  }
  int sum2 = 0;
  template for (constexpr auto y : pair) {
    sum2 += y;
  }
  return sum == 42 && sum2 == 42 ? sum : 1;
}

static_assert(test_enclosing() == 42);

int main() { return test_enclosing(); }
