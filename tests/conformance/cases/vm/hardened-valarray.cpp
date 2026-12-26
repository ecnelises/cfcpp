/* cf-test
purpose = "Reject a subscript at the end of a numeric array."
clauses = ["structure.specifications", "valarray.access"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
#include <valarray>
int main() {
  std::valarray<int> values(2);
  return values[2]; // cf-fail
}
