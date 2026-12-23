/* cf-test
purpose = "Reject a position beyond the logical size even with spare storage."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
#include <stdexcept>
int main() {
  std::vector<bool> v(65);
  try {
    v.at(65) = true;
    return 1;
  } catch (const std::out_of_range &) {
    return 42;
  }
}
