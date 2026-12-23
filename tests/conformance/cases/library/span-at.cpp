/* cf-test
purpose = "Bounds checked element access throws out_of_range and preserves valid access."
clauses = ["span.elem"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <span>
#include <stdexcept>
int main() {
  int a[]{1, 2};
  std::span s(a);
  try {
    return s.at(2);
  } catch (const std::out_of_range &) {
    return 40 + s.at(1);
  }
  return 0;
}
