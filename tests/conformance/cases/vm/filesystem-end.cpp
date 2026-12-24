/* cf-test
purpose = "Diagnose dereferencing an exhausted directory iterator."
clauses = ["fs.class.directory.iterator"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <filesystem>
namespace fs = std::filesystem;
int main() {
  fs::directory_iterator it;
  return it->exists(); // cf-fail
}
