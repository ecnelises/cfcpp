/* cf-test
purpose = "Read signed decimal from standard input and check the remaining delimiter."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
stdin = " \t+42!"
stdout = "42\n"
*/
#include <cstdio>
int main() {
  int n = 0;
  if (std::scanf("%d", &n) != 1 || std::getchar() != '!')
    return 1;
  std::printf("%d\n", n);
  return std::getchar() == EOF ? n : 2;
}
