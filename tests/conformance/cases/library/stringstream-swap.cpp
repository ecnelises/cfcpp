/* cf-test
purpose = "Exchange stream states and independent positions."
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
  b << 'a';
  swap(a, b);
  return a.get() == 'a' && b.get() == '2' ? 42 : 1;
}
