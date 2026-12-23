/* cf-test
purpose = "Stream emission to a missing destination sets badbit."
clauses = ["syncstream.osyncstream.members"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
int main() {
  std::osyncstream s(nullptr);
  s << 42;
  s.emit();
  return s.bad() ? 42 : 1;
}
