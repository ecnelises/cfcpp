/* cf-test
purpose = "Round, pad and retain significant zeros for fixed, scientific and general output."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
stdout = "1.25/4.200e+01/2.500/+00003.0\n"
*/
#include <cstdio>
int main() {
  int n = std::printf("%.2f/%.3e/%#.4g/%+08.1f\n", 1.25, 42.0, 2.5, 3.0);
  return n == 30 ? 42 : 1;
}
