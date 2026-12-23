/* cf-test
purpose = "Extract the underlying string then reuse the moved buffer."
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
  std::stringbuf b("abc");
  std::string s = std::move(b).str();
  b.sputc('!');
  return s == "abc" && b.view() == "!" && b.sgetc() == '!' ? 42 : 1;
}
