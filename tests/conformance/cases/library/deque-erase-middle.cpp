/* cf-test
purpose = "Return the successor when removing an interior run."
clauses = ["deque.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> d{5, 1, 2, 3, 4, 37};
  auto p = d.erase(d.begin() + 1, d.end() - 1);
  return d.size() == 2 && p == d.begin() + 1 ? *p + d[0] : 1;
}
