/* cf-test
purpose = "Preserve initializer order across indexed access and at."
clauses = ["deque.cons","sequence.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> d{5, 9, 28};
  return d[0] + d.at(1) + d[2];
}
