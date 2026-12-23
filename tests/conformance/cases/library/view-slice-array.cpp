/* cf-test
purpose = "The counted customization point decays an array argument"
clauses = ["range.counted"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{10, 42};
  auto r = std::views::counted(a, 2);
  return r[1];
}
