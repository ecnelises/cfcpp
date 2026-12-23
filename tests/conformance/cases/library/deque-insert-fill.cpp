/* cf-test
purpose = "Copy from an aliased element while making space at the nearer end."
clauses = ["deque.modifiers","sequence.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> d{5, 7, 11, 13};
  auto p = d.insert(d.cbegin() + 1, 3, d.back());
  return p == d.begin() + 1 && d.size() == 7 && d[4] == 7 ? *p + d[2] + d[3] + 3
                                                          : 1;
}
