/* cf-test
purpose = "A finite range repeats the same value the specified number of times"
clauses = ["range.repeat.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  auto v = std::views::repeat(14, 3);
  int s = 0;
  for (int x : v)
    s += x;
  return s;
}
