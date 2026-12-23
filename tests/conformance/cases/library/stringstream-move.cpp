/* cf-test
purpose = "Restore a bidirectional buffer and count after move construction."
clauses = ["stringstream.cons"]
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
  std::stringstream s("abc");
  s.get();
  s << 'X';
  std::stringstream b(std::move(s));
  b << 'y';
  return b.gcount() == 1 && b.get() == 'y' && b.view() == "Xyc" ? 42 : 1;
}
