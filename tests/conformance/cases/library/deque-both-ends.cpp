/* cf-test
purpose = "Grow at both ends and remove the last element."
clauses = ["deque.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> d;
  d.push_back(20);
  d.push_front(22);
  d.push_back(0);
  d.pop_back();
  return d.front() + d.back();
}
