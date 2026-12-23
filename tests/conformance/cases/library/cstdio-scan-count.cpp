/* cf-test
purpose = "Store the characters consumed by scanf without incrementing the assignment count."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  int v = 0, n = 0;
  char last = '!';
  int converted = std::sscanf("  42A", " %2d%n%c", &v, &n, &last);
  return converted == 2 && v == 42 && n == 4 && last == 'A' ? 42 : 1;
}
