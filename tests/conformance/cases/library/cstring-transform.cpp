/* cf-test
purpose = "The initial C locale preserves lexical order and returns the required transformation length"
clauses = ["cstring.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
int main() {
  char b[4];
  return std::strcoll("b", "a") > 0 && std::strxfrm(b, "hi", 4) == 2 &&
                 std::strerror(1) != nullptr
             ? 42
             : 0;
}
