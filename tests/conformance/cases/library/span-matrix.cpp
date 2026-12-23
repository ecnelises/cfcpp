/* cf-test
purpose = "The element of a multidimensional array view is the inner array."
clauses = ["span.deduct","span.elem"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  int a[][2]{{0, 40}, {2, 3}};
  std::span s(a);
  static_assert(std::is_same_v<decltype(s), std::span<int[2], 2>>);
  return s[0][1] + s[1][0];
}
