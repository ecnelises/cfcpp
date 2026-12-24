/* cf-test
purpose = "Diagnose popping an end recursive directory iterator."
clauses = ["fs.rec.dir.itr.members"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <filesystem>
namespace fs = std::filesystem;
int main() {
  fs::recursive_directory_iterator it;
  it.pop(); // cf-fail
}
