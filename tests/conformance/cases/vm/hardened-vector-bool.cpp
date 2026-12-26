/* cf-test
purpose = "Check the logical bit count even when a proxy fits within the allocated word."
clauses = ["structure.specifications", "vector.bool"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
#include <vector>
int main() {
  std::vector<bool> bits(1);
  bits[2] = true; // cf-fail
}
