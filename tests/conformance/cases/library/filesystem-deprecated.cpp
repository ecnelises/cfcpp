/* cf-test
purpose = "Retain the UTF-8 factories for pointers, strings and iterator ranges."
clauses = ["depr.fs.path.factory"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
namespace fs = std::filesystem;
using P = fs::path;

int main() {
  std::string text = "résumé";
  P a = fs::u8path(text);
  P b = fs::u8path(text.begin(), text.end());
  P c = fs::u8path(u8"résumé");
  return a == b && b == c && c.generic_u8string() == u8"résumé" ? 42 : 1;
}
