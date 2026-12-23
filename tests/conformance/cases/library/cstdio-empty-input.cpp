/* cf-test
purpose = "Observe EOF on empty standard input and clear it by pushing a byte back."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  if (std::getchar() != EOF || !std::feof(stdin))
    return 1;
  if (std::ungetc('x', stdin) != 'x' || std::getchar() != 'x')
    return 2;
  int x = 1;
  return std::scanf("%d", &x) == EOF && x == 1 ? 42 : 3;
}
