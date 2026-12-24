/* cf-test
purpose = "Retain distinct addresses, return values and pointer provenance across indirect memory operations."
clauses = ["expr.call", "cstring.syn", "basic.types"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
int main() {
  auto copy = &std::memcpy;
  auto move = &std::memmove;
  if (copy == move)
    return 1;
  int x = 42;
  int *src = &x, *dst = nullptr;
  if (copy(&dst, &src, sizeof(dst)) != &dst)
    return 2;
  auto f = &std::memset;
  char b[] = "xyz";
  if (f(b, 12, 2) != b || move(b + 1, b, 2) != b + 1 || b[2] != 12)
    return 3;
  return *dst;
}
