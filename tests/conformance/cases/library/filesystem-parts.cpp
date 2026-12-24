/* cf-test
purpose = "Extract names, replace the final extension and retain directory separators when removing a filename."
clauses = ["fs.path.decompose", "fs.path.modifiers", "fs.path.append"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
namespace fs = std::filesystem;
int main() {
  fs::path p = "/abc//foo.bar";
  if (p.filename() != "foo.bar" || p.stem() != "foo" || p.extension() != ".bar")
    return 1;
  if (p.parent_path() != "/abc" || p.relative_path() != "abc/foo.bar")
    return 2;
  p.replace_extension("xyz");
  if (p.generic_string() != "/abc/foo.xyz")
    return 3;
  p.remove_filename();
  p /= "dir";
  if (p != fs::path("/abc") / "dir")
    return 4;
  return 42;
}
