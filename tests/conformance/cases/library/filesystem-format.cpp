/* cf-test
purpose = "Format native, generic, escaped, wide and dynamically padded paths."
clauses = ["fs.path.fmtr.funcs", "fs.path.generic.obs", "fs.path.native.obs"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <filesystem>
#include <format>
int main() {
  std::filesystem::path p("x//yz");
  if (std::format("{}", p) != p.display_string())
    return 1;
  if (std::format("{:g}", p) != "x/yz")
    return 2;
  if (std::format("{:*>8?g}", p) != "**\"x/yz\"")
    return 3;
  if (std::format("{:>{}g}", p, 6) != "  x/yz")
    return 4;
  if (std::format(L"{:?g}", p) != L"\"x/yz\"")
    return 5;
  if (std::format("{:?}", std::filesystem::path("a\nb")) != "\"a\\nb\"")
    return 6;
  return 42;
}
