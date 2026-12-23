/* cf-test
purpose = "Read pushed input before the remaining standard input sequence."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
stdin = "AB"
*/
#include <cstdio>
int main() {
  int a = std::getchar();
  if (a != 'A' || std::ungetc('x', stdin) != 'x')
    return 1;
  return std::getchar() == 'x' && std::getchar() == 'B' ? 42 : 2;
}
