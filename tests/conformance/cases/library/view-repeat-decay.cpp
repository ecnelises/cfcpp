/* cf-test
purpose = "An lvalue argument is decay-copied into a repeated object"
clauses = ["range.repeat.overview"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  int x = 42;
  auto r = std::views::repeat(x);
  x = 0;
  static_assert(std::same_as<decltype(*r.begin()), const int &>);
  return &r[4] == &r[20] ? r.front() : 0;
}
