/* cf-test
purpose = "Expose characters written past the previous input end."
clauses = ["stringbuf.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
int main() {
  std::stringbuf b;
  b.sputn("42!", 3);
  int n = b.sbumpc() - '0';
  return n * 10 + b.sbumpc() - '0';
}
