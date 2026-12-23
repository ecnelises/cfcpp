/* cf-test
purpose = "Combine a negated scanset, a bounded string, suppression and raw character input."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  char a[8]{}, b[4]{}, c[4]{}, d[4]{};
  int n =
      std::sscanf("xyz:ABC 123  !?", "%7[^:]:%3[A-Z] %3s%*1c%3c", a, b, c, d);
  return n == 4 && a[2] == 'z' && b[1] == 'B' && c[0] == '1' && d[0] == ' ' &&
                 d[2] == '?'
             ? 42
             : 1;
}
