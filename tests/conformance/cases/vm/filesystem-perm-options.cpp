/* cf-test
purpose = "Require a single permission action."
clauses = ["fs.op.permissions"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <filesystem>
namespace fs = std::filesystem;
int main() {
  using O = fs::perm_options;
  fs::permissions(".", fs::perms::none, O::add | O::remove); // cf-fail
}
