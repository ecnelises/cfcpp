/* cf-test
purpose = "Reject a prefix larger than the size of a string view."
clauses = ["structure.specifications", "string.view.modifiers"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
#include <string_view>
int main() {
  std::string_view s("a");
  s.remove_prefix(2); // cf-fail
}
