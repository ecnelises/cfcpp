/* cf-test
purpose = "Return the required character count on truncation and a zero-sized output request."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  char b[5]{};
  int n = std::snprintf(nullptr, 0, "%u:%s", 42u, "abc");
  int m = std::snprintf(b, sizeof(b), "%u:%s", 42u, "abc");
  return n == 6 && m == 6 && b[0] == '4' && b[2] == ':' && b[3] == 'a' && !b[4]
             ? 42
             : 1;
}
