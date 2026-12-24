/* cf-test
purpose = "Use the supplied extent for string and view sources and an initial null-terminated sequence for pointers."
clauses = ["fs.path.req", "fs.path.construct", "fs.path.native.obs"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
namespace fs = std::filesystem;
using P = fs::path;

int main() {
  char bytes[] = {'a', 0, 'b', 0};
  P a(bytes), b(std::string_view(bytes, 3)), c(bytes, bytes + 3);
  if (a != "a" || b != c || b == a || b.native().size() != 3)
    return 1;
  if (b.u8string().size() != 3 || b.u16string()[2] != u'b')
    return 2;
  c.assign(bytes, bytes + 1);
  return c == a ? 42 : 3;
}
