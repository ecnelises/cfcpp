/* cf-test
purpose = "Move-assign a bidirectional stream with a pending input sequence."
clauses = ["stringstream"]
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
  std::stringstream a("123"), b("456");
  a.get();
  b = std::move(a);
  return b.get() == '2' && b.view() == "123" ? 42 : 1;
}
