/* cf-test
purpose = "A C compatibility header and its C++ wrapper preserve the C linkage and overloads"
clauses = ["headers", "cstring.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <string.h>
#include <cstring>
int main() {
  char p[] = "42";
  return ::strchr(p, '2') == std::strchr(p, '2') ? 42 : 0;
}
