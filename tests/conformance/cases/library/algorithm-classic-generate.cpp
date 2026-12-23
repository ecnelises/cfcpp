/* cf-test
purpose = "Generate a counted range and apply conditional replacement and copying."
clauses = ["alg.generate","alg.replace"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <compare>
int main() {
  int n = 0;
  int a[3], b[3];
  auto end = std::generate_n(a, 3, [&]() { return ++n; });
  std::replace_if(a, end, [](int x) { return x == 1; }, 40);
  auto out = std::replace_copy(a, end, b, 3, 0);
  return out == b + 3 && b[2] == 0 ? b[0] + b[1] : 1;
}
