/* cf-test
purpose = "A span can mutate an array and iterate a dynamic slice in a constant expression."
clauses = ["span.sub","span.elem","expr.const"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
constexpr int total() {
  int a[]{1, 20, 19};
  std::span s(a);
  s[2] += 2;
  int sum = 0;
  for (int i : s.subspan(0))
    sum += i;
  return sum;
}
static_assert(total() == 42);
int main() { return total(); }
