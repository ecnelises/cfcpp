/* cf-test
purpose = "Preserve references through repeated extensions at both ends."
clauses = ["deque.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> d;
  int &x = d.emplace_back(42);
  for (int i = 0; i < 150; ++i) {
    d.push_back(i);
    d.push_front(-i);
  }
  return &x == &d[150] && d.front() == -149 && d.back() == 149 ? x : 1;
}
