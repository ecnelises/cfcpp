/* cf-test
purpose = "reserve throws length_error when the argument exceeds max_size."
clauses = ["vector.capacity"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <stdexcept>
int main() {
  std::vector<int> v;
  try { v.reserve(v.max_size()+1); }
  catch (const std::length_error&) { return v.empty()?42:1; }
  return 2;
}
