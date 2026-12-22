/* cf-test
purpose = "String view access, substring and copy check their positions according to the operation."
clauses = ["string.view.access","string.view.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <string_view>
#include <stdexcept>
int main() {
  std::string_view v="xy";
  if (!v.substr(2).empty()) return 1;
  char c;
  try { v.at(2); return 2; } catch(const std::out_of_range&) {}
  try { v.substr(3); return 3; } catch(const std::out_of_range&) {}
  try { v.copy(&c,1,3); return 4; } catch(const std::out_of_range&) {}
  return 42;
}
