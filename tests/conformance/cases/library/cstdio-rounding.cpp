/* cf-test
purpose = "Round exact halfway values to even in the default floating-point environment."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
stdout = "2 -2 4 -4\n"
*/
#include <cstdio>
#include <cstring>

int main() {
  char buf[32];
  if (std::snprintf(buf, sizeof(buf), "%.0f %.0f", 2.5, -2.5) != 4 ||
      std::strcmp(buf, "2 -2"))
    return 1;
  if (std::sprintf(buf, "%.0f %.0f", 3.5, -3.5) != 4 ||
      std::strcmp(buf, "4 -4"))
    return 2;
  return std::printf("%.0f %.0f %s\n", 2.5, -2.5, buf) == 10 ? 42 : 3;
}
