/* cf-test
purpose = "Apply alternate bases, sign, field width and precision to formatted output."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
stdout = "[-00042][abc  ][0x2a][011]%\n"
*/
#include <cstdio>
int main() {
  int n = std::printf("[%+06d][%-*.*s][%#x][%#o]%%\n", -42, 5, 3, "abcdef", 42u,
                      9u);
  return n == 28 ? 42 : 1;
}
