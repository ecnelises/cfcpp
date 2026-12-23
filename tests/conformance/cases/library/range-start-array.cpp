/* cf-test
purpose = "Locate both ends of an array and preserve the exception specification"
clauses = ["range.access.begin","range.access.end"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[] = {20, 22};
  static_assert(noexcept(std::ranges::begin(a)));
  return std::ranges::end(a) - std::ranges::begin(a) == 2
             ? *std::ranges::begin(a) + std::ranges::end(a)[-1]
             : 0;
}
