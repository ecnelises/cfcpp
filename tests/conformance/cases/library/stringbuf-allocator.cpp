/* cf-test
purpose = "Select an explicit allocator when copying the input sequence."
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
  std::allocator<char> a;
  std::stringbuf b(a);
  b.sputn("hi", 2);
  std::string s = b.str(a);
  return b.get_allocator() == a && s == "hi" ? 42 : 1;
}
