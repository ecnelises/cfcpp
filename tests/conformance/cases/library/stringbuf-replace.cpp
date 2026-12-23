/* cf-test
purpose = "Keep an owning copy separate when replacing the sequence."
clauses = ["stringbuf.members"]
mode = "run"
result = 42
hosted = true
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
int main() {
  std::stringbuf b("old");
  b.sputn("map", 3);
  std::string copy = b.str();
  b.str("42");
  return b.view() == "42" && copy == "map" ? 42 : 1;
}
