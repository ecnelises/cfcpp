/* cf-test
purpose = "The C compatibility header places string functions in the global namespace"
clauses = ["cstring.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
#include <string.h>
int main() {
  char s[8];
  return ::strlen(::strcpy(s, "42")) == 2 && ::strchr(s, '2') == s + 1 ? 42 : 0;
}
