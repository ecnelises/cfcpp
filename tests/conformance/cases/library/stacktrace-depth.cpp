/* cf-test
purpose = "Apply skip and depth to recursive calls and compare frame counts before frame values."
clauses = ["stacktrace.basic.cons", "stacktrace.basic.cmp", "stacktrace.basic.obs", "stacktrace.entry.cmp"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <stacktrace>
using S = std::stacktrace;
S recurse(int n) {
  if (n == 0)
    return S::current(1, 3);
  return recurse(n - 1);
}
int main() {
  if (!S::current(0, 0).empty() || !S::current(std::size_t(-1)).empty() ||
      !S::current(1).empty())
    return 1;
  auto x = recurse(6);
  if (x.size() != 3 || x[0] != x[1] || x[1] != x[2] ||
      x[0].description() != "recurse")
    return 2;
  auto y = S::current();
  return y < x && x > y && y.size() == 1 && *x.crbegin() == x.at(0) &&
                 x.crend() - x.rbegin() == 3
             ? 42
             : 3;
}
