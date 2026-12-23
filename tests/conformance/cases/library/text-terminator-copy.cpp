/* cf-test
purpose = "A byte transfer ending in a zero may include the terminator."
clauses = ["string.accessors"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
#include <cstring>
int main() {
  std::string a = "ab";
  std::memcpy(a.data(), "xy", 3);
  return a == "xy" ? 42 : 1;
}
