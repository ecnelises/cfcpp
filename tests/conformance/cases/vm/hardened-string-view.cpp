/* cf-test
purpose = "Exclude the terminator from the valid indices of a string view."
clauses = ["structure.specifications", "string.view.access"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
#include <string_view>
int main() {
  std::string_view s("a");
  return s[1]; // cf-fail
}
