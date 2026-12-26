/* cf-test
purpose = "Reject a front access when the array extent is zero."
clauses = ["structure.specifications", "array.zero"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
#include <array>
int main() {
  std::array<int, 0> a{};
  return a.front(); // cf-fail
}
