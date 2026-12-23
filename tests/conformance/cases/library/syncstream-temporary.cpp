/* cf-test
purpose = "Transfer a complete insertion chain on temporary destruction."
clauses = ["syncstream.osyncstream.overview","stmt.ambig"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
int main() {
  std::ostringstream b;
  std::osyncstream(b) << "value=" << 42;
  return b.str() == "value=42" ? 42 : 1;
}
