/* cf-test
purpose = "Enforce the observer precondition of an empty optional reference."
clauses = ["structure.specifications", "optional"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
#include <optional>
int main() {
  std::optional<int &> ref;
  return *ref; // cf-fail
}
