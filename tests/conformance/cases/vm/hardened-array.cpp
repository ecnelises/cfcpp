/* cf-test
purpose = "Catch an out-of-range index even for a nonempty array."
clauses = ["structure.specifications", "array.members"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
#include <array>
int main() {
  std::array<int, 2> a{};
  return a[2]; // cf-fail
}
