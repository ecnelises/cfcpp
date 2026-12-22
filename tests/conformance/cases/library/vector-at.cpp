/* cf-test
purpose = "at checks the size independently of the reserved capacity and throws out_of_range."
clauses = ["sequence.reqmts","vector.capacity"]
mode = "run"
result = 42
hosted = true
*/
#include <stdexcept>
#include <vector>
int main() {
  std::vector<int> v;
  v.reserve(4);
  try {
    v.at(1);
    return 1;
  } catch (const std::out_of_range&) { return 42; }
}
