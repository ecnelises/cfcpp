/* cf-test
purpose = "Create an independent copy of a filled sequence."
clauses = ["deque.cons","container.requirements.general"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> d(2, 21);
  std::deque<int> e(d);
  d.clear();
  return e[0] + e[1];
}
