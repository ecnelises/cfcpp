/* cf-test
purpose = "Report an out of bounds access to an empty array."
clauses = ["array.zero", "array.members"]
mode = "run"
result = 42
*/
#include <array>
#include <stdexcept>
int main() {
  std::array<int, 0> a{};
  try {
    (void)a.at(0);
  } catch (const std::out_of_range &) {
    return 42;
  }
  return 0;
}
