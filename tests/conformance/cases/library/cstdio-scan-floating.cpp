/* cf-test
purpose = "Convert scientific, decimal and hexadecimal input into double and float."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  double a = 0, b = 0;
  float c = 0;
  int n = std::sscanf("4.2e1 -0.25 0x1.8p+2", "%lf %lf %a", &a, &b, &c);
  return n == 3 && a == 42.0 && b == -0.25 && c == 6.0 ? 42 : 1;
}
