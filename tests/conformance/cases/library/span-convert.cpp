/* cf-test
purpose = "Conversion to a fixed extent and a const element type preserves the original storage."
clauses = ["span.cons","span.elem"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  int a[]{39, 1, 2};
  std::span<int, 3> x = a;
  std::span<int> y = x;
  std::span<const int, 3> z(y);
  return z.front() + z[1] + z.back();
}
