/* cf-test
purpose = "Expose the embedded buffer used by the associated stream."
clauses = ["stringstream.members"]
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
  s.rdbuf()->sputc('q');
  return s.view() == "qbc" && s.get() == 'q' ? 42 : 1;
}
