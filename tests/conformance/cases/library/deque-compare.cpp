/* cf-test
purpose = "Use lexicographical three-way comparison with a shared prefix."
clauses = ["deque.syn","container.requirements.general"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> a{1, 2}, b{1, 3};
  return a < b && b != a && (b <=> a) > 0 ? 42 : 1;
}
