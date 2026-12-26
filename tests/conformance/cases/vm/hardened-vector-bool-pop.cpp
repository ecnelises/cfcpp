/* cf-test
purpose = "Reject removal before reducing an empty bit vector size."
clauses = ["structure.specifications", "vector.bool"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
#include <vector>
int main() {
  std::vector<bool> bits;
  bits.pop_back(); // cf-fail
}
