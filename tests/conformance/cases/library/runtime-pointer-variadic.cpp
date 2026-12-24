/* cf-test
purpose = "Carry the fixed prefix and variadic type descriptors across an indirect call."
clauses = ["expr.call", "cstdio.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
int main() {
  auto print = &std::snprintf;
  auto scan = &std::sscanf;
  char buffer[32]{};
  if (print(buffer, sizeof buffer, "%d %d", 40, 2) != 4)
    return 1;
  int a, b;
  if (scan(buffer, "%d %d", &a, &b) != 2)
    return 2;
  return a + b;
}
