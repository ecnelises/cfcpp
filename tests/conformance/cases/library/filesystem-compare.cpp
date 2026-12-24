/* cf-test
purpose = "Compare paths by components and hash equivalent sequences identically."
clauses = ["fs.path.compare", "fs.path.nonmember", "fs.path.itr"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
namespace fs = std::filesystem;
using P = fs::path;

int main() {
  P x("x///y"), y("x/y"), z("x/y/");
  if (x != y || x == z || !(y < z) || !(P("ab/c") < P("abc")))
    return 1;
  if (hash_value(x) != hash_value(y) || x.compare(y.native()) != 0)
    return 2;
  if (x.native() == y.native() || x.generic_string() != y.generic_string())
    return 3;
  if (!(P("a") < P("/a")) || P("/a") == P("a"))
    return 4;
  swap(x, z);
  return x == "x/y/" && z == "x/y" ? 42 : 5;
}
