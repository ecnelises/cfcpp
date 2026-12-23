/* cf-test
purpose = "Subspans share writes with their source and with overlapping subviews."
clauses = ["span.sub","span.elem"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  int a[]{0, 2, 4, 5};
  std::span<int> s(a);
  s.last(2).front() = 40;
  return s.first(2).back() + s.subspan(2, 1).back();
}
