/* cf-test
purpose = "Track a reference and iterator across move construction."
clauses = ["deque.cons","container.requirements.general"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> d{1, 42};
  int *p = &d[1];
  auto it = d.begin() + 1;
  std::deque<int> b(static_cast<std::deque<int> &&>(d));
  return p == &b.back() && it == b.begin() + 1 ? *p : 1;
}
