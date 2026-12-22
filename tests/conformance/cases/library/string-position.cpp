/* cf-test
purpose = "String substring and copy reject positions past the end and accept a position at the end."
clauses = ["string.substr","string.copy"]
mode = "run"
result = 42
hosted = true
*/
#include <stdexcept>
#include <string>
int main() {
  std::string s="abc";
  char c='x';
  if (!s.substr(3).empty() || s.copy(&c,1,3) || c!='x') return 1;
  try { s.substr(4); return 2; } catch(const std::out_of_range&) {}
  try { s.copy(&c,1,4); return 3; } catch(const std::out_of_range&) {}
  return c=='x'?42:4;
}
