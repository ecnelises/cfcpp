/* cf-test
purpose = "Reject conflicting copy policies before performing any file operation."
clauses = ["fs.op.copy.file"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <filesystem>
namespace fs = std::filesystem;
int main() {
  using O = fs::copy_options;
  std::error_code ec;
  auto flags = O::skip_existing | O::overwrite_existing;
  return fs::copy_file("a", "b", flags, ec); // cf-fail
}
