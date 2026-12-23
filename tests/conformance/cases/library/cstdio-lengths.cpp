/* cf-test
purpose = "Pass narrow integers after promotion and preserve long, long long and size_t."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  char b[80]{};
  int n = std::sprintf(b, "%hhd %hd %ld %lld %zu", -17, -3, 42L,
                       -9223372036854775807LL, sizeof(b));
  if (n != 33)
    return 2;
  return b[0] == '-' && b[7] == '4' && b[10] == '-' && b[n - 1] == '0' && !b[n]
             ? 42
             : 1;
}
