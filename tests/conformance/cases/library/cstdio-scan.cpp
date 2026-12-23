/* cf-test
purpose = "Scan decimal, octal and hexadecimal fields into differently sized integer objects."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  int a = 0, b = 0;
  unsigned u = 0;
  long long wide = 0;
  int n = std::sscanf("  -12:037 | 0x2a , -1234567890123", " %d:%i | %x , %lld",
                      &a, &b, &u, &wide);
  return n == 4 && a == -12 && b == 31 && u == 42 && wide == -1234567890123LL
             ? 42
             : 1;
}
