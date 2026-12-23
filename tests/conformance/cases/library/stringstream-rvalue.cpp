/* cf-test
purpose = "Move the stored text out of a temporary output stream."
clauses = ["ostream.rvalue","ostringstream.members"]
mode = "run"
result = 42
hosted = true
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
#include <iomanip>
int main() {
  auto text = (std::ostringstream() << "value " << 42).str();
  return text == "value 42" ? 42 : 1;
}
