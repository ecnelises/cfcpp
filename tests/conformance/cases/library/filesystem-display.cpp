/* cf-test
purpose = "Match native and generic encoding observers to the older string overloads."
clauses = ["depr.fs.path.obs", "fs.path.native.obs", "fs.path.generic.obs"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <filesystem>
namespace fs = std::filesystem;
using P = fs::path;

int main() {
  P p(u"字//x");
  if (p.native_encoded_string() != p.string() ||
      p.generic_native_encoded_string() != p.generic_string())
    return 1;
  if (p.display_string() != "字//x" || p.generic_display_string() != "字/x")
    return 2;
#ifdef _WIN32
  wchar_t invalid[] = {wchar_t(0xd800), L'x', 0};
  if (P(invalid).display_string() != "\xef\xbf\xbdx")
    return 3;
#endif
  return 42;
}
