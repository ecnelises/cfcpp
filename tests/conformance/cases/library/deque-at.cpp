/* cf-test
purpose = "Throw out_of_range from both mutable and const checked subscripting."
clauses = ["sequence.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
#include <stdexcept>
int main() {
  std::deque<int> d{42};
  const auto &c = d;
  try {
    d.at(1);
    return 1;
  } catch (const std::out_of_range &) {
  }
  try {
    c.at(2);
    return 2;
  } catch (const std::out_of_range &) {
  }
  return c.at(0);
}
