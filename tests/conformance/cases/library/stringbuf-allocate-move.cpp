/* cf-test
purpose = "Move the sequence and get position using an explicit allocator."
clauses = ["stringbuf.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
int main() {
  std::allocator<char> a;
  std::string text = "xyz";
  std::stringbuf b(text, a);
  b.sbumpc();
  std::stringbuf c(std::move(b), a);
  return c.str() == "xyz" && c.sgetc() == 'y' ? 42 : 1;
}
