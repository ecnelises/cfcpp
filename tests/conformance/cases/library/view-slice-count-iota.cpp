/* cf-test
purpose = "A random access iterator with prvalue references yields a subrange"
clauses = ["range.counted"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  auto i = std::views::iota(40).begin();
  auto v = std::views::counted(i, 2);
  return *v.begin() + v.size();
}
